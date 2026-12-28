#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
// Search common aligned subpackings. 8 old matched labels inject into 9.
int main(){
 vector<string> old;string t;
 for(int i=0;i<11;i++){if(!(cin>>t))return 2;old.push_back(t);}
 bool has[1000]={};bool pairUsed[3][100]={};
 for(int i=0;i<12;i++){
 if(!(cin>>t))return 2;has[stoi(t)]=true;
 for(int p=0;p<3;p++)pairUsed[p][10*(t[p]-48)+t[(p+1)%3]-48]=true;}
 array<int,3> perm={0,1,2};
 int best=-1;
 do{
 array<int,9> v;iota(v.begin(),v.end(),0);
 do{
 int score=0;string names;
 for(auto &a:old){
 int u[3];
 for(int p=0;p<3;p++){int x=a[perm[p]]-48;u[p]=x==8?9:v[x];}
 score+=100*has[100*u[0]+10*u[1]+u[2]];
 for(int p=0;p<3;p++)score+=pairUsed[p][10*u[p]+u[(p+1)%3]];
 }
 if(score>best){
 best=score;cout<<score<<" ";for(int p:perm)cout<<p;cout<<" ";for(int x:v)cout<<x;
 for(auto &a:old){cout<<" ";for(int p:perm)cout<<(a[p]=='8'?9:v[a[p]-48]);}cout<<endl;}
 }while(next_permutation(v.begin(),v.end()));
 }while(next_permutation(perm.begin(),perm.end()));
}
