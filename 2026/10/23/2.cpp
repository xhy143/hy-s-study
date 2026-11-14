#include <bits/stdc++.h>
using namespace std;
#define int unsigned long long
signed main(){
    int T;
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        stack<int>st;
        for(int i=1;i<=n;i++){
            string op;
            int x;
            cin>>op;
            if(op=="push"){
                cin>>x;
                st.push(x);
            }else{
                if(op=="pop"){
                    if(st.empty()){
                        cout<<"Empty"<<endl;
                    }else{
                        st.pop();
                    }
                }
                else if(op=="query"){
                    if(st.empty()){
                        cout<<"Anguei!"<<endl;
                    }else {
                        cout<<st.top()<<endl;
                    }
                }else if(op=="size"){
                    cout<<st.size()<<endl;
                }
            }
        }
    }
}