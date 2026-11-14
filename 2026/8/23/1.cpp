#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=5001;
int pre[maxn][maxn];
int n;
signed main(){
    cin>>n;
    int nz=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++){
            int p;
            cin>>p;
            int val=(p!=0)?1:0;
            nz+=val;
            pre[i][j]=val+pre[i-1][j]+pre[i][j-1]-pre[i-1][j-1];
        }
    if (nz==0) {
        cout<<"1 0\n";
        return 0;
    }
    int bs=LLONG_MAX,bk=0;
    for(int k=1;k<=n;k++){
        int blocks=(n+k-1)/k;
        int n0=0;
        if(k*k+1>=bs&&bs!=0)break;
        for(int bi=0;bi<blocks;bi++){
            int r1=bi*k+1;
            int r2=min(n,(bi+1)*k);
            for (int bj=0;bj<blocks;bj++){
                int c1=bj*k+1;
                int c2=min(n,(bj+1)*k);
                int sum=pre[r2][c2]-pre[r1-1][c2]-pre[r2][c1-1]+pre[r1-1][c1-1];
                if (sum>0) {
                    n0++;
                }
            }
        }
        int size=n0*(k*k+1);
        if(bs>size){
            bs=size;
            bk=k;
        }
    }
    cout<<bk<<' '<<bs;
}