#include "wide.hpp"
using namespace lcs;
#include "hall.hpp"
using A=array<int,M-1>;
int main(int argc,char**argv){
 Search s;
 if(argc==1){
 string g,t;while(cin>>t)g+=t;
 auto h=Graph::fromclues(g);auto a=s.eval(h);
 cout<<a.unique<<" "<<a.miss<<" "<<a.valid<<" "<<a.complete<<" "<<a.clues<<endl;
 if(a.unique==1)cout<<s.c.holes()<<endl;
 return 0;}
 int passed=0;
 if(argc!=3||atoi(argv[2])<1||M<5)return 2;
 int shard=atoi(argv[1]),stride=atoi(argv[2]);
 A y; iota(y.begin(),y.end(),0);
 vector<A> group;do{if(y[0]<2&&y[1]<2&&y[2]/2==1&&y[3]/2==1)group.push_back(y);}while(next_permutation(y.begin(),y.end()));
 long long num=0,un=0,hits=0,zero=0;int idx=-1,best=999;
 auto start=chrono::steady_clock::now();
 do{
 if(y[0]>y[1])continue;
 bool ok=true;
 for(int i=4;i<=M;i++)if(y[i-2]==i-2)ok=false;
 if(!ok)continue;
 for(auto p:group){
 A b;b[0]=min(p[y[0]],p[y[1]]);b[1]=max(p[y[0]],p[y[1]]);
 for(int i=2;i<M-1;i++)b[p[i]]=p[y[i]];
 if(b<y){ok=false;break;}}
 if(!ok||++idx%stride!=shard)continue;
 Graph base;for(int i=0;i<M-1;i++)base.flip({i,i,i});
 A z;iota(z.begin(),z.end(),0);
 do{
 Graph g=base;ok=true;
 Triple pack[M+1];
 for(int i=0;i<=M;i++){
 int x=i<2?M-1:i-2,c=i<2?y[i]:i<4?M-1:y[i-2],v=i<4?z[i]:i<6?M-1:z[i-2];
 if(v==x||v==c){ok=false;break;}pack[i]={x,c,v};g.flip(pack[i]);}
 if(!ok)continue;
#ifdef MOVE
 Graph orig=g;
 for(Triple t:pack)for(int r=0;r<M;r++){
 if(r==t[0])continue;
 g=orig;g.flip(t);Triple u(r,t[1],t[2]);
 if(!g.free(u))continue;
 g.flip(u);num++;
 auto a=s.eval(g,false);
#elif defined(SWAP)
 Graph orig=g;
 for(int i=0;i<M-1;i++)for(int j=0;j<i;j++){
 g=orig;
 U mask=bit(edge(i,j))|bit(edge(j,i));
 if(g.m[2]&mask)continue;
 g.m[2]^=mask|bit(edge(i,i))|bit(edge(j,j));
 num++;
 auto a=s.eval(g,false);
#else
 num++;
#ifdef EXTRA
 s.c.init(g);if(s.c.solve()!=1)continue;
 Graph orig=g;
 for(int k=0;k<M*M*M;k++){
 Triple u(k/M/M,k/M%M,k%M);
 g=orig;if(!g.free(u))continue;
 g.flip(u);auto a=s.eval(g,false);
#else
 auto a=s.eval(g);
#endif
#endif
 if(a.unique!=1)continue;
 if(!a.miss&&!deficiency(s,g))passed++;
#ifdef AUDIT
 if(!a.miss)cout<<"AUDIT "<<g.str()<<" "<<a.valid<<" "<<deficiency(s,g)<<endl;
#endif
 un++;zero+=!a.miss;hits+=a.complete;
 if(a.miss<best||a.complete){
 best=min(best,a.miss);cout<<(a.complete?"HIT ":"BEST ")<<idx<<" "<<num<<" "<<a.miss<<" "<<a.singles<<" "<<a.valid<<" "<<g.str()<<" "<<a.clues<<endl;}
#if defined(EXTRA) || defined(SWAP) || defined(MOVE)
 }
#endif
 }while(next_permutation(z.begin(),z.end()));
 cout<<"ROW "<<idx<<" "<<num<<" "<<un<<" "<<zero<<" "<<hits<<" "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<endl;
 }while(next_permutation(y.begin(),y.end()));
 cout<<"END "<<idx+1<<" Hall "<<passed<<endl;
}
