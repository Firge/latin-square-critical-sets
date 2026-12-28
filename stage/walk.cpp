#include "wide.hpp"
using namespace lcs;
#include "hall.hpp"
int main(int argc,char**argv){
 if(argc!=4)return 2;
 int extra=atoi(argv[1]),seed=atoi(argv[2]),rounds=atoi(argv[3]);
 mt19937 rng(seed);auto pick=[&](int n){return int(rng()%n);};
 Graph base;for(int i=0;i<M-1;i++)base.flip({i,i,i});
 Search s;long long tries=0,un=0,zero=0,hits=0;
 int record=-999999;auto start=chrono::steady_clock::now();
 for(int r=0;r<rounds;r++){
#ifdef TWIST
 base=Graph{};
 for(int i=0;i<M-1;i++){
 base.m[0]|=bit(edge(i,i));base.m[1]|=bit(edge(i,i));base.m[2]|=bit(edge(i,i<2?1-i:i));}
#endif
#ifdef PERFECT
 base=Graph{};
 vector<int> perm(M);iota(perm.begin(),perm.end(),0);
 shuffle(perm.begin(),perm.end(),rng);
 for(int i=0;i<M;i++){
 base.m[0]|=bit(edge(i,i));base.m[1]|=bit(edge(i,i));base.m[2]|=bit(edge(i,perm[i]));}
#endif
 vector<Triple> current;int score=-999999;
 for(int step=0;step<2500;){
 auto b=current;
 if(b.empty()){
 vector<int> v;
 for(int i=0;i<M;i++)v.push_back(i);
#ifndef PERFECT
 v.push_back(M-1);
#endif
 for(int i:v)b.emplace_back(i,0,0);
 for(int p=1;p<3;p++){
 shuffle(v.begin(),v.end(),rng);
 for(int i=0;i<int(v.size());i++)b[i].t[p]=v[i];}
 }else{
 for(int z=1+int(pick(5)==0);z;z--){
 int i=pick(b.size()),j=pick(b.size()),p=pick(3);
 if(i==j)continue;
 if(pick(5)==0)b[i].t[p]=pick(M);
 else swap(b[i].t[p],b[j].t[p]);}
 if(equal(b.begin(),b.end(),current.begin(),[](Triple x,Triple y){return x.id()==y.id();}))continue;
 }
 Graph g=base;bool ok=true;
 for(auto u:b){if(!g.free(u)){ok=false;break;}g.flip(u);}
 if(!ok)continue;
 if(current.empty()){
 for(int i=0;i<extra;i++){
 Triple u;do{u={pick(M),pick(M),pick(M)};}while(!g.free(u));b.push_back(u);g.flip(u);}
 }
 ++tries;++step;
#ifdef CENTER
 s.c.centre_clue=false;s.c.init(g);
 if(s.c.solve()!=2)continue;
 s.c.centre_clue=true;
#endif
#if defined(TIP) || defined(EDGE)
 s.c.fixedTip=false;s.c.fixedPart=-1;s.c.init(g);
 if(s.c.solve()!=2)continue;
#ifdef TIP
 if(!s.c.normal)continue;
 s.c.fixedTip=true;
#else
 s.c.fixedPart=0;s.c.fixedEdge=edge(0,0);
#endif
#endif
 auto a=s.eval(g);if(a.unique!=1)continue;
#ifdef TIP
 if(a.complete)a.clues[N*(M-1)+M]=digit(M);
#elif defined(EDGE)
 if(a.complete)a.clues[0]=digit(M);
#endif
 un++;zero+=!a.miss;hits+=a.complete;
 int val=a.valid-14*a.miss-3*a.singles;
#ifdef HALL
 val=a.valid/3-4*a.miss-a.singles-6*deficiency(s,g);
#endif
 if(val>record||a.complete){
 record=max(record,val);
 cout<<(a.complete?"HIT ":"BEST ")<<r<<" "<<tries<<" "<<un<<" "<<zero<<" "<<hits<<" "<<a.miss<<" "<<a.singles<<" "<<a.valid<<" ";
 for(auto u:b)cout<<u[0]<<u[1]<<u[2]<<" ";
 cout<<g.str()<<" "<<a.clues<<endl;
 if(hits>=3)return 0;}
 double temp=2+16*(1-step/2500.);
 if(val>=score||exp((val-score)/temp)>generate_canonical<double,32>(rng)){score=val;current=b;}
 }
 if(r%10==0)cout<<"ROW "<<r<<" "<<tries<<" "<<un<<" "<<zero<<" "<<hits<<" "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<endl;
 }
 cout<<"END "<<tries<<" "<<un<<" "<<zero<<" "<<hits<<endl;
}
