#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>
using namespace std;
using P=vector<string>;
string key(P a){sort(a.begin(),a.end());string s;for(auto t:a)s+=t;return s;}
int main(){
 P start(9);ifstream f("stage/48.pack");for(auto &t:start)f>>t;
 unordered_map<string,string> iso;
 string perm="012";do{
 string label="0123456";do{
 P a=start;for(auto&t:a){auto r=t;for(int p=0;p<3;p++){int x=r[perm[p]-48]-48;t[p]=x==7?'7':label[x];}}
 iso[key(a)]=perm+" "+label;
 }while(next_permutation(label.begin(),label.end()));
 }while(next_permutation(perm.begin(),perm.end()));
 string line;
 while(getline(cin,line)){
 istringstream in(line);string h,k;in>>h>>k;if(h!="HIT")continue;
 P orig(11);for(auto&t:orig)in>>t;
 for(int drop=0;drop<11;drop++){
 P B=orig;B.erase(B.begin()+drop);
 bool regular=true;
 for(int p=0;p<3;p++)for(char v='0';v<='8';v++)
 if(count_if(B.begin(),B.end(),[&](string a){return a[p]==v;})!=1+(v=='8'))regular=false;
 if(!regular)continue;
 for(int p=0;p<3;p++)for(int x=0;x<10;x++)for(int y=0;y<x;y++){
 P C=B;swap(C[x][p],C[y][p]);
 for(char l='0';l<'8';l++)for(int j=0;j<10;j++)if(C[j].find(l)==string::npos){
 P a=C;auto split=a[j];a.erase(a.begin()+j);
 for(auto&t:a)for(int q=0;q<3;q++){if(t[q]==l)t[q]=split[q];if(t[q]>l)t[q]--;}
 for(int q=0;q<3;q++)for(int i=0;i<9;i++)for(int u=0;u<i;u++){
 swap(a[i][q],a[u][q]);
 auto it=iso.find(key(a));
 if(it!=iso.end()){
 cout<<line<<"\ndrop "<<orig[drop]<<" swap "<<B[x]<<" "<<B[y]<<" "<<p<<" contract "<<l<<" "<<split<<" swap "<<a[i]<<" "<<a[u]<<" "<<q<<" map "<<it->second<<endl;return 0;}
 swap(a[i][q],a[u][q]);
 }
 }
 }
 }
 }
 return 1;
}
