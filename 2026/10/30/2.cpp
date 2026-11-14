#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int mod=1e9+7;
typedef vector<vector<int>> mat;
mat operator*(mat a,mat b){
    int n=b[0].size(),m=a.size(),p=b.size();
    mat c(m+1,vector<int>(n+1,0));
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            int sum=0;
            for(int k=0;k<p;k++)(sum+=1ll*a[i][k]*b[k][j])%=mod;
            c[i][j]=sum%mod;
        }
    }
    return c;
}
int n,m;
mat fpow(mat a,int b){
    if(b==0){
        mat res(n+1,vector<int>(n+1,0));
        for(int i=0;i<n;i++) res[i][i]=1;
        return res;
    }
    mat p=fpow(a,b/2);
    if(b%2==1)return p*p*a;
    else return p*p;
}
signed main(){
    cin>>n>>m;
    mat a(n,vector<int>(n,0));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>a[i][j];
        }
    }
    mat ans=fpow(a,m);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<ans[i][j]%mod<<(j!=n-1?' ':'\n');
        }
    }
}