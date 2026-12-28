#include "wide.hpp"
using namespace lcs;
#include "hall.hpp"
// Three exterior matchings of size m-1. Two are identity and the
// third has a specified support size. A,B,C count XY,XZ,YZ overlaps.
constexpr int D=M-1;
#ifndef MOVED
#define MOVED 2
#endif
struct Match { unsigned support; U edges; };
using A=array<int,D>;
using V=array<int,M+1>;
int main(int argc,char**argv){
 if(argc!=4&&argc!=6)return 2;
 int shard=argc==6?atoi(argv[4]):0,stride=argc==6?atoi(argv[5]):1;
 if(stride<1||shard<0||shard>=stride)return 2;
 int a=atoi(argv[1]),b=atoi(argv[2]),c=atoi(argv[3]);
 if(a>1||a<b||b<c||c<0||a+b>2||M<6)return 2;
 V X,Y,Z;
 for(int i=0;i<M+1;i++){
 X[i]=min(i,D);
 Y[i]=(i<2-a|| (i>=D&&i<D+a))?D:-1;
 Z[i]=(i<c||(i>=2-a&&i<2-a+2-b-c)||i>=D+2-b)?D:-1;
 }
 vector<V> group;A y;iota(y.begin(),y.end(),0);
 do{
 bool ok=true;V p;
 for(int i=0;i<D;i++){
 p[i]=y[i];if(Y[i]!=Y[y[i]]||Z[i]!=Z[y[i]])ok=false;}
 if(!ok)continue;
 p[D]=D;p[D+1]=D+1;group.push_back(p);
 if(Y[D]==Y[D+1]&&Z[D]==Z[D+1]){swap(p[D],p[D+1]);group.push_back(p);}
 }while(next_permutation(y.begin(),y.end()));
 vector<Match> matches;A perm;iota(perm.begin(),perm.end(),0);
 do{
 unsigned support=0;U w=0;
 for(int i=0;i<D;i++){
 w|=bit(edge(i,perm[i]));if(i!=perm[i])support|=1u<<i;}
 if(popcount(support)!=MOVED)continue;
#ifdef DOUBLES
 bool ok=true;for(int i=0;i<D;i++)if(perm[perm[i]]!=i)ok=false;
 if(!ok)continue;
#endif
 matches.push_back({support,w});
 }while(next_permutation(perm.begin(),perm.end()));
 Search s;
 long long rows=0,n=0,un=0,covered=0,hall=0,hits=0;
 auto start=chrono::steady_clock::now();
 do{
 V col=Y;int k=0;bool ok=true;
 for(int i=0;i<=M;i++)if(col[i]<0){
 col[i]=y[k++];if(col[i]==X[i])ok=false;}
 if(!ok)continue;
 for(auto &p:group){
 V w;
 for(int i=0;i<=M;i++)w[p[i]]=col[i]==D?D:p[col[i]];
 if(w<col){ok=false;break;}}
 if(!ok)continue;
 if(rows++%stride!=shard)continue;
 A z;iota(z.begin(),z.end(),0);
 do{
 V sym=Z;int k=0;unsigned must=0;bool valid=true;
 for(int i=0;i<=M;i++){
 if(sym[i]<0)sym[i]=z[k++];
 int x=X[i],y=col[i],v=sym[i];
 if(y==v&&y!=D){valid=false;break;}
 if(x==v&&x!=D)must|=1u<<x;
 // If the third label is fixed, replacing this packing triple
 // by its diagonal gives a second cover.
 if((x==D)+(y==D)+(v==D)==2)must|=1u<<(x+y+v-2*D);
 }
 if(!valid||popcount(must)>MOVED)continue;
 Graph g;
 for(int i=0;i<=M;i++)g.flip({X[i],col[i],sym[i]});
 for(int i=0;i<D;i++){g.m[0]|=bit(edge(i,i));g.m[1]|=bit(edge(i,i));}
 for(auto [support,w]:matches){
 if(must&~support)continue;
 if(g.m[2]&w)continue;
 g.m[2]^=w;
 ++n;auto r=s.eval(g,false);
 if(r.unique==1){
 un++;covered+=!r.miss;
 if(!r.miss&&!deficiency(s,g))hall++;
 if(r.complete){hits++;cout<<"HIT "<<r.clues<<endl;}}
 g.m[2]^=w;
 }
 }while(next_permutation(z.begin(),z.end()));
 if(rows%12==1+shard)cout<<"ROW "<<rows<<" "<<n<<" "<<un<<" "<<covered<<" "<<hall<<" "<<hits<<endl;
 }while(next_permutation(y.begin(),y.end()));
 cout<<"END "<<a<<b<<c<<" "<<rows<<" "<<n<<" "<<un<<" "<<covered<<" "<<hall<<" "<<hits<<" "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<endl;
}
