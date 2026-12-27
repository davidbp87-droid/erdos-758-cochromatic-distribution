/* Independent check for Erdos #758 (added 2026-12-27 after reviewer note):
   generate all unlabelled graphs on n<=8 vertices by adding one vertex in
   all ways and deduplicating by backtracking isomorphism tests against
   representatives (with edge/degree/triangle invariants as a prefilter),
   compute the exact cochromatic number of every 8-vertex type by
   set-partition DP over homogeneous (clique/independent) subsets, and
   weight by 8!/|Aut| to recover the labelled distribution. This removes
   any reliance on a literature bound z(8)<=3: it is checked directly for
   every isomorphism type. Controls: unlabelled counts
   1,2,4,11,34,156,1044,12346 and labelled total 2^28. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int iso_rec(const int *a,const int *b,int n,int idx,int *p,int used){
  if(idx==n)return 1;
  for(int w=0;w<n;w++){
    if(used>>w&1)continue;
    if(__builtin_popcount(a[idx])!=__builtin_popcount(b[w]))continue;
    int ok=1;
    for(int j=0;j<idx;j++)
      if(((a[idx]>>j)&1)!=((b[w]>>p[j])&1)){ok=0;break;}
    if(!ok)continue;
    p[idx]=w;
    if(iso_rec(a,b,n,idx+1,p,used|(1<<w)))return 1;
  }
  return 0;
}
static void invariant(const int *adj,int n,int *inv){
  int edges=0,tri=0,degs[8]={0};
  for(int i=0;i<n;i++){
    degs[i]=__builtin_popcount(adj[i]); edges+=degs[i];
    for(int j=i+1;j<n;j++)if(adj[i]>>j&1)
      tri+=__builtin_popcount(adj[i]&adj[j]);
  }
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)
    if(degs[j]<degs[i]){int t=degs[i];degs[i]=degs[j];degs[j]=t;}
  inv[0]=edges/2; inv[1]=tri/3;
  for(int i=0;i<8;i++)inv[2+i]=i<n?degs[i]:0;
}
static int cochromatic(const int *adj,int n){
  int N=1<<n; static unsigned char hom[256]; static signed char dp[256];
  for(int mask=0;mask<N;mask++){
    int clique=1,indep=1;
    for(int v=0;v<n;v++)if(mask>>v&1){
      if((adj[v]&mask)!=(mask^(1<<v)))clique=0;
      if(adj[v]&mask)indep=0;
    }
    hom[mask]=clique||indep;
  }
  dp[0]=0;
  for(int mask=1;mask<N;mask++){
    dp[mask]=99;
    for(int sub=mask;sub;sub=(sub-1)&mask)
      if(hom[sub]&&dp[mask^sub]+1<dp[mask])dp[mask]=dp[mask^sub]+1;
  }
  return dp[N-1];
}
static const int *aut_adj; static int aut_n; static long long aut_cnt;
static void aut_rec(int idx,int *p,int used){
  if(idx==aut_n){aut_cnt++;return;}
  for(int w=0;w<aut_n;w++){
    if(used>>w&1)continue;
    if(__builtin_popcount(aut_adj[w])!=__builtin_popcount(aut_adj[idx]))continue;
    int ok=1;
    for(int j=0;j<idx;j++)
      if(((aut_adj[idx]>>j)&1)!=((aut_adj[w]>>p[j])&1)){ok=0;break;}
    if(!ok)continue;
    p[idx]=w; aut_rec(idx+1,p,used|(1<<w));
  }
}
static long long automorphisms(const int *adj,int n){
  aut_adj=adj; aut_n=n; aut_cnt=0;
  int p[8]; aut_rec(0,p,0);
  return aut_cnt;
}
#define MAXREP 20000
static int reps[MAXREP][8]; static int repinv[MAXREP][10];
static int reps2[MAXREP][8]; static int repinv2[MAXREP][10];
int main(void){
  long long expected_types[9]={0,1,2,4,11,34,156,1044,12346};
  int nrep=1; memset(reps,0,sizeof(reps)); invariant(reps[0],1,repinv[0]);
  for(int n=1;n<=8;n++){
    printf("n=%d unlabelled types=%d expected=%lld\n",n,nrep,expected_types[n]);
    fflush(stdout);
    if(nrep!=expected_types[n]){printf("FAIL type count\n");return 1;}
    if(n==8)break;
    int nrep2=0;
    for(int i=0;i<nrep;i++){
      for(int mask=0;mask<(1<<n);mask++){
        int cand[8]={0}; memcpy(cand,reps[i],sizeof(cand));
        for(int v=0;v<n;v++)if(mask>>v&1){cand[v]|=1<<n;cand[n]|=1<<v;}
        int inv[10]; invariant(cand,n+1,inv);
        int dup=0;
        for(int r=0;r<nrep2;r++){
          if(memcmp(inv,repinv2[r],sizeof(inv)))continue;
          int p[8];
          if(iso_rec(cand,reps2[r],n+1,0,p,0)){dup=1;break;}
        }
        if(!dup){
          memcpy(reps2[nrep2],cand,sizeof(cand));
          memcpy(repinv2[nrep2],inv,sizeof(inv));
          nrep2++;
        }
      }
    }
    memcpy(reps,reps2,sizeof(reps)); memcpy(repinv,repinv2,sizeof(repinv));
    nrep=nrep2;
  }
  long long labelled[5]={0,0,0,0,0};
  int maxz=0;
  for(int i=0;i<nrep;i++){
    int z=cochromatic(reps[i],8);
    if(z>maxz)maxz=z;
    long long aut=automorphisms(reps[i],8);
    if(40320%aut){printf("FAIL aut does not divide 8!\n");return 1;}
    labelled[z]+=40320/aut;
  }
  printf("max cochromatic number over all 8-vertex graphs: %d\n",maxz);
  printf("labelled distribution z=1:%lld z=2:%lld z=3:%lld z=4:%lld total:%lld\n",
         labelled[1],labelled[2],labelled[3],labelled[4],
         labelled[1]+labelled[2]+labelled[3]+labelled[4]);
  if(maxz!=3||labelled[1]!=2||labelled[2]!=11653154LL||
     labelled[3]!=256782300LL||labelled[4]!=0){
    printf("FAIL distribution mismatch\n");return 1;
  }
  printf("PASS no 8-vertex graph needs cochromatic number 4; labelled n=8 row reproduced\n");
  return 0;
}
