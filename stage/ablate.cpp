#include "wide.hpp"
#include <map>
using namespace lcs;
#include "hall.hpp"
int main(){
 Graph g;for(int i=0;i<M-1;i++)g.flip({i,i,i});
 string t;while(cin>>t){Triple u(t[0]-48,t[1]-48,t[2]-48);if(!g.free(u))return 2;g.flip(u);}
 Search s;
 auto show=[&](Graph h){
 auto a=s.eval(h);
 cout<<"unique "<<a.unique<<" possible "<<a.possible<<" valid "<<a.valid<<" uncovered "<<a.miss<<" deficiency "<<deficiency(s,h)<<" solved "<<a.complete<<endl;};
 show(g);Triple x;
 for(int p=0;p<3;p++)for(int i=0;i<M;i++)if(pc(g.row(p,i))==3)x.t[p]=i;
 if(!g.has(x))return 3;
 cout<<"remove "<<x.id()<<" ("<<x[0]<<x[1]<<x[2]<<")"<<endl;g.flip(x);show(g);
 int n=0,un=0,covered=0,hall=0,hits=0;
 for(int k=0;k<M*M*M;k++){
 Triple u(k/M/M,k/M%M,k%M);if(!g.free(u))continue;
 g.flip(u);auto a=s.eval(g);n++;if(a.unique==1){
 un++;covered+=!a.miss;hall+=!deficiency(s,g);
 if(a.complete){hits++;cout<<"works "<<u[0]<<u[1]<<u[2]<<endl;}}
 g.flip(u);}
 cout<<"extensions "<<n<<" "<<un<<" "<<covered<<" "<<hall<<" "<<hits<<endl;
}
