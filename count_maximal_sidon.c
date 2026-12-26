#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static int N; static long long cnt=0,nodes=0; static int A[128],inA[128];
// diff mask two words: bit d in lo if d<64 else hi bit d-64
int addable(int y,int sz,uint64_t Dlo,uint64_t Dhi){
 uint64_t nlo=0,nhi=0;
 for(int i=0;i<sz;i++){int d=abs(y-A[i]); if(!d) return 0;
  if(d<64){uint64_t b=1ULL<<d; if(nlo&b)return 0; nlo|=b;} else {uint64_t b=1ULL<<(d-64); if(nhi&b)return 0; nhi|=b;}}
 return !(nlo&Dlo) && !(nhi&Dhi);
}
void rec(int k,int sz,uint64_t Dlo,uint64_t Dhi){
 nodes++;
 if(k>N){
   for(int y=1;y<=N;y++) if(!inA[y]) if(addable(y,sz,Dlo,Dhi)) return;
   cnt++; return;
 }
 rec(k+1,sz,Dlo,Dhi);
 uint64_t nlo=0,nhi=0; int ok=1;
 for(int i=0;i<sz;i++){int d=k-A[i];
  if(d<64){uint64_t b=1ULL<<d; if(nlo&b){ok=0;break;} nlo|=b;} else {uint64_t b=1ULL<<(d-64); if(nhi&b){ok=0;break;} nhi|=b;}}
 if(ok && !(nlo&Dlo) && !(nhi&Dhi)){A[sz]=k;inA[k]=1;rec(k+1,sz+1,Dlo|nlo,Dhi|nhi);inA[k]=0;}
}
int main(int argc,char**argv){N=atoi(argv[1]);rec(1,0,0,0);printf("N=%d maximal=%lld nodes=%lld\n",N,cnt,nodes);fflush(stdout);}
