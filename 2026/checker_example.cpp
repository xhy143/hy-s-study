#include "testlib.h"
#include <cmath>

using namespace std;

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    // 读取测试点数据
    int n = inf.readInt();
    int lim = inf.readInt();
    int hidden_x = inf.readInt();

    // 读取选手输出（答案和询问次数）
    int ans = ouf.readInt();
    int asks = ouf.readInt();

    // 1. 答案不对，直接 0 分
    if (ans != hidden_x) {
        quitf(_wa, "Wrong answer: expected %d, gotted %d", hidden_x, ans);
    }

    // 2. 询问超限，直接 0 分
    if (asks > lim) {
        quitf(_wa, "Query limit exceeded: %d > %d", asks, lim);
    }
    
    // 3. 计算最优次数 k
    int best_k = (int)ceil(log2((double)n));
    if (best_k < 1) best_k = 1; // 至少 1 次

    double score = 100.0;

    // 4. 线性扣分
    if (asks <= best_k) {
        score = 100.0;
    } else {
        score = 100.0 - (asks - best_k) * 5.0;
        if (score < 0) score = 0;
    }

    // 向上取整
    int final_score = (int)round(score);

    // 提交分数，注意 LemonLime 中需配置支持获取分数
    quitp(final_score / 100.0, "Correct. Queries: %d (Best: %d), Score: %d", asks, best_k, final_score);
}