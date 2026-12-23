#ifdef NDEBUG
#error Assertions required
#endif
#include <cstdio>
#include <cassert>
#include <array>
#include <algorithm>
#include <set>
#include <map>
#include <vector>
#include <cstdlib>
#include <chrono>
#include <numeric>
using namespace std;
using Line=array<int,12>;
using Matrix=array<Line,12>;
using Trip=array<int,3>;
using Mask=__uint128_t;
using U=unsigned long long;
double elapsedSec(){static auto s=chrono::steady_clock::now(); return chrono::duration<double>(chrono::steady_clock::now()-s).count();}
Line unit(){Line x{};iota(x.begin(),x.end(),0);return x;}
Line compose(Line a,Line b){for(int i=0;i<12;i++)b[i]=a[b[i]]; return b;}
Line cycle(initializer_list<int> l){auto p=unit();auto i=l.begin(); do{int x=*i++;p[x]=i==l.end()?*l.begin():*i;}while(i!=l.end()); return p;}
Line power(Line a,int n){Line x=unit();while(n--)x=compose(x,a);return x;}
Matrix M;
void mk(int g){
 vector<Line> v;
 auto r=cycle({0,1,2,3,4,5}),s=compose(cycle({1,5}),cycle({2,4}));
 auto x=compose(cycle({0,1}),cycle({2,3})),y=compose(cycle({0,2}),cycle({1,3}));
 auto z=g==0?cycle({1,2,3}):cycle({4,5,6});
 for(int j=0;j<12;j++)v.push_back(g==1?compose(power(r,j%6),power(s,j/6)):compose(compose(power(x,j%2),power(y,j/2%2)),power(z,j/4)));
 for(int i=0;i<12;i++)for(int j=0;j<12;j++){int k=find(v.begin(),v.end(),compose(v[i],v[j]))-v.begin();assert(k<12);M[i][j]=k;}
}
vector<Line> trans(int start){
 vector<Line> res;Line t=unit();swap(t[0],t[start]);sort(t.begin()+1,t.end()); do{int m=0;for(int i=0;i<12;i++){int b=1<<M[i][t[i]];if(m&b)break;m|=b;} if(m==4095)res.push_back(t);}while(next_permutation(t.begin()+1,t.end()));return res;
}
void iso(const Matrix& N,Line h,vector<Line>& list){
 int changed;
 do{
   changed=0;
   for(int a=0;a<12;a++)if(h[a]>=0)for(int b=0;b<12;b++)if(h[b]>=0){
     int c=N[a][b],d=M[h[a]][h[b]];
     if(h[c]>=0){if(h[c]!=d)return;continue;}
     if(find(h.begin(),h.end(),d)!=h.end())return;
     h[c]=d;changed=1;
   }
 }while(changed);
 auto i=find(h.begin(),h.end(),-1);
 if(i==h.end()){list.push_back(h);return;}
 for(int j=1;j<12;j++)if(find(h.begin(),h.end(),j)==h.end()){*i=j;iso(N,h,list);}
}
using Block=set<Line>;
Block group(const Line& T){
 Block res;
 Trip p{0,1,2};
 do{
   Matrix P{};Line t{};
   for(int a=0;a<12;a++)for(int b=0;b<12;b++){Trip x{a,b,M[a][b]};P[x[p[0]]][x[p[1]]]=x[p[2]];if(T[a]==b)t[x[p[0]]]=x[p[1]];}
   for(int u=0;u<12;u++){int v=t[u];
     Matrix N{};for(int a=0;a<12;a++)for(int b=0;b<12;b++)N[P[a][v]][P[u][b]]=P[a][b];
     Line h{};h.fill(-1);h[P[u][v]]=0;vector<Line> isos;iso(N,h,isos);
     for(const Line& f:isos){Line aa{};for(int a=0;a<12;a++)aa[f[P[a][v]]]=f[P[u][t[a]]];assert(aa[0]==0);res.insert(aa);}
   }
 }while(next_permutation(p.begin(),p.end()));
 return res;
}
struct L{Mask B;int id;};
const int maxn=16512;
const int W=maxn/64;
U yes[maxn][W];
L cand[11][maxn];
Mask sec[maxn],secAll;
long long visits,nfirst,full,hits;
int pick[10],nlines;
bool second(const vector<Mask>& a,Mask rem){
 if(!rem)return true;
 Mask s=rem&-rem;
 for(Mask t:a)if((t&s)&&(t&rem)==t&&second(a,rem^t))return true;
 return false;
}
void check(){
 ++nfirst;Mask rem=secAll;
 vector<Mask> a;
 for(int k=0;k<nlines/64;k++){
  U b=~0ULL;for(int i=0;i<10;i++)b&=yes[pick[i]][k];
  for(;b;b&=b-1){Mask v=sec[k*64+__builtin_ctzll(b)];a.push_back(v);rem&=~v;}
 }
 if(!rem){full++; if(second(a,secAll))hits++;}
}
inline int low(Mask x){return (U)x?__builtin_ctzll((U)x):64+__builtin_ctzll((U)(x>>64));}
void rec(int d,int n,Mask rest){
 visits++;
 if(d==10){assert(!rest);check();return;}
 L *a=cand[d], *z=cand[d+1];
 Mask used=0,twice=0;
 for(int i=0;i<n;++i){Mask m=a[i].B;twice|=used&m;used|=m;}
 if(used!=rest)return;
 Mask pivot=0;
 if(twice!=used){pivot=used^twice;pivot=pivot&-pivot;}
 else{
  unsigned short cnt[121]={};
  for(int j=0;j<n;j++)for(Mask m=a[j].B;m;m&=m-1)cnt[low(m)]++;
  int best=65536;
  for(Mask m=rest;m;m&=m-1)if(int c=cnt[low(m)];c<best){best=c;pivot=m&-m;if(c==2)break;}
 }
 for(int i=n-1;i>=0;i--)if(a[i].B&pivot){pick[d]=a[i].id;int m=0;
   for(int j=0;j<n;++j){z[m]=a[j];m+=!(a[j].B&a[i].B);}
   rec(d+1,m,rest&~a[i].B);
 }
}
Mask cells(const Line& t){Mask m=0;for(int i=1;i<12;i++){int j=t[i];if(j==0)j=1; m|=Mask(1)<<(11*(i-1)+j-1);}return m;}
int main(int argc,char **argv){
 assert(argc==2 || argc==3);
 int g=atoi(argv[1]);assert(g>=0 && g<=2);mk(g);
 auto a=trans(0);auto b=trans(1);assert(a.size()==b.size());nlines=a.size();assert(!(nlines%64));assert(nlines<=maxn);
 Block todo(a.begin(),a.end());vector<Block> blocks;
 while(!todo.empty()){Block s=group(*todo.begin());assert(!s.empty());for(auto& t:s)assert(todo.erase(t));blocks.push_back(std::move(s));}
 sort(blocks.begin(),blocks.end(),[](auto& a,auto& b){return a.size()==b.size()?*a.begin()<*b.begin():a.size()>b.size();});
 printf("%.2f s group %d, trans %d, blocks %zu\n",elapsedSec(),g,nlines,blocks.size());
 vector<int> reps;
 a.clear();
 for(auto& B:blocks){reps.push_back(a.size());for(auto& t:B)a.push_back(t);}
 for(int i=0;i<nlines;i++){
  sec[i]=cells(b[i]);secAll|=sec[i];
  for(int j=0;j<nlines;j++){
   int c=0;
   for(int k=0;k<12;k++)c+=a[i][k]==b[j][k];
   if(c<=1)yes[i][j>>6]|=1ULL<<(j&63);
  }
 }
 vector<Mask> v;Mask all=0;
 for(auto& t:a){v.push_back(cells(t));all|=v.back();}
 auto pop=[](Mask b){return __builtin_popcountll(U(b))+__builtin_popcountll(U(b>>64));};
 assert(pop(all)==110&&pop(secAll)==110);
 printf("%.2f s prepared\n",elapsedSec());fflush(stdout);
 int start=argc>2?atoi(argv[2]):0;
 assert(start>=0 && start<(int)reps.size());
 for(int k=start;k<(int)reps.size();k++){
  long long init=nfirst;int r=reps[k];pick[0]=r;
  int n=0;for(int i=r+1;i<nlines;i++)if(!(v[i]&v[r]))cand[1][n++]={v[i],i};
  rec(1,n,all&~v[r]);
  printf("%.2f s block %d (%zu): %lld; total %lld, full %lld, hits %lld, visits %lld\n",elapsedSec(),k+1,blocks[k].size(),nfirst-init,nfirst,full,hits,visits);fflush(stdout);
 }
}
