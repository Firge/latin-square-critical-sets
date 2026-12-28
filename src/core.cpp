#include "core.hpp"
using namespace lcs;
int main(int argc,char** argv){
    Search s;
    string key;bool show=false;
    for(int i=1;i<argc;i++){
        string a=argv[i];
        if(a=="centre")s.c.centre_clue=true;
        else if(a=="details")show=true;
        else return 2;
    }
    while(cin>>key){
        Graph g=key.size()==48?Graph::read(key):Graph::fromclues(key);
        auto a=s.eval(g);
        cout<<g.str()<<" "<<a.unique<<" "<<s.c.base<<" "<<a.miss<<" "<<a.valid<<" "<<a.singles<<" "<<a.possible<<" "<<a.nodes<<" "<<(a.complete?a.clues:"-")<<" "<<(a.unique==1?s.c.holes():"-");
        if(show&&a.unique==1){
            cout<<" ";
            for(int i=0;i<64;i++)cout<<hex<<setw(2)<<setfill('0')<<int(s.opts[0][i])<<dec;
        }
        cout<<endl;
    }
}
