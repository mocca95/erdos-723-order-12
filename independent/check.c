#ifdef NDEBUG
#error Assertions required
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
typedef uint64_t U;
#define F ((1ULL<<40)-1)
#define BIT(x) (1ULL<<(x))
#define EACH(k,M) for(U k=(M);k;k=k&(k-1))
#define HEAD(x) __builtin_ctzll(x)
int l[5000],r[5000],u[5000],d[5000],c[5000],num[790],id[5000];
U plane[6],block[600],line[40][40],inc[40][13];
int pt[600][4], sel[130], deg[40];
long long cases=0,pen=0,fail=0,visits=0,trials=0;
int closed(U S){
 EACH(a,S) EACH(b,a&(a-1)) if(line[HEAD(a)][HEAD(b)]&~S) return 0;
 return 1;
}
int pencil(void){
 for(int i=1;i<6;i++) for(int j=0;j<i;j++){
  U common=plane[i]&plane[j], outside=F^(plane[i]|plane[j]);
  int v=63-__builtin_clzll(outside);
  U origin=0;
  EACH(x,common) origin |= line[HEAD(x)][v];
  assert(__builtin_popcountll(origin)==13);
  if(closed(origin)) return 1;
 }
 return 0;
}
int spread(U used){
 if(used==F) return 1;
 int a=HEAD(F^used);
 for(int j=0;j<13;j++){
  U b=inc[a][j];
  if((b&used)==0 && spread(used|b))return 1;
 }
 return 0;
}
void finish(void){
 cases++;
 for(int i=0;i<130;i++){
  int row=sel[i];
  for(int j=0;j<4;j++)for(int k=0;k<j;k++){
   int a=pt[row][j],b=pt[row][k];
   line[a][b]=line[b][a]=block[row];
  }
 }
 if(pencil()){pen++;return;}
 for(int j=0;j<40;j++) deg[j]=0;
 for(int i=0;i<130;i++)for(int j=0;j<4;j++){
  int a=pt[sel[i]][j];
  inc[a][deg[a]++]=block[sel[i]];
 }
 for(int j=0;j<40;j++)assert(deg[j]==13);
 for(int i=0;i<130;i++)for(int j=0;j<i;j++) {
  U b=block[sel[i]],e=block[sel[j]];
  if(b&e) continue;
  trials++;
  if(!spread(b|e)){fail++;return;}
 }
 fprintf(stderr,"survivor!\n"); exit(2);
}
void hide(int h) {
 l[r[h]]=l[h]; r[l[h]]=r[h];
 for(int x=d[h];x!=h;x=d[x])for(int j=r[x];j!=x;j=r[j]){
  d[u[j]]=d[j];u[d[j]]=u[j];num[c[j]]--;
 }
}
void back(int h) {
 for(int x=u[h];x!=h;x=u[x])for(int j=l[x];j!=x;j=l[j]){
  d[u[j]]=u[d[j]]=j;num[c[j]]++;
 }
 l[r[h]]=r[l[h]]=h;
}
void run(int level){
 visits++;
 if(!r[0]){assert(level==130); finish();return;}
 int h=0;
 for(int x=r[0];x;x=r[x])if(num[x]<num[h]){
  h=x;
  if(num[h]==0)return;
  if(num[h]==1)break;
 }
 hide(h);
 for(int i=d[h];i!=h;i=d[i]){
  sel[level]=id[i];
  for(int j=r[i];j!=i;j=r[j])hide(c[j]);
  run(level+1);
  for(int j=l[i];j!=i;j=l[j])back(c[j]);
 }
 back(h);
}
int main(void){
 int n=0;
 for(int i=0;i<40;i++){
  int x;assert(scanf("%d",&x)==1);
  for(int j=0;j<6;j++)if(x&(1<<j))plane[j]|=BIT(i);
 }
 assert(scanf("%d",&n)==1);
 for(int h=0;h<=780;h++){l[h]=(h+780)%781;r[h]=(h+1)%781;d[h]=u[h]=h;}
 num[0]=10000;int pos=781;
 for(int i=0;i<n;i++){
  int base=pos;
  for(int j=0;j<4;j++){
   int a;assert(scanf("%d",&a)==1);
   pt[i][j]=a;block[i]|=BIT(a);
   for(int k=0;k<j;k++){
    int b=pt[i][k];
    assert(b<a);int h=1+a*(a-1)/2+b;
    c[pos]=h;id[pos]=i;num[h]++;
    d[pos]=h;u[pos]=u[h];d[u[h]]=pos;u[h]=pos;
    l[pos]=base+(pos-base+5)%6;r[pos]=base+(pos-base+1)%6;pos++;
   }
  }
 }
 run(0);
 printf("canonical %lld closed %lld fail %lld trials %lld nodes %lld\n",cases,pen,fail,trials,visits);
}
