#include "wide.hpp"
using namespace lcs;
// Invert the three-coordinate split, preserving the unmatched label.
int main(){
 vector<Triple> b;string t;
 while(cin>>t)b.emplace_back(t[0]-48,t[1]-48,t[2]-48);
 Search s;int tested=0,un=0,zero=0,hits=0;
 auto orig=b;
 for(int p0=0;p0<3;p0++)for(int x=0;x<int(b.size());x++)for(int y=0;y<x;y++){
 b=orig;swap(b[x].t[p0],b[y].t[p0]);
 for(int k=0;k<M;k++){
 bool ok=true;
 for(int p=0;p<3;p++)if(count_if(b.begin(),b.end(),[&](Triple u){return u[p]==k;})!=1)ok=false;
 if(!ok)continue;
 for(auto a:b){
 if(a[0]==k||a[1]==k||a[2]==k)continue;
 Graph g;for(int i=0;i<M-1;i++)g.flip({i,i,i});
 ok=true;string key;
 for(auto u:b)if(u.id()!=a.id()){
 for(int p=0;p<3;p++){
 int x=u[p]==k?a[p]:u[p];u.t[p]=x-(x>k);key+=digit(u[p]);}
 key+=' ';
 if(!g.free(u)){ok=false;break;}g.flip(u);}
 if(!ok)continue;
 tested++;auto z=s.eval(g);un+=z.unique==1;zero+=!z.miss;
 if(z.complete){hits++;cout<<"HIT "<<k<<" "<<key<<z.clues<<endl;}
 }
 }
 }
 cout<<"END "<<tested<<" "<<un<<" "<<zero<<" "<<hits<<endl;
}
