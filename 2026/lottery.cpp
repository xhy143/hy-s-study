// lottery.cpp —— v3.0 强加密版
// 编译: g++ -std=c++17 -o lottery.exe lottery.cpp -static -static-libgcc -static-libstdc++
// 无任何系统加密 DLL 依赖，纯 C++ 实现

#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <iomanip>
#include <cstdint>
#include <cstring>

namespace fs = std::filesystem;
using namespace std;

// ============================================================
//  自实现 SHA-256（无外部依赖）
// ============================================================
namespace sha256_impl {

static const uint32_t K[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

inline uint32_t rotr(uint32_t x, int n){ return (x>>n)|(x<<(32-n)); }

void transform(uint32_t state[8], const uint8_t block[64]) {
    uint32_t w[64];
    for (int i=0;i<16;i++)
        w[i] = (uint32_t(block[i*4])<<24)|(uint32_t(block[i*4+1])<<16)|(uint32_t(block[i*4+2])<<8)|uint32_t(block[i*4+3]);
    for (int i=16;i<64;i++){
        uint32_t s0 = rotr(w[i-15],7)^rotr(w[i-15],18)^(w[i-15]>>3);
        uint32_t s1 = rotr(w[i-2],17)^rotr(w[i-2],19)^(w[i-2]>>10);
        w[i] = w[i-16]+s0+w[i-7]+s1;
    }
    uint32_t a=state[0],b=state[1],c=state[2],d=state[3],e=state[4],f=state[5],g=state[6],h=state[7];
    for (int i=0;i<64;i++){
        uint32_t S1 = rotr(e,6)^rotr(e,11)^rotr(e,25);
        uint32_t ch = (e&f)^((~e)&g);
        uint32_t t1 = h+S1+ch+K[i]+w[i];
        uint32_t S0 = rotr(a,2)^rotr(a,13)^rotr(a,22);
        uint32_t mj = (a&b)^(a&c)^(b&c);
        uint32_t t2 = S0+mj;
        h=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
    }
    state[0]+=a;state[1]+=b;state[2]+=c;state[3]+=d;
    state[4]+=e;state[5]+=f;state[6]+=g;state[7]+=h;
}

vector<uint8_t> hash(const vector<uint8_t>& data) {
    uint32_t state[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                         0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    vector<uint8_t> buf(data);
    uint64_t bitLen = uint64_t(data.size()) * 8;
    buf.push_back(0x80);
    while (buf.size() % 64 != 56) buf.push_back(0x00);
    for (int i=7;i>=0;i--) buf.push_back(uint8_t((bitLen>>(i*8))&0xFF));
    for (size_t off=0; off<buf.size(); off+=64)
        transform(state, &buf[off]);
    vector<uint8_t> out(32);
    for (int i=0;i<8;i++){
        out[i*4]   = uint8_t((state[i]>>24)&0xFF);
        out[i*4+1] = uint8_t((state[i]>>16)&0xFF);
        out[i*4+2] = uint8_t((state[i]>>8)&0xFF);
        out[i*4+3] = uint8_t(state[i]&0xFF);
    }
    return out;
}

// HMAC-SHA256
vector<uint8_t> hmac(const vector<uint8_t>& key, const vector<uint8_t>& msg) {
    vector<uint8_t> k = key;
    if (k.size() > 64) k = hash(k);
    k.resize(64, 0);
    vector<uint8_t> ipad(64), opad(64);
    for (int i=0;i<64;i++){ ipad[i]=k[i]^0x36; opad[i]=k[i]^0x5c; }
    vector<uint8_t> inner = ipad; inner.insert(inner.end(), msg.begin(), msg.end());
    vector<uint8_t> ih = hash(inner);
    vector<uint8_t> outer = opad; outer.insert(outer.end(), ih.begin(), ih.end());
    return hash(outer);
}

} // namespace sha256_impl

// ============================================================
//  RC4-drop1024 流加密（用 SHA256 派生密钥）
// ============================================================
namespace rc4_impl {

vector<uint8_t> keystream(const vector<uint8_t>& key, size_t n) {
    uint8_t S[256];
    for (int i=0;i<256;i++) S[i]=uint8_t(i);
    uint8_t j=0;
    for (int i=0;i<256;i++){
        j = uint8_t(j + S[i] + key[i % key.size()]);
        swap(S[i], S[j]);
    }
    vector<uint8_t> out;
    out.reserve(n);
    uint8_t i=0; j=0;
    // drop 1024 字节，抵御 RC4 初始偏差攻击
    for (int d=0; d<1024; d++){
        i = uint8_t(i+1);
        j = uint8_t(j+S[i]);
        swap(S[i],S[j]);
    }
    for (size_t k=0;k<n;k++){
        i = uint8_t(i+1);
        j = uint8_t(j+S[i]);
        swap(S[i],S[j]);
        out.push_back(S[uint8_t(S[i]+S[j])]);
    }
    return out;
}

vector<uint8_t> crypt(const vector<uint8_t>& key, const vector<uint8_t>& data) {
    auto ks = keystream(key, data.size());
    vector<uint8_t> out(data.size());
    for (size_t i=0;i<data.size();i++) out[i] = data[i]^ks[i];
    return out;
}

} // namespace rc4_impl

// ============================================================
//  Hex 编解码
// ============================================================
string toHex(const vector<uint8_t>& data) {
    static const char* h = "0123456789abcdef";
    string s;
    s.reserve(data.size()*2);
    for (uint8_t b : data) { s.push_back(h[b>>4]); s.push_back(h[b&0xF]); }
    return s;
}

bool fromHex(const string& s, vector<uint8_t>& out) {
    if (s.size()%2 != 0) return false;
    out.clear();
    out.reserve(s.size()/2);
    for (size_t i=0;i<s.size();i+=2){
        int hi = -1, lo = -1;
        char c1 = s[i], c2 = s[i+1];
        auto hv = [](char c)->int{
            if (c>='0'&&c<='9') return c-'0';
            if (c>='a'&&c<='f') return c-'a'+10;
            if (c>='A'&&c<='F') return c-'A'+10;
            return -1;
        };
        hi = hv(c1); lo = hv(c2);
        if (hi<0||lo<0) return false;
        out.push_back(uint8_t((hi<<4)|lo));
    }
    return true;
}

// ============================================================
//  强加密封装
//  格式（全部 hex 编码后写入文件）：
//    magic(4B "CJQ3") | salt(16B) | iv(16B) | mac(32B) | ciphertext(...)
// ============================================================
namespace strongcrypto {

const char MAGIC[4] = {'C','J','Q','3'};
// 主密钥种子（编译进程序的"根密钥"，实际部署可替换）
const string MASTER_SEED = "Cjq-Master-Key-v3-2024-!@#-DoNotShare";

vector<uint8_t> deriveKey(const vector<uint8_t>& salt, const vector<uint8_t>& iv) {
    // K = SHA256(seed || salt || iv)
    vector<uint8_t> buf(MASTER_SEED.begin(), MASTER_SEED.end());
    buf.insert(buf.end(), salt.begin(), salt.end());
    buf.insert(buf.end(), iv.begin(), iv.end());
    return sha256_impl::hash(buf);
}

vector<uint8_t> randomBytes(size_t n) {
    // 用多个熵源混合：random_device + 时间 + 地址，避免被简单预测
    random_device rd;
    auto t = chrono::high_resolution_clock::now().time_since_epoch().count();
    uintptr_t addr = (uintptr_t)&n;
    uint64_t seed = (uint64_t)rd() ^ (uint64_t)t ^ (uint64_t)addr;
    mt19937_64 rng(seed);
    vector<uint8_t> out(n);
    for (size_t i=0;i<n;i++) out[i] = uint8_t(rng() & 0xFF);
    return out;
}

// 加密：任意明文 -> hex 字符串（"一小坨内容 -> 一大坨 hex"）
string encryptToHex(const string& plain) {
    vector<uint8_t> data(plain.begin(), plain.end());
    auto salt = randomBytes(16);
    auto iv   = randomBytes(16);
    auto key  = deriveKey(salt, iv);
    auto ct   = rc4_impl::crypt(key, data);
    // MAC 覆盖 salt | iv | ct，防止篡改
    vector<uint8_t> macInput;
    macInput.insert(macInput.end(), salt.begin(), salt.end());
    macInput.insert(macInput.end(), iv.begin(), iv.end());
    macInput.insert(macInput.end(), ct.begin(), ct.end());
    auto mac = sha256_impl::hmac(key, macInput);

    vector<uint8_t> out;
    out.insert(out.end(), (const uint8_t*)MAGIC, (const uint8_t*)MAGIC+4);
    out.insert(out.end(), salt.begin(), salt.end());
    out.insert(out.end(), iv.begin(), iv.end());
    out.insert(out.end(), mac.begin(), mac.end());
    out.insert(out.end(), ct.begin(), ct.end());
    return toHex(out);
}

// 解密：hex 字符串 -> 明文；失败返回 false
bool decryptFromHex(const string& hex, string& plain) {
    vector<uint8_t> raw;
    if (!fromHex(hex, raw)) return false;
    if (raw.size() < 4+16+16+32) return false;
    if (memcmp(raw.data(), MAGIC, 4) != 0) return false;
    size_t off = 4;
    vector<uint8_t> salt(raw.begin()+off, raw.begin()+off+16); off+=16;
    vector<uint8_t> iv  (raw.begin()+off, raw.begin()+off+16); off+=16;
    vector<uint8_t> mac (raw.begin()+off, raw.begin()+off+32); off+=32;
    vector<uint8_t> ct  (raw.begin()+off, raw.end());

    auto key = deriveKey(salt, iv);
    vector<uint8_t> macInput;
    macInput.insert(macInput.end(), salt.begin(), salt.end());
    macInput.insert(macInput.end(), iv.begin(), iv.end());
    macInput.insert(macInput.end(), ct.begin(), ct.end());
    auto calc = sha256_impl::hmac(key, macInput);
    if (calc.size() != mac.size()) return false;
    // 恒定时间比较（防时序侧信道）
    uint8_t diff = 0;
    for (size_t i=0;i<mac.size();i++) diff |= (mac[i]^calc[i]);
    if (diff != 0) return false;

    auto pt = rc4_impl::crypt(key, ct);
    plain.assign(pt.begin(), pt.end());
    return true;
}

} // namespace strongcrypto

// ============================================================
//  旧格式兼容：Base64 + XOR（v1/v2 配置自动升级）
// ============================================================
namespace legacy {
const string KEY = "CjqSecretKey2024!@#";

string xorEncrypt(const string& data, const string& key) {
    string r = data;
    for (size_t i=0;i<r.size();++i) r[i] = data[i]^key[i%key.size()];
    return r;
}
string base64Decode(const string& input) {
    static const string b64 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    vector<int> T(256,-1);
    for (int i=0;i<64;i++) T[b64[i]]=i;
    string out; int val=0, valb=-8;
    for (unsigned char c : input) {
        if (T[c]==-1) break;
        val = (val<<6)+T[c]; valb+=6;
        if (valb>=0){ out.push_back(char((val>>valb)&0xFF)); valb-=8; }
    }
    return out;
}
bool decrypt(const string& cipher, string& plain) {
    // 先尝试强加密
    if (strongcrypto::decryptFromHex(cipher, plain)) return true;
    // 再尝试旧的 Base64+XOR
    try {
        plain = xorEncrypt(base64Decode(cipher), KEY);
        // 检查是否是合法配置文本（含 n= 或 pwd=）
        if (plain.find("n=") != string::npos || plain.find("pwd=") != string::npos)
            return true;
    } catch (...) {}
    return false;
}
} // namespace legacy

// ============================================================
//  配置结构
// ============================================================
struct SpecialRule {
    int a;    // 特殊数
    int b;    // 万分比概率，Σb_i <= 10000
};

struct Config {
    int n = 100;
    string pwd = "admin123";
    vector<SpecialRule> rules;
};

// ============================================================
//  文件操作
// ============================================================
string getConfigPath() {
    const char* appdata = getenv("APPDATA");
    if (!appdata) return "config.cfg";
    fs::path dir = fs::path(appdata) / "cjq";
    if (!fs::exists(dir)) fs::create_directories(dir);
    return (dir / "config.cfg").string();
}

string serializeConfig(const Config& cfg) {
    ostringstream oss;
    oss << "ver=3\n";
    oss << "n=" << cfg.n << "\n";
    oss << "pwd=" << cfg.pwd << "\n";
    for (auto& r : cfg.rules) oss << "rule=" << r.a << "," << r.b << "\n";
    return oss.str();
}

bool saveConfig(const Config& cfg); // 前置声明

Config deserializeConfig(const string& text, bool& needMigration) {
    Config cfg;
    needMigration = false;
    int ver = 1;
    istringstream iss(text);
    string line;
    while (getline(iss, line)) {
        if (line.rfind("ver=",0)==0) ver = stoi(line.substr(4));
        else if (line.rfind("n=",0)==0) cfg.n = stoi(line.substr(2));
        else if (line.rfind("pwd=",0)==0) cfg.pwd = line.substr(4);
        else if (line.rfind("rule=",0)==0) {
            string rest = line.substr(5);
            auto comma = rest.find(',');
            if (comma != string::npos) {
                SpecialRule r;
                r.a = stoi(rest.substr(0,comma));
                r.b = stoi(rest.substr(comma+1));
                cfg.rules.push_back(r);
            }
        }
    }
    if (ver < 2) {
        for (auto& r : cfg.rules) r.b = r.b * 100;
        needMigration = true;
    }
    return cfg;
}

bool loadConfig(Config& cfg) {
    string path = getConfigPath();
    if (!fs::exists(path)) { cfg = Config(); saveConfig(cfg); return true; }
    ifstream ifs(path, ios::binary);
    if (!ifs) return false;
    stringstream ss; ss << ifs.rdbuf();
    string cipher = ss.str();
    // 去掉所有空白字符
    cipher.erase(remove_if(cipher.begin(), cipher.end(), ::isspace), cipher.end());

    string plain;
    if (!legacy::decrypt(cipher, plain)) return false;
    bool mig = false;
    cfg = deserializeConfig(plain, mig);
    if (mig) saveConfig(cfg);
    return true;
}

bool saveConfig(const Config& cfg) {
    string path = getConfigPath();
    string plain = serializeConfig(cfg);
    string hex = strongcrypto::encryptToHex(plain);
    // 每 64 个 hex 字符换一行，方便肉眼观察"一大坨"
    ofstream ofs(path, ios::binary | ios::trunc);
    if (!ofs) return false;
    for (size_t i=0;i<hex.size();i+=64) ofs << hex.substr(i,64) << "\n";
    return true;
}

// ============================================================
//  随机引擎（精确整数，万分比）
// ============================================================
class LotteryEngine {
public:
    LotteryEngine(const Config& c) : config(c) {
        random_device rd;
        rng.seed(rd() ^ (unsigned)chrono::steady_clock::now().time_since_epoch().count());
    }
    vector<int> draw(int k) {
        vector<int> res; res.reserve(k);
        for (int i=0;i<k;i++) res.push_back(drawOne());
        return res;
    }
private:
    Config config;
    mt19937 rng;

    int drawOne() {
        int S = 0;
        for (auto& r : config.rules) S += r.b;
        if (!config.rules.empty() && S > 0) {
            uniform_int_distribution<int> d(0, 9999);
            int roll = d(rng);
            if (roll < S) {
                int pick = roll;
                for (auto& r : config.rules) {
                    if (pick < r.b) return r.a;
                    pick -= r.b;
                }
            }
        }
        vector<int> pool;
        pool.reserve(config.n);
        for (int i=1;i<=config.n;i++) {
            bool sp = false;
            for (auto& r : config.rules) if (r.a==i){ sp=true; break; }
            if (!sp) pool.push_back(i);
        }
        if (pool.empty()) { uniform_int_distribution<int> d(1,config.n); return d(rng); }
        uniform_int_distribution<size_t> d(0, pool.size()-1);
        return pool[d(rng)];
    }
};

// ============================================================
//  界面
// ============================================================
void clearScreen(){ system("cls"); }
void printHeader(){
    cout << "==============================\n";
    cout << "     随机抽奖工具 v3.0 \n";
    cout << "==============================\n";
}
void waitEnter(){
    cout << "\n按回车键继续...";
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    cin.get();
}

string fmtProb(int b){
    double p = b/100.0;
    ostringstream oss;
    oss << fixed << setprecision(4) << p;
    string s = oss.str();
    while (s.size()>1 && s.back()=='0') s.pop_back();
    if (!s.empty() && s.back()=='.') s.pop_back();
    return s+"%";
}

int parsePercentInput(const string& s){
    try {
        size_t pos = 0;
        double v = stod(s, &pos);
        if (pos != s.size()) return -1;
        if (v<=0 || v>=100) return -1;
        int b = (int)llround(v*100.0);
        if (b<1 || b>9999) return -1;
        return b;
    } catch (...) { return -1; }
}

void adminMenu(Config& cfg){
    while (true) {
        clearScreen(); printHeader();
        cout << "\n[管理员界面]\n";
        cout << "1. 修改范围 (当前 n = " << cfg.n << ")\n";
        cout << "2. 修改特殊规则\n";
        cout << "3. 修改密码\n";
        cout << "0. 返回主界面\n";
        cout << "请选择: ";
        string line;
        if (!(cin >> line)) { cin.clear(); cin.ignore((numeric_limits<streamsize>::max)(), '\n'); continue; }
        if (line == "0") return;

        if (line == "1") {
            cout << "请输入新的范围 n (>0): ";
            int n;
            if (cin >> n && n > 0) {
                cfg.n = n;
                cfg.rules.erase(remove_if(cfg.rules.begin(), cfg.rules.end(),
                    [&](const SpecialRule& r){ return r.a<1||r.a>n; }), cfg.rules.end());
                cout << (saveConfig(cfg) ? "范围已更新。\n" : "保存失败！\n");
            } else {
                cin.clear(); cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                cout << "输入无效。\n";
            }
            waitEnter();
        }
        else if (line == "2") {
            cout << "\n当前特殊规则（概率精度 0.01%）：\n";
            if (cfg.rules.empty()) cout << "  (无)\n";
            else for (auto& r : cfg.rules)
                cout << "  数 " << r.a << " -> " << fmtProb(r.b) << "\n";
            cout << "\n输入新规则，格式: a 百分比   例如: 7 0.05  表示 7 有 0.05% 概率\n";
            cout << "输入 0 0 结束。\n";
            vector<SpecialRule> nr;
            int total = 0;
            while (true) {
                cout << "a 百分比: ";
                string sa, sp;
                if (!(cin >> sa >> sp)) {
                    cin.clear(); cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                    cout << "输入无效。\n"; continue;
                }
                if (sa=="0" && sp=="0") break;
                int a = -1;
                try { a = stoi(sa); } catch (...) { cout << "a 无效。\n"; continue; }
                if (a<1 || a>cfg.n) { cout << "a 必须在 1.." << cfg.n << "。\n"; continue; }
                int b = parsePercentInput(sp);
                if (b<0) { cout << "百分比无效（>0 且 <100，最多两位小数）。\n"; continue; }
                if (total+b > 10000) { cout << "总和不能超过 100%。已用 " << fmtProb(total) << "。\n"; continue; }
                bool dup = false;
                for (auto& x : nr) if (x.a==a){ dup=true; break; }
                if (dup) { cout << "数字 " << a << " 已有规则。\n"; continue; }
                nr.push_back({a,b}); total += b;
                cout << "  已添加: " << a << " -> " << fmtProb(b) << "（总计 " << fmtProb(total) << "）\n";
            }
            cfg.rules = nr;
            cout << (saveConfig(cfg) ? "特殊规则已保存。\n" : "保存失败！\n");
            waitEnter();
        }
        else if (line == "3") {
            cout << "请输入新密码: ";
            string np; cin >> np;
            if (np.empty()) cout << "密码不能为空。\n";
            else { cfg.pwd = np; cout << (saveConfig(cfg) ? "密码已更新。\n" : "保存失败！\n"); }
            waitEnter();
        }
    }
}

void showDrawResult(const vector<int>& nums){
    if (nums.size()==1) cout << "\n>>> 抽中: " << nums[0] << " <<<\n";
    else {
        cout << "\n>>> 抽中 " << nums.size() << " 个数: ";
        for (size_t i=0;i<nums.size();++i){ if (i) cout << ", "; cout << nums[i]; }
        cout << "\n";
    }
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Config cfg;
    if (!loadConfig(cfg)) { cout << "加载配置失败！\n"; return 1; }

    while (true) {
        clearScreen(); printHeader();
        cout << "\n当前范围: 1 - " << cfg.n << "\n";
        
        cout << "\n1. 单抽\n2. 多抽\n3. 退出\n请选择: ";
        string input; cin >> input;
        if (input == "0") continue;

        if (input == "1") {
            LotteryEngine eng(cfg);
            showDrawResult(eng.draw(1));
            waitEnter();
        }
        else if (input == "2") {
            cout << "请输入抽数 k: ";
            int k;
            if (!(cin >> k) || k <= 0) {
                cin.clear(); cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                cout << "输入无效。\n"; waitEnter(); continue;
            }
            LotteryEngine eng(cfg);
            showDrawResult(eng.draw(k));
            waitEnter();
        }
        else if (input == "3") break;
        else if (input == "cjq") {
            cout << "请输入管理员密码: ";
            string inpwd; cin >> inpwd;
            if (inpwd == cfg.pwd) adminMenu(cfg);
            else { cout << "密码错误！\n"; waitEnter(); }
        }
        else { cout << "无效选择。\n"; waitEnter(); }
    }
    cout << "再见！\n";
    return 0;
}