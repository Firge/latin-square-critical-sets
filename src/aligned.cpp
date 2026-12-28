#include "core.hpp"
using namespace lcs;
// Enumerate regular cores with three aligned matchings. Fix the two
// occurrences of each unmatched vertex at positions (0,1),(2,3),(4,5).
// If a triple contains two unmatched vertices, deleting that triple
// and adding the matching triple at its third vertex gives a second cover.
int main(int argc,char**argv){
    int start=argc>1?atoi(argv[1]):0, end=argc>2?atoi(argv[2]):5040;
    array<int,7> y={0,1,2,3,4,5,6};
    Graph m;
    for(int i=0;i<7;i++)m.flip({i,i,i});
    long long n=0,un=0,hits=0,cuts=0;
    int best=-1000000,idx=-1; Search solve;
    auto t0=chrono::steady_clock::now();
    auto timing=[&](){return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
    do{
        ++idx;
        if(idx<start||idx>=end)continue;
        if(y[0]>y[1])continue;
        int x[]={7,7,0,1,2,3,4,5,6};
        int c[]={y[0],y[1],7,7,y[2],y[3],y[4],y[5],y[6]};
        bool valid=true;
        for(int i=0;i<9;i++)if(x[i]==c[i])valid=false;
        if(!valid)continue;
        array<int,7> z={0,1,2,3,4,5,6};
        do{
            int a[]={z[0],z[1],z[2],z[3],7,7,z[4],z[5],z[6]};
            Graph g=m;bool ok=true;
            for(int i=0;i<9;i++){
                if(a[i]==c[i]||a[i]==x[i]){ok=false;break;}
                g.flip({x[i],c[i],a[i]});
            }
            if(!ok)continue;
            ++n;
            auto r=solve.eval(g,true,50000);
            if(r.unique!=1)continue;
            un++;
            int score=r.valid-4*r.miss-r.singles;
            if(r.complete)++hits;
            if(r.cut)++cuts;
            if(score>best||r.complete||r.cut){
                cout<<(r.complete?"HIT":(r.cut?"CUT":"BEST"))<<" "<<idx<<" "<<n<<" "<<un<<" "<<timing()<<" "<<r.miss<<" "<<r.singles<<" "<<r.valid<<" "<<solve.c.base<<" "<<g.str()<<" "<<(r.complete?r.clues:"-")<<endl;
                best=max(best,score);
            }
        }while(next_permutation(z.begin(),z.end()));
        if(idx%100==0)cerr<<"progress "<<idx<<" "<<n<<" "<<un<<" "<<timing()<<endl;
    }while(next_permutation(y.begin(),y.end()));
    cout<<"END "<<start<<" "<<end<<" "<<n<<" "<<un<<" "<<hits<<" "<<cuts<<" "<<solve.c.probes<<" "<<solve.c.steps<<" "<<timing()<<endl;
}
