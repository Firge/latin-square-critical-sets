#include "core.hpp"
using namespace lcs;
// In the aligned family a paratopy must fix the only blank vertex (8)
// and the vertex matched to the two 8s (7), in each part. Triangles with
// a single 8 then force the same permutation of 0..6 across all parts.
struct Map{
    array<int,3> part{0,1,2};
    array<int,8> val{0,1,2,3,4,5,6,7};
    Triple operator()(Triple a)const{return {val[a[part[0]]],val[a[part[1]]],val[a[part[2]]]};}
};
struct Counter{
    Search s;
    vector<Map> stabilizer;
    array<Triple,48> solution;
    string rep;
    unsigned long long number=0,orbit=0,nodes=0;
    void enumerate(Graph h,int step){
        ++nodes;
        if(step==48){
            ++number;
            string C(81,'.');
            for(auto a:solution)C[9*a[0]+a[1]]='0'+a[2];
            if(rep.empty()||C<rep)rep=C;
            for(size_t i=1;i<stabilizer.size();i++){
                string v(81,'.');
                for(auto a:solution){auto b=stabilizer[i](a);v[9*b[0]+b[1]]='0'+b[2];}
                if(v<C)return;
            }
            ++orbit;
            return;
        }
        int p0=-1,e0=-1,d=10;U best=0;
        for(int p=0;p<3;p++)for(U edges=h.m[p];edges;){
            int e=pop(edges);
            U z=h.common(p,e)&s.opts[p][e];
            int k=pc(z);
            if(k<d){
                if(!k)return;
                d=k;p0=p;e0=e;best=z;
                if(d==1)goto iterate;
            }
        }
        iterate:
        while(best){
            auto a=Triple::from(p0,e0,pop(best));
            solution[step]=a;
            h.flip(a);enumerate(h,step+1);h.flip(a);
        }
    }
};
int main(int argc,char**argv){
    bool countAll=argc>1&&string(argv[1])=="count";
    auto t0=chrono::steady_clock::now();
    vector<string> keys;
    unordered_map<string,int> visited;
    string line;
    while(getline(cin,line)){
        istringstream in(line);string f;in>>f;
        if(f!="HIT")continue;
        for(int i=1;i<=9;i++)in>>f;
        if(!visited.emplace(f,-1).second)throw runtime_error("duplicate");
        keys.push_back(f);
    }
    Graph diag;
    for(int i=0;i<7;i++)diag.flip({i,i,i});
    int no=0;unsigned long long sols=0,orbits=0;
    cout<<"class,logged_graphs,stabilizer,interior_triangles,admissible,solutions,orbits,nodes,graph,example"<<endl;
    for(auto& key:keys){
        if(visited.at(key)!=-1)continue;
        no++;
        Counter v;Graph g=Graph::read(key);
        auto r=v.s.eval(g);
        if(!r.complete)throw runtime_error("invalid representative");
        vector<Triple> core;
        Graph orig=diag;
        for(U m=v.s.c.sol;m;){auto a=v.s.c.tr[pop(m)];core.push_back(a);orig.flip(a);}
        if(!(orig==g)||core.size()!=9)throw runtime_error("not aligned");
        Map f;int members=0;
        do{
            do{
                Graph image=diag;
                for(auto a:core)image.flip(f(a));
                auto it=visited.find(image.str());
                if(it!=visited.end()){
                    if(it->second==-1){it->second=no;members++;}
                    if(it->second!=no)throw runtime_error("orbit overlap");
                }
                if(image==g)v.stabilizer.push_back(f);
            }while(next_permutation(f.val.begin(),f.val.begin()+7));
        }while(next_permutation(f.part.begin(),f.part.end()));
        if(countAll)v.enumerate({{~g.m[0],~g.m[1],~g.m[2]}},0);
        sols+=v.number;orbits+=v.orbit;
        cout<<no<<","<<members<<","<<v.stabilizer.size()<<","<<v.s.c.base<<","<<r.valid<<","<<v.number<<","<<v.orbit<<","<<v.nodes<<","<<key<<","<<(countAll?v.rep:r.clues)<<endl;
    }
    cerr<<"graphs "<<keys.size()<<" representatives "<<no<<" fixed-graph solutions "<<sols<<" C orbits "<<orbits<<" seconds "<<chrono::duration<double>(chrono::steady_clock::now()-t0).count()<<endl;
}
