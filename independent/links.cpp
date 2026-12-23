#include <cstdio>
#include <map>
#include <vector>
#include <algorithm>
#include <array>
#include <set>
#include <cassert>
#include <numeric>
using namespace std;
using P = array<int,12>;
using A = array<int,8>;
int degree(int set){return __builtin_popcount(set);}
bool withoutPath(A const &g,int x,int used,int len,int forbidden,int another){
 if(len<=1){
  if(!another)return false;
  for(int z=0;z<8;++z)if(!(used>>z &1))if(!withoutPath(g,z,1<<z,another,used,0))return false;
 }
 else if(degree(used|forbidden)+len<=9){
  for(int j=0;j<8;++j) if( (g[x]>>j&1) && !((used|forbidden)>>j &1) )
   if(!withoutPath(g,j,used|(1<<j),len-1,forbidden,another))return false;
 }
 return true;
}
bool pass(A const &g){
 for(int i=0;i<8;i++) {
   if(!withoutPath(g,i,1<<i,7,0,0))return false;
   if(!withoutPath(g,i,1<<i,4,0,4))return false;
 }
 return true;
}
map<int,set<A>> tables;
void tabulate(){
 vector<A> prev(1);
 for(int k=1;k<=8;++k){
  vector<A> now;
  set<int> seen;
  for(A g0:prev)for(int mask=0;mask<(1<<(k-1));++mask){
   A g=g0;
   g[k-1]=mask;
   for(int j=0;j<k-1;++j)if(mask>>j &1)g[j]|=1<<(k-1);
   A d;
   for(int j=0;j<8;++j)d[j]=degree(g[j]);
   if(k==8){
    sort(d.begin(),d.end()); int e=accumulate(d.begin(),d.end(),0)/2;
    if(!tables[e].count(d)&&pass(g))tables[e].insert(d);
   } else {
    A a{}; iota(a.begin(),a.end(),0);
    int canonical=1<<29;
    do{
     bool good=true;
     for(int j=1;j<k;++j)if(d[a[j]]<d[a[j-1]]){good=false;break;}
     if(!good)continue;
     int code=0;
     for(int j=0;j<k;++j)for(int i=0;i<j;++i)code=2*code+(g[a[i]]>>a[j]&1);
     canonical=min(canonical,code);
    }while(next_permutation(a.begin(),a.begin()+k));
    if(seen.insert(canonical).second)now.push_back(g);
   }
  }
  if(k<8)printf("Unlabeled graphs n=%d count=%zu\n",k,now.size());
  prev.swap(now);
 }
 int n=0;
 for(auto& row:tables)if(!row.second.empty()){n+=row.second.size();assert(row.first<=16);}
 printf("Degree sequences of allowed graphs n=8: %d\n",n);
}
bool graphical(P p){
 for(int stop=10;stop>=0;--stop){
  sort(p.begin(),p.begin()+stop+1);
  if(p[0]<0||p[stop]>stop)return false;
  for(int j=1;j<=p[stop];++j)--p[stop-j];
 }
 return true;
}
int c2(int i){return i*(i-1)/2;}
int c3(int i){return (i-2)*c2(i)/3;}
int cost(P const &h, int a,int b,int c, int e){
 A other{};int j=0;
 for(int i=0;i<11;++i)if(i!=a&&i!=b&&i!=c)other[j++]=h[i];
 int best=4;
 for(int m=0;m<8;++m){ // missing inner edges opposite a,b,c respectively
  int w=degree(m);
  if(w>=best)continue;
  int degs[3]={h[a],h[b],h[c]};
  int ext[3]={};
  bool feasible=true;
  for(int i=0;i<3;++i){
   ext[i]=degs[i]-(2-w+(m>>i&1));
   if(ext[i]<0||ext[i]>8)feasible=false;
  }
  if(!feasible)continue;
  for(int part:{3,5,6,7}){
   bool isolated=true;
   for(int i=0;i<3;++i)if(part>>i&1){
    if(ext[i]!=0)isolated=false;
    for(int j=0;j<3;++j)if(!(part>>j&1)&&!(m>>(3-j-i)&1))isolated=false;
   }
   if(isolated)best=w;
  }
  if(best<=w)continue;
  int rest=e-(3-w)-ext[0]-ext[1]-ext[2];
  if(rest<0||rest>16)continue;
  for(auto &y:tables[rest]){
   bool ok=true;
   for(int j=0;j<8;++j)if(y[j]>other[j]||y[j]+3<other[j])ok=false;
   if(ok){best=w;break;}
  }
 }
 return best;
}
struct Record {
 P count{}, banned{};
 int m=0;
};
map<P,Record> profiles;
void build(P const &h){
 int sum=accumulate(h.begin(),h.end(),0);
 if(sum%2||!graphical(h))return;
 int equal=0;
 for(int j=1;j<11;++j)if(h[j]==h[j-1])equal|=1<<j;
 int pp[11][11][11];
 for(int a=0;a<11;++a)for(int b=a+1;b<11;++b)for(int c=b+1;c<11;++c)pp[a][b][c]=cost(h,a,b,c,sum/2);
 for(int n=7;n<2048;++n){
  if((n&~(n<<1)&equal)||degree(n)<3)continue;
  int r=degree(n); int D=0;
  int vals[11],v=0; P x=h;
  for(int j=0;j<11;j++)if(n>>j&1){vals[v++]=j;++x[j];}else D+=10-h[j];
  x[11]=r;
  sort(x.begin(),x.end());
  int J=min(55-sum/2-(D+1)/2,55-sum/2-D+c2(11-r));
  assert(J>=0);
  int hist[5]={}, lo=0,q=0;
  for(int c=0;c<r;++c){
   for(int b=1;b<c;++b)for(int a=0;a<b;++a){
    int cost=pp[vals[a]][vals[b]][vals[c]];
    ++hist[cost];
    if(cost!=4&&cost<=J)lo=max(lo,a+1);
   }
   q=max(q,c-lo+1);
  }
  int Pmax=hist[0], rem=(r-2)*J;
  for(int c=1;c<=3;++c)for(int k=0;k<hist[c]&&rem>=c;++k){rem-=c;++Pmax;}
  if(Pmax<r-2){Pmax=0;q=r;}
  Record &rec=profiles[x];rec.m=66-accumulate(x.begin(),x.end(),0)/2;
  rec.count[r]=max(rec.count[r],Pmax);
  int nCom=max(1,q-5+(q<11));
  int lb=1+11-r+55-c2(12-nCom);
  if(!rec.banned[r]||lb<rec.banned[r])rec.banned[r]=lb;
  // 0 is a genuine bound when r=11, use a +1 offset to disambiguate below
 }
}
void lists(int k,P x){
 if(k==11){build(x);return;}
 for(int d=(k?x[k-1]:0);d<=10;++d){x[k]=d;lists(k+1,x);}
}
int main(){
 tabulate();
 lists(0,{});
 printf("%zu profiles\n",profiles.size());
 while(true){
  array<array<int,166>,12> low;
  for(auto& a:low)a.fill(1000);
  for(auto &line:profiles){
   for(int r:line.first)if(r>=3){
    auto &rec=line.second;
    for(int n=0;n<=rec.count[r];++n)low[r][n]=min(low[r][n],rec.m);
   }
  }
  vector<P> bad;
  int minscore=100000;
  for(auto &line:profiles){
   auto &rec=line.second;
   int forced=rec.m,score=rec.m;
   for(int r:line.first){
    int m=r<3?11-r:max(low[r][c3(r)-rec.count[r]],rec.banned[r]-1);
    forced+=m;
    score+=max(rec.m,m);
   }
   minscore=min(minscore,score);
   if(forced>252)bad.push_back(line.first);
  }
  for(auto &x:bad)profiles.erase(x);
  printf("left %zu, min %d\n",profiles.size(),minscore);
  if(minscore>252||bad.empty())break;
 }
}
