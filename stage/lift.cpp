#include "wide.hpp"
using namespace lcs;
// Insert a matched label just before the old special label. The old
// unmatched label retains its name. Rewire three packing triples.
int lift(int argc,string g){
 if(g.size()!=M*M)return 2;
 string grid(N*N,'.');
 for(int i=0;i<M-1;i++)for(int j=0;j<M-1;j++)grid[N*i+j]=g[M*i+j];
 Graph h=Graph::fromclues(grid);
 for(int p=0;p<3;p++)for(int i=0;i<M-1;i++)
 h.m[p]^=bit(edge(i,M-1))|bit(edge(M-1,i));
 Search s;
 // Strip the new diagonal before recovering the old interior packing.
 h.flip({M-1,M-1,M-1});
 // With isolated new vertices, use the known aligned matchings instead.
 for(int i=0;i<M-2;i++)h.flip({i,i,i});
 vector<Triple> pack;
 long long trials=0,un=0,zero=0,hits=0;
 int best=999;
 auto test=[&](Graph q){
 ++trials;auto a=s.eval(q,false);
 if(a.unique!=1)return;
 un++;zero+=!a.miss;hits+=a.complete;
 if(a.complete||a.miss<best){
 best=a.miss;cout<<(a.complete?"HIT ":"BEST ")<<trials<<" "<<un<<" "<<zero<<" "<<a.valid<<" "<<a.clues<<endl;}
 };
 function<void(Graph)> dfs=[&](Graph rem){
 if(rem.size()){
 int ij=fst(rem.m[0]);
 for(U w=rem.common(0,ij);w;){
 auto a=Triple::from(0,ij,pop(w));rem.flip(a);pack.push_back(a);dfs(rem);pack.pop_back();rem.flip(a);}
 return;}
 int n=pack.size();
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<n;k++){
 if(i==j||j==k||i==k)continue;
 auto b=pack;Triple a(b[i][0],b[j][1],b[k][2]);
 b[i].t[0]=b[j].t[1]=b[k].t[2]=M-1;b.push_back(a);
 Graph q;for(int l=0;l<M;l++)if(l!=M-2)q.flip({l,l,l});
 bool ok=true;for(auto u:b){if(!q.free(u)){ok=false;break;}q.flip(u);}if(!ok)continue;
 test(q);
 if(argc>1){
 s.c.init(q);if(s.c.solve()!=1)continue;
 for(int x=0;x<M*M*M;x++){Triple v(x/M/M,x/M%M,x%M);if(q.free(v)){q.flip(v);test(q);q.flip(v);}}
 }
 }
 };
 dfs(h);cout<<"END "<<trials<<" "<<un<<" "<<zero<<" "<<hits<<endl;return 0;
}

int main(int argc,char**argv){
 string t,g;int i=0;
 while(cin>>t){
 g+=t;if(g.size()<M*M)continue;
 cout<<"INPUT "<<++i<<" "<<g<<endl;
 if(lift(argc,g))return 2;
 g.clear();}
 return !g.empty()||!i;
}
