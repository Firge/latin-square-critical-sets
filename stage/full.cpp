#include "wide.hpp"
using namespace lcs;
using A=array<int,M>;
// Sanity check the full matching path count, including every usable
// complement triangle with exactly one open path.
int main(){
 vector<A> ds;A a;iota(a.begin(),a.end(),0);
 if(M<=5)do{
 bool ok=true;for(int i=0;i<M;i++)ok&=a[i]!=i;
 if(ok)ds.push_back(a);
 }while(next_permutation(a.begin(),a.end()));
 mt19937 rng(19);long long n=ds.size(),cases=n?n*n*n:20000;
 Search s;long long un=0,single=0,hits=0;
 for(long long z=0;z<cases;z++){
 Graph g;for(int i=0;i<M;i++)g.flip({i,i,i});
 long long k=z;
 for(int p=0;p<3;p++){
 if(n){a=ds[k%n];k/=n;}
 else{bool ok;do{shuffle(a.begin(),a.end(),rng);ok=true;for(int i=0;i<M;i++)ok&=a[i]!=i;}while(!ok);}
 for(int i=0;i<M;i++)g.m[p]|=bit(edge(i,a[i]));}
 auto ans=s.eval(g);if(ans.unique!=1)continue;
 un++;hits+=ans.complete;
 int h=s.c.base-M, paths=0;
 bool mixed[3][M]={},used[M]={};
 for(int i=0;i<s.c.base;i++){
 auto t=s.c.tr[i];if(t[0]==t[1]&&t[1]==t[2])continue;
 int p=0;while(p<3&&t[nextpart(p)]!=t[prevpart(p)])p++;
 if(p==3||used[t[nextpart(p)]])return 2;
 used[t[nextpart(p)]]=mixed[p][t[nextpart(p)]]=true;
 }
 for(int p=0;p<3;p++)for(U w=FULL^g.m[p];w;)paths+=pc(g.common(p,pop(w)));
 if(paths!=9*M-3*h)return 3;
 for(U w=FULL^g.m[0];w;){
 int ij=pop(w);
 for(U v=s.opts[0][ij];v;){
 auto t=Triple::from(0,ij,pop(v));int count=0;bool ok=false;
 for(int p=0;p<3;p++)for(U q=g.common(p,t.e(p));q;){
 int r=pop(q);count++;ok|=mixed[prevpart(p)][r];}
 if(!count||(count==1&&!ok))return 4;
 single+=count==1;
 }}
 if(M>=7&&ans.complete)return 5;
 }
 cout<<M<<" "<<cases<<" "<<un<<" "<<single<<" "<<hits<<endl;
}
