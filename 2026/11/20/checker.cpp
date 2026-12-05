#include"testlib.h"
#include<bits/stdc++.h>
using namespace std;
const double EPS=1e-6;
signed main(int argc,char* argv[]){
    registerTestlibCmd(argc,argv);
    int n=inf.readInt();
    int lim=inf.readInt();
    int hidden_x = inf.readInt();
    int ans=ouf.readInt();
    int ask=ouf.readInt();
    if(hidden_x!=ans){
        quitf(_wa,"Wrong Answer.read %d except %d",ans,hidden_x);
    }
    if(ask>lim){
        quitf(_wa,"Ask %d > %d",ask,lim);
    }
    int best=(int)ceil(log2((double)(n)));
    if(best<1)best=1;
    double score=100.0;
    if(ask>best){
        score-=(ask-best)*20;
        if(score<0)score=0;
    }
    int final_score = (int)round(score);
    quitp(final_score/100.0,"%s You ask %d,limit: %d ,best: %d",(final_score==100.0?".ok":".pac"),ask,lim,best);
}