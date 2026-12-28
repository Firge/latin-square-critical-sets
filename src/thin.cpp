#include "core.hpp"
using namespace lcs;
// Seven aligned exterior matching labels, with each matched label used at
// most once per part in the interior packing. Label 7 may appear repeatedly.
struct Thin{
    int n,U0,U1,U2;
    Triple tr[9]; Graph g;
    Search s;
    unsigned long long total=0,uniqueCount=0,cuts=0,hits=0;
    int best=-1000000;string arg;
    chrono::steady_clock::time_point t0=chrono::steady_clock::now();
    double now(){return chrono::duration<double>(chrono::steady_clock::now()-t0).count();}
    void trial(){
        total++;
        auto a=s.eval(g,true,50000);
        if(a.unique!=1)return;
        uniqueCount++;
        int rank=a.valid-a.miss*5-a.singles;
        hits+=a.complete;cuts+=a.cut;
        if(rank>best||a.cut||(a.complete&&hits<=16)){
            cout<<(a.complete?"HIT":(a.cut?"CUT":"BEST"))<<" "<<arg<<" "<<total<<" "<<uniqueCount<<" "<<now()<<" "<<a.miss<<" "<<a.singles<<" "<<a.valid<<" "<<g.str()<<" "<<(a.complete?a.clues:"-")<<endl;
            best=max(rank,best);
        }
    }
    void dfs(int i,int c,int z){
        if(i==n){trial();return;}
        int x=tr[i][0];
        U v=(i>=U0&&i<U0+U1)?128:c;
        v&=~bit(x);
        if(i>0&&i<U0)v&=~(bit(tr[i-1][1]+1)-1);
        while(v){
            int y=pop(v);
            U w=(i>=U0+U1&&i<U0+U1+U2)?128:z;
            w&=~(bit(x)|bit(y));
            while(w){
                int k=pop(w);
                tr[i]={x,y,k};
                g.flip(tr[i]);
                dfs(i+1,c&~int(bit(y)),z&~int(bit(k)));
                g.flip(tr[i]);
            }
        }
    }
    Thin(int n_,int a,int b,int c):n(n_),U0(a),U1(b),U2(c){
        arg=to_string(n)+"_"+to_string(a)+to_string(b)+to_string(c);
        for(int i=0;i<7;i++)g.flip({i,i,i});
        for(int i=0;i<n;i++)tr[i].t[0]=i<a?7:i-a;
    }
    void run(){
        dfs(0,127,127);
        cout<<"END "<<arg<<" "<<total<<" "<<uniqueCount<<" "<<hits<<" "<<cuts<<" "<<s.c.probes<<" "<<s.c.steps<<" "<<now()<<endl;
    }
};
int main(int argc,char**argv){
    if(argc<2)return 2;
    int n=atoi(argv[1]);
    if(n<1||n>9)return 2;
    int k=argc>2?atoi(argv[2]):2;
    for(int a=min(k,n);a>=max(0,n-7);a--)for(int b=a;b>=max(0,n-7);b--)for(int c=b;c>=max(0,n-7);c--){
        if(a+b+c>n)continue;
        if(argc>3&&100*a+10*b+c!=atoi(argv[3]))continue;
        Thin(n,a,b,c).run();
    }
}
