#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
int N,V; int verts[1000]; uint64_t adj[1000][16]; int best; long long bestcnt; long long nodes;
// count cliques of size == target (known max = even squarefree count), branch and bound with greedy coloring bound
int target;
void expand(int *cand,int m,int size){
 nodes++;
 if(size==target){bestcnt++;return;}
 if(m==0||size+m<target)return;
 // greedy coloring to get bounds
 int order[1000],color[1000];
 int oc=0;
 // simple: color classes
 int rest[1000]; memcpy(rest,cand,m*sizeof(int)); int rm=m; int c=0;
 while(rm>0){c++; int next[1000],nm=0;
   for(int i=0;i<rm;i++){int v=rest[i]; int ok=1;
     for(int j=0;j<oc;j++) if(color[j]==c && (adj[v][order[j]>>6]>>(order[j]&63)&1)){ok=0;break;}
     if(ok){order[oc]=v;color[oc]=c;oc++;} else next[nm++]=v;
   }
   memcpy(rest,next,nm*sizeof(int)); rm=nm;
 }
 for(int i=oc-1;i>=0;i--){
   if(size+color[i]<target)return;
   int v=order[i]; int ncand[1000],nm=0;
   for(int j=0;j<i;j++){int u=order[j]; if(adj[v][u>>6]>>(u&63)&1)ncand[nm++]=u;}
   expand(ncand,nm,size+1);
 }
}
int sqfree(int n){for(int i=2;i*i<=n;i++)if(n%(i*i)==0)return 0;return 1;}
int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(int argc,char**argv){
 int LIM=atoi(argv[1]); for(N=1;N<=LIM;N++){ if(N>LIM-2||N<=200||N==500||N==1000){} else continue;
  V=0; for(int n=2;n<=N;n++)if(sqfree(n))verts[V++]=n;
  memset(adj,0,sizeof(adj));
  for(int i=0;i<V;i++)for(int j=0;j<V;j++)if(i!=j&&gcd(verts[i],verts[j])>1)adj[i][j>>6]|=1ULL<<(j&63);
  target=0; for(int i=0;i<V;i++)if(verts[i]%2==0)target++;
  int cand[1000]; for(int i=0;i<V;i++)cand[i]=i;
  bestcnt=0;nodes=0;
  if(target==0)bestcnt=1; else expand(cand,V,0);
  long oddsf=0; for(int n=1;n<=N;n+=2)if(sqfree(n))oddsf++;
  printf("N=%d M=%ld maxclique=%d maximizers=%lld nodes=%lld\n",N,N-oddsf,target,bestcnt,nodes);fflush(stdout);
 }

 {int L=2000000; int *mu=malloc((L+1)*4); int *pr=malloc(L*4); char *comp=calloc(L+1,1); int np=0; mu[1]=1;
  for(int i=2;i<=L;i++){if(!comp[i]){pr[np++]=i;mu[i]=-1;} for(int j=0;j<np&&1L*i*pr[j]<=L;j++){comp[i*pr[j]]=1; if(i%pr[j]==0){mu[i*pr[j]]=0;break;} mu[i*pr[j]]=-mu[i];}}
  long long Xs[]={1000,10000,100000,1000000,10000000,100000000,1000000000LL,10000000000LL,100000000000LL,1000000000000LL};
  for(int t=0;t<10;t++){long long X=Xs[t]; long long q=0;
   for(long long k=1;k*k<=X;k+=2){ if(mu[k]) q+=mu[k]*((X/(k*k)+1)/2); }
   printf("M(%lld)=%lld Qodd=%lld\n",X,X-q,q);} }
 return 0;
}
