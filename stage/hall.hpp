// At each vertex the usable triangles must induce a perfect matching
// between its two sets of incident complement edges.
int deficiency(Search &s,Graph g){
 int total=0;
 for(int p=0;p<3;p++)for(int i=0;i<M;i++){
 int left=LINE^g.row(p,i),seen=0;
 int owner[M];fill(owner,owner+M,-1);
 auto augment=[&](auto &self,int j)->bool{
 for(unsigned w=s.opts[p][edge(i,j)]&~seen;w;w&=w-1){
 int k=countr_zero(w);if(seen&(1<<k))continue;
 seen|=1<<k;
 if(owner[k]<0||self(self,owner[k])){owner[k]=j;return true;}
 }
 return false;
 };
 for(;left;left&=left-1){seen=0;if(!augment(augment,countr_zero(unsigned(left))))total++;}
 }
 return total;
}
