#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// The three special vertices (blank row / column / symbol) are labelled 8.
// G[p] stores edges of the hole graph from part p to p+1 modulo three,
// with all edges incident to a special vertex implicit.
namespace lcs {
using namespace std;
using u8=uint8_t;
using U=uint64_t;
using W=uint32_t;
inline constexpr U bit(int i){return U(1)<<i;}
inline int fst(U m){return countr_zero(m);}
inline int pc(U m){return popcount(m);}
inline int pop(U &m){int i=fst(m);m&=m-1;return i;}
inline int nextpart(int p){return (p+1)%3;}
inline int prevpart(int p){return (p+2)%3;}
inline int edge(int i,int j){return 8*i+j;}
inline W vertex(int x,int y,int z){return (1u<<x)|(256u<<y)|(65536u<<z);}
struct Triple {
    u8 t[3]{};
    Triple()=default;
    Triple(int x,int y,int z):t{u8(x),u8(y),u8(z)}{}
    int operator[](int i)const{return t[i];}
    int id()const{return t[0]*64+t[1]*8+t[2];}
    int e(int p)const{return edge(t[p],t[nextpart(p)]);}
    W v()const{return vertex(t[0],t[1],t[2]);}
    static Triple from(int p,int ij,int k){
        switch(p){case 0:return {ij/8,ij%8,k};case 1:return {k,ij/8,ij%8};default:return {ij%8,k,ij/8};}
    }
};
struct Graph {
    U m[3]{};
    bool operator==(const Graph&)const=default;
    int size()const{return pc(m[0]);}
    int clues()const{return 64-size();}
    bool free(Triple a)const{return !((m[0]&bit(a.e(0)))|(m[1]&bit(a.e(1)))|(m[2]&bit(a.e(2))));}
    bool has(Triple a)const{return (m[0]&bit(a.e(0)))&&(m[1]&bit(a.e(1)))&&(m[2]&bit(a.e(2)));}
    void flip(Triple a){for(int p=0;p<3;p++)m[p]^=bit(a.e(p));}
    unsigned row(int p,int i)const{return unsigned(m[p]>>(8*i))&255U;}
    unsigned col(int p,int j)const{
        return unsigned(((((m[p]>>j)&0x0101010101010101ULL)*0x0102040810204080ULL)>>56)&255);
    }
    unsigned common(int p,int ij)const{return row(nextpart(p),ij%8)&col(prevpart(p),ij/8);}
    bool balanced()const{
        for(int p=0;p<3;p++)for(int i=0;i<8;i++)
            if(pc(row(p,i))!=pc(col(prevpart(p),i)))return false;
        return true;
    }
    string str()const{
        ostringstream s;s<<hex<<setfill('0');for(auto x:m)s<<setw(16)<<x;
        return s.str();
    }
    static Graph read(string s){
        Graph g;
        if(s.size()!=48||s.find_first_not_of("0123456789abcdefABCDEF")!=string::npos)throw runtime_error("invalid graph");
        for(int p=0;p<3;p++)g.m[p]=stoull(s.substr(16*p,16),nullptr,16);
        if(!g.balanced())throw runtime_error("unbalanced graph");
        return g;
    }
    static Graph fromclues(string s){
        if(s.size()!=81)throw runtime_error("bad grid size");
        Graph g{{~U(0),~U(0),~U(0)}};
        for(int i=0;i<81;i++)if(s[i]!='.'){
            if(i/9==8||i%9==8||s[i]<'0'||s[i]>'7')throw runtime_error("need three blank lines indexed 8");
            Triple a(i/9,i%9,s[i]-'0');
            if(!g.has(a))throw runtime_error("repeated pair");
            g.flip(a);
        }
        return g;
    }
};
struct Cover {
    // At a free vertex v at most one edge on either side can be left
    // for the special vertices. Thus choose disjoint interior triangles
    // covering at least deg_G(v)-1 incidences at v. There may be 0 or 1
    // surplus vertices per part. Either case forces all the exterior triples.
    Graph g;
    U inc[24],adj[3][64],live;
    Triple tr[64]; W vertices[64];
    int nt,base;
    W lo,hi,top; // bit slices of unmet lower bounds
    bool normal;
    bool centre_clue=false;
    U sol;
    int count;
    unsigned long long probes=0,steps=0;
    void append(Triple a){
        if(nt==64)throw overflow_error("core has too many triangles");
        tr[nt]=a;vertices[nt]=a.v();
        U b=bit(nt++);
        for(int p=0;p<3;p++){inc[8*p+a[p]]|=b;adj[p][a.e(p)]|=b;}
    }
    void truncate(){
        while(nt>base){
            Triple a=tr[--nt];U b=bit(nt);
            for(int p=0;p<3;p++){inc[8*p+a[p]]^=b;adj[p][a.e(p)]^=b;}
        }
    }
    void init(Graph h){
        g=h;nt=0;
        fill(inc,inc+24,0);
        for(auto& row:adj)fill(row,row+64,0);
        lo=hi=top=0;normal=true;
        for(int p=0;p<3;p++)for(int i=0;i<8;i++){
            int d=pc(g.row(p,i))-1;
            if(d<0){normal=false;d=0;}
            W b=1u<<(8*p+i);
            if(d&1)lo|=b;
            if(d&2)hi|=b;
            if(d&4)top|=b;
        }
        for(U e=g.m[0];e;){
            int ij=pop(e);
            for(U w=g.common(0,ij);w;)append(Triple::from(0,ij,pop(w)));
        }
        base=nt;
        live=nt==64?~U(0):bit(nt)-1;
    }
    // 'spare' is a mask of parts (in bytes) still allowed one surplus.
    // Branches are disjoint by excluding already tried options at this vertex.
    template<bool ALL>
    bool visit(W l,W h,W t,W spare,U can,U chosen){
        ++steps;
        W need=l|h|t;
        if(!need){
            if constexpr(ALL){
                if(count++==0)sol=chosen;
                if(spare==0xffffff && can)count=2;
                return count>=2;
            }else return true;
        }
        U opts=0;
        int best=100;
        W q=need;
        do {
            int v=countr_zero(q);
            U z=inc[v]&can;
            int k=int(popcount(z))-int(((l>>v)&1)+2*((h>>v)&1)+4*((t>>v)&1));
            if(k<0)return false;
            if(k<best){best=k;opts=z;if(!k)break;}
            q&=q-1;
        }while(q);
        while(opts){
            int a=pop(opts);
            W xyz=vertices[a],over=xyz&~need;
            can&=~bit(a);
            if(over&~spare)continue;
            W sub=xyz&need,borrow=sub&~l;
            W nl=l^sub,nh=h^borrow,ntop=t^(borrow&~h);
            auto u=tr[a];
            U avail=can&~(adj[0][u.e(0)]|adj[1][u.e(1)]|adj[2][u.e(2)]);
            W ns=spare;
            // Each part loses its allowance when the first surplus is used.
            W newzeros=sub&l&~(h|t);
            W dead=newzeros&~spare;
            while(over){
                unsigned b=countr_zero(over)&~7u;
                W stripe=255u<<b;
                ns&=~stripe;dead|=stripe&~need;
                over&=over-1;
            }
            while(dead){
                int v=countr_zero(dead);dead&=dead-1;
                avail&=~inc[v];
            }
            if(visit<ALL>(nl,nh,ntop,ns,avail,chosen|bit(a)))return true;
            if(best==0)break;
        }
        return false;
    }
    // Zero interior degree is an already spent surplus at the outset.
    W allowance(Triple* extra=nullptr)const{
        if(normal)return centre_clue?0u:0xffffffu;
        W spare=0xffffffu;
        for(int p=0;p<3;p++){
            int zero=0;
            for(int i=0;i<8;i++)if(!g.row(p,i)&&(!extra||(*extra)[p]!=i))zero++;
            if(zero>1||(centre_clue&&zero))return 0x1000000u;
            if(zero==1)spare&=~(255u<<(8*p));
        }
        return centre_clue?0u:spare;
    }
    int solve(){
        count=0;sol=0;
        W s=allowance();
        if(s<=0xffffff)visit<true>(lo,hi,top,s,live,0);
        return min(count,2);
    }
    bool alternate(Triple a){
        // a is a candidate clue. Completely omit a itself, since a
        // completion agreeing with it would merely reproduce the unique one.
        ++probes;
        W s=allowance(&a);if(s>0xffffff)return false;
        W v=a.v();
        if(!normal)for(int p=0;p<3;p++)if(!g.row(p,a[p]))v&=~(1u<<(8*p+a[p]));
        W l=lo^v,h=hi^(lo&v),t=top^(lo&hi&v);
        for(int p=0;p<3;p++){
            int ij=a.e(p);
            for(U w=g.common(p,ij);w;)append(Triple::from(p,ij,pop(w)));
        }
        bool ok=visit<false>(l,h,t,s,nt==64?~U(0):bit(nt)-1,0);
        truncate();
        return ok;
    }
    string holes()const{
        if(count!=1)throw runtime_error("not unique");
        string L(81,'.');
        auto place=[&](Triple a){
            int i=9*a[0]+a[1];
            if(L[i]!='.')throw runtime_error("repeat");
            L[i]='0'+a[2];
        };
        Graph rest=g;
        for(U v=sol;v;){int i=pop(v);place(tr[i]);rest.flip(tr[i]);}
        for(int p=0;p<3;p++)for(U e=rest.m[p];e;)place(Triple::from(p,pop(e),8));
        if(rest.size()==8){if(!centre_clue)place({8,8,8});}
        else{
            if(rest.size()!=7)throw runtime_error("bad matching size");
            for(int p=0;p<3;p++)for(int i=0;i<8;i++)if(!rest.row(p,i)){
                Triple a(8,8,8);a.t[p]=i;place(a);
            }
        }
        return L;
    }
};
struct Answer {
    int unique=0,miss=144,singles=0,valid=0,possible=0;
    long long nodes=0;
    bool complete=false,cut=false;
    string clues;
};
struct Search {
    Cover c;
    u8 opts[3][64];
    Answer a;
    int maxnodes=0;
    bool exact(U x,U y,U z,int n){
        if(!n)return true;
        if(++a.nodes>maxnodes && maxnodes){a.cut=true;return false;}
        U rem[3]={x,y,z};
        int bp=0,be=0,mn=9;U choices=0;
        for(int p=0;p<3;p++){
            Graph h{{rem[0],rem[1],rem[2]}};
            for(U q=rem[p];q;){
                int e=pop(q);
                U w=opts[p][e]&h.common(p,e);
                int k=pc(w);
                if(k<mn){
                    mn=k;bp=p;be=e;choices=w;
                    if(!k)return false;
                    if(k==1)goto branch;
                }
            }
        }
        branch:
        while(choices){
            auto u=Triple::from(bp,be,pop(choices));
            if(exact(x^bit(u.e(0)),y^bit(u.e(1)),z^bit(u.e(2)),n-1)){
                a.clues[9*u[0]+u[1]]='0'+u[2];return true;
            }
            if(a.cut)return false;
        }
        return false;
    }
    // Full evaluation records the number of uncovered complement pairs.
    // For decision only, stop as soon as one pair has no private trade.
    Answer eval(Graph g,bool full=true,int budget=0){
        a=Answer{};maxnodes=budget;
        c.init(g);a.unique=c.solve();
        if(a.unique!=1)return a;
        Graph h{{~g.m[0],~g.m[1],~g.m[2]}};
        for(auto &row:opts)fill(row,row+64,0);
        a.miss=0;
        for(U v=h.m[0];v;){
            int ij=pop(v);U w=h.common(0,ij);
            a.possible+=pc(w);
            while(w){
                Triple u=Triple::from(0,ij,pop(w));
                if(c.alternate(u)){
                    ++a.valid;
                    for(int p=0;p<3;p++)opts[p][u.e(p)]|=1u<<u[prevpart(p)];
                }
            }
            if(!full&&!opts[0][ij]){a.miss=1;return a;}
        }
        for(int p=0;p<3;p++)for(U v=h.m[p];v;){
            int q=pc(opts[p][pop(v)]);
            if(!q)a.miss++;
            if(q==1)a.singles++;
        }
        if(!a.miss){
            a.clues=string(81,'.');
            a.complete=exact(h.m[0],h.m[1],h.m[2],g.clues());
            if(c.centre_clue) a.clues[80]='8';
        }
        return a;
    }
};
}
