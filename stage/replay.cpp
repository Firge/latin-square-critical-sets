#include "wide.hpp"
using namespace lcs;
int main(){
 Graph g;
 for(int i=0;i<M-1;i++)g.flip({i,i,i});
 string t;while(cin>>t){
 if(t.size()!=3||t.find_first_not_of(string("0123456789",M))!=string::npos)return 2;
 Triple a(t[0]-'0',t[1]-'0',t[2]-'0');
 if(!g.free(a))return 3;
 g.flip(a);}
 Search s;auto a=s.eval(g);
 if(!a.complete)return 4;
 cerr<<g.size()<<" edges per projection, "<<s.c.base<<" triangles, "<<a.valid<<" usable of "<<a.possible<<" candidates, "<<a.nodes<<" reconstruction nodes\n";
 for(int i=0;i<N;i++)cout<<a.clues.substr(N*i,N)<<'\n';
}
