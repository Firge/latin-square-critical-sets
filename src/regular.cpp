#include "core.hpp"
#include <map>
#include <set>
using namespace lcs;
// The vertices of a part incident to a matching are 0..order-1.
// mode A has a seven-edge exterior matching on each side and eight
// interior triples. Mode B has eight edges per matching, seven triples.
// Mode C fixes the central clue, eight edges and eight triples.
// In this enumeration each vertex has degree 1 or 2 in the core.
using Perm=array<int,8>;
const Perm idperm{0,1,2,3,4,5,6,7};
U matching(const Perm& a,int n){
    U m=0;for(int i=0;i<n;++i)m|=bit(edge(i,a[i]));return m;
}
int kind(const Perm& p,int n){
    int seen=0,id=0;
    for(int i=0;i<n;i++)if(!(seen&(1<<i))){
        int j=i,d=0;
        do{seen|=1<<j;j=p[j];++d;}while(j!=i);
        id+=1<<(3*(d-1));
    }
    return id;
}
struct Regular{
    Search s;
    string type;
    int order=7,n=8;
    array<Triple,8> t;
    Perm pattern{};
    int low[3]{};
    Graph origin{};
    vector<U> matches[3];
    long long total=0,pass=0,uniq=0,hits=0,cuts=0,partial=0,unknown=0;
    int best=-1000000;
    chrono::steady_clock::time_point t0=chrono::steady_clock::now();
    double now(){return chrono::duration<double>(chrono::steady_clock::now()-t0).count();}
    // Orientations of the first matching in the same orbit under slot
    // permutations preserving all unmatched labels give the same cases.
    void prepare(){
        for(int i=0;i<n;i++)origin.flip(t[i]);
        for(int p=0;p<3;p++){
            low[p]=-1;
            for(int i=0;i<8;i++){
                int d=pc(origin.row(p,i))+(i<order);
                if(d<1||d>2)throw runtime_error("degree");
                if(d==1)low[p]=i;
            }
        }
        vector<pair<Perm,Perm>> group;
        if(order==7){
            Perm indices=idperm;
            do{
                bool ok=true;
                for(int i=0;i<n;i++)ok&=pattern[i]==pattern[indices[i]];
                if(!ok)continue;
                Perm a=idperm,b=idperm;
                for(int i=0;i<n;i++){
                    a[t[i][0]]=t[indices[i]][0];
                    b[t[i][1]]=t[indices[i]][1];
                }
                group.emplace_back(a,b);
            }while(next_permutation(indices.begin(),indices.end()));
        }
        Perm perm=idperm;
        set<int> seen;
        do{
            U m=matching(perm,order);
            for(int p=0;p<3;p++)if(!(origin.m[p]&m)){
                if(!p){
                    if(order==8){
                        if(!seen.insert(kind(perm,8)).second)continue;
                    }else{
                        bool keep=true;
                        for(auto& [a,b]:group){
                            U v=0;
                            for(int i=0;i<7;i++)v|=bit(edge(a[i],b[perm[i]]));
                            if(v<m){keep=false;break;}
                        }
                        if(!keep)continue;
                    }
                }
                matches[p].push_back(m);
            }
        }while(next_permutation(perm.begin(),perm.begin()+order));
    }
    inline bool lowtest(Graph g){
        // For a degree-one vertex all but at most four incident clues
        // have neither cross edge to its two neighbours. Unless those
        // neighbours are joined, such a clue has no alternative at removal.
        for(int p=0;p<3;p++)if(low[p]>=0){
            int i=low[p],j=fst(g.row(p,i)),k=fst(g.col(prevpart(p),i));
            if(!(g.m[nextpart(p)]&bit(edge(j,k))))return false;
        }
        return true;
    }
    void test(Graph g){
        ++pass;
        auto& c=s.c;
        c.init(g);
        if(c.solve()!=1)return;
        if(c.centre_clue){
            c.centre_clue=false;int count=c.solve();c.centre_clue=true;
            if(count<2)return;
        }
        ++uniq;
        Graph h{{~g.m[0],~g.m[1],~g.m[2]}};
        // Every pair missing from g must occur in some admissible clue.
        // Probe the starved vertices first; this is only an early rejection.
        for(int p=0;p<3;p++)if(low[p]>=0){
            int i=low[p];
            for(U js=h.row(p,i);js;){
                int j=pop(js),ij=edge(i,j);
                U w=h.common(p,ij);
                bool ok=false;
                while(w)if(c.alternate(Triple::from(p,ij,pop(w)))){ok=true;break;}
                if(!ok)return;
            }
        }
        ++partial;
        auto a=s.eval(g,false,100000);
        if(a.unique!=1)throw runtime_error("inconsistent recheck");
        if(a.miss)return;
        ++unknown;
        int score=a.valid-a.singles;
        hits+=a.complete;cuts+=a.cut;
        if(score>best||a.cut||(a.complete&&hits<=16)){
            cout<<(a.complete?"HIT":(a.cut?"CUT":"BEST"))<<" "<<type<<" "<<total<<" "<<uniq<<" "<<now()<<" "<<a.miss<<" "<<a.singles<<" "<<a.valid<<" "<<g.str()<<" "<<(a.complete?a.clues:"-")<<endl;
            best=max(best,score);
        }
    }
    void run(int first,int last){
        prepare();
        int k=matches[0].size();
        cout<<"START "<<type<<" "<<k<<" "<<matches[1].size()<<" "<<matches[2].size()<<" "<<first<<" "<<min(k,last)<<endl;
        for(int i=first;i<min(k,last);i++){
            Graph g=origin;g.m[0]|=matches[0][i];
            for(auto b:matches[1]){
                g.m[1]=origin.m[1]|b;
                // For low middle vertex y, the other two endpoints must
                // be joined in side 2. Bypass that matching's loop when
                // impossible. No counting shortcut is required for correctness.
                U demand=0;
                if(low[1]>=0){
                    int y=low[1],z=fst(g.row(1,y)),x=fst(g.col(0,y));
                    demand=bit(edge(z,x))&~origin.m[2];
                }
                for(auto d:matches[2]){
                    ++total;
                    if(demand&&!(d&demand))continue;
                    g.m[2]=origin.m[2]|d;
                    if(!lowtest(g))continue;
                    if(type=="B"){
                        bool alt=false;
                        for(U v=matches[0][i];v;){
                            int e=pop(v),j=e%8;
                            if((d&bit(edge(fst((b>>(8*j))&255),e/8)))){alt=true;break;}
                        }
                        if(alt)continue;
                    }
                    test(g);
                }
            }
            cout<<"CHECKPOINT "<<type<<" "<<i+1<<" "<<total<<" "<<pass<<" "<<uniq<<" "<<partial<<" "<<unknown<<" "<<hits<<" "<<cuts<<" "<<now()<<endl;
        }
        cout<<"END "<<type<<" "<<total<<" "<<pass<<" "<<uniq<<" "<<partial<<" "<<unknown<<" "<<hits<<" "<<cuts<<" "<<s.c.probes<<" "<<s.c.steps<<" "<<now()<<endl;
    }
};
int main(int argc,char**argv){
    string which=argc>1?argv[1]:"list";
    int first=argc>2?atoi(argv[2]):0,last=argc>3?atoi(argv[3]):100000;
    if(which=="B"||which=="C"){
        Regular r;r.type=which;r.order=8;r.n=which=="B"?7:8;r.s.c.centre_clue=which=="C";
        for(int i=0;i<r.n;i++)r.t[i]={i,i,i};
        r.run(first,last);return 0;
    }
    for(int x=2;x>=1;x--)for(int y=x;y>=1;y--)for(int z=y;z>=1;z--)
    for(int a=0;a<2;a++)for(int b=0;b<2;b++)for(int c=0;c<2;c++){
        if(a+c>x||a+b>y||b+c>z)continue;
        if((x==y&&c>b)||(y==z&&a>c)||(x==z&&a>b))continue;
        // Slots with two unmatched vertices are possible. A slot with
        // three gives a second cover on deleting that triple.
        string tag=string("A")+to_string(100*x+10*y+z)+"_"+to_string(a)+to_string(b)+to_string(c);
        if(which=="list"){cout<<tag<<endl;continue;}
        if(which!=tag)continue;
        Regular r;r.type=tag;int i=0;
        for(auto [v,k]:{pair{3,a},pair{6,b},pair{5,c},pair{1,x-a-c},pair{2,y-a-b},pair{4,z-b-c}})for(int j=0;j<k;j++)r.pattern[i++]=v;
        int cnt[3]={0,0,0};
        for(i=0;i<8;i++)for(int p=0;p<3;p++)r.t[i].t[p]=(r.pattern[i]&(1<<p))?7:cnt[p]++;
        r.run(first,last);
        return 0;
    }
    return which=="list"?0:2;
}
