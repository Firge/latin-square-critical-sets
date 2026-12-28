#include "wide.hpp"
using namespace lcs;
#include "hall.hpp"
int main(){
 Search s;string grid;
 long long n=0,un=0,covered=0,hall=0,hits=0,inputs=0;
 while(cin>>grid){
 Graph g=Graph::fromclues(grid);s.c.init(g);
 if(s.c.solve()!=1)return 2;
 vector<Triple> pack;
 for(U q=s.c.sol;q;)pack.push_back(s.c.tr[pop(q)]);
 if(pack.size()!=M+2)return 3;
 ++inputs;
 for(auto a:pack)for(auto b:pack)if(a.id()<b.id()){
 Graph h=g;h.flip(a);h.flip(b);
 for(int k=0;k<M*M*M;k++){
 Triple u(k/M/M,k/M%M,k%M);
 if(!h.free(u))continue;
 h.flip(u);n++;auto ans=s.eval(h,false);
 if(ans.unique==1){un++;covered+=!ans.miss;
 if(!ans.miss&&!deficiency(s,h))hall++;
 if(ans.complete){hits++;cout<<"HIT "<<inputs<<" "<<ans.clues<<endl;}}
 h.flip(u);
 }
 }
 if(inputs%100==0)cout<<"ROW "<<inputs<<" "<<n<<" "<<un<<" "<<covered<<" "<<hall<<" "<<hits<<endl;
 }
 cout<<"END "<<inputs<<" "<<n<<" "<<un<<" "<<covered<<" "<<hall<<" "<<hits<<endl;
}
