// Build with GCC or Clang using -std=c++17 -O3. No input required.
#ifdef NDEBUG
#error Enable assertions
#endif
#include <algorithm>
#include <array>
#include <iostream>
#include <cassert>
#include <set>
#include <vector>
#include <map>
#include <functional>
using namespace std;
using List=array<int,12>;

struct Data { List count{}, extra{}; };
map<List,Data> stats;
List d{};

using Short=array<int,8>;
set<Short> tables[17];
int adj[8]={};
int tested=0;
// Enumerate rows, choosing neighbours first within each unresolved block.
void residual(int v){
 if(v==8){
  tested++;
  int ends[256]={};
  for(int z=0;z<8;z++)ends[1<<z]=1<<z;
  for(int m=1;m<256;m++){
   if(!ends[m])continue;
   int size=__builtin_popcount(m);
   if(size==7||(size==4&&ends[255^m]))return;
   for(int a=ends[m];a;a&=a-1){
    for(int b=adj[__builtin_ctz(a)]&~m;b;b&=b-1){
     int u=b&-b;
     ends[m|u]|=u;
    }
   }
  }
  Short y;
  int deg=0;
  for(int i=0;i<8;i++){y[i]=__builtin_popcount(adj[i]);deg+=y[i];}
  sort(y.begin(),y.end(),greater<int>());
  assert(deg<=32);
  tables[deg/2].insert(y);
  return;
 }
 for(int z=0;z<(1<<(7-v));z++){
  int mask=z<<(v+1);
  bool ok=true;
  for(int j=v+1;j<7;j++)if(adj[j]==adj[j+1]&&((mask>>j)&3)==2)ok=false;
  if(!ok)continue;
  for(int u=v+1;u<8;u++)if(mask&(1<<u))adj[u]^=1<<v;
  adj[v]^=mask;
  residual(v+1);
  adj[v]^=mask;
  for(int u=v+1;u<8;u++)if(mask&(1<<u))adj[u]^=1<<v;
 }
}
int C3(int r){return r*(r-1)*(r-2)/6;}

int halfEdges;
// Missing pairs required inside a positive triple. 4 means impossible.
int cost(int i,int j,int k){
 int A[8],size=0;
 for(int u=0;u<11;u++)if(u!=i&&u!=j&&u!=k) A[size++]=d[u];
 int best=4;
 for(int m=7;m>=0;m--){
  int a=m%2,b=(m/2)%2,c=m/4;
  int non=3-a-b-c;
  if(non>=best)continue;
  int s=d[i]-a-b, t=d[j]-a-c, u=d[k]-b-c;
  if(min({s,t,u})<0||max({s,t,u})>8)continue;
  if( (s==0&&t==0&&b==0&&c==0) ||(s==0&&u==0&&a==0&&c==0)||(t==0&&u==0&&a==0&&b==0)||s+t+u==0){best=non;continue;}
  int e=halfEdges-d[i]-d[j]-d[k]+a+b+c;
  if(e<0||e>16)continue;

  for(auto& y:tables[e]){

   bool fail=false;
   for(int z=0;z<8;z++){
    int q=A[z]-y[z];
    if(q>3||q<0){fail=true;break;}

   }
   if(fail)continue;
   best=non;break;
  }
 }
 return best;
}
int p[11][11][11],sel[11],cnt[5]={};
// sel lists the neighbours of the deleted centre in decreasing residual degree.
void process(int size,int start,int D){
 if(size>=3){
  List q=d;
  for(int j=0;j<size;j++)q[sel[j]]++;
  q[11]=size;
  sort(q.begin(),q.end(),greater<int>());
  auto& z=stats[q];
  int missing=55-halfEdges;
  int outside=2*missing-D;
  int total=missing-max((outside+1)/2,outside-(11-size)*(10-size)/2);
  assert(total>=0);
  int budget=total*(size-2), num=cnt[0];
  for(int t=1;t<=3;t++){int add=min(cnt[t],budget/t);num+=add;budget-=t*add;}
  int alpha=0;
  for(int t=0;t<=size-6;t++){
   for(int j=t;j<size;j++){
    bool ok=true;
    for(int a=t;a<j;a++)for(int b=a+1;b<j;b++)if(p[sel[a]][sel[b]][sel[j]]<=min(3,total))ok=false;
    if(!ok)break;
    alpha=max(alpha,j-t+1);
   }
  }
  if(num<size-2)num=0;
  if(alpha<6)alpha=0;
  if(num==0)alpha=size;
  z.count[size]=max(z.count[size],num);
  z.extra[size]=max(z.extra[size],12-alpha);
 }
 for(int i=start;i<11;i++){
  if(start<i&&d[i]==d[i-1])continue;
  for(int a=0;a<size;a++)for(int b=a+1;b<size;b++)cnt[p[sel[a]][sel[b]][i]]++;
  sel[size]=i;
  process(size+1,i+1,D+10-d[i]);
  for(int a=0;a<size;a++)for(int b=a+1;b<size;b++)cnt[p[sel[a]][sel[b]][i]]--;
 }
}
// Generate degree lists for the graph on 11 vertices without the centre.
void gen(int i,int a,int s){
 if(i<11){
  for(int x=a;x>=0;x--){d[i]=x;gen(i+1,x,s+x);}
  return;
 }
 if(s%2)return;
 for(int k=1;k<=11;k++){
  int z=k*(k-1);
  for(int i=0;i<k;i++)z-=d[i];
  for(int i=k;i<11;i++)z+=min(k,d[i]);
  if(z<0)return;
 }
 halfEdges=s/2;
 for(int i=0;i<11;i++)for(int j=i+1;j<11;j++)for(int k=j+1;k<11;k++)p[i][j][k]=cost(i,j,k);
 process(0,0,0);
}


int misses(const List &x){int e=0;for(int u:x)e+=u;return 66-e/2;}
// Lower bound for missing edges in the opposite link.
int lower(const Data& b,int i){
 int l=i<3?0:12-b.extra[i];
 int c=max(0,l-5-(l==11));
 return 11-i+55-(11-c)*(10-c)/2;
}
int main(){
 residual(0);int num=0;for(auto& row:tables)num+=row.size();cerr<<tested<<" graphs, "<<num<<" degree sequences"<<endl;
 gen(0,10,0);
 cerr<<stats.size()<<" profiles"<<endl;
 constexpr int upper=252; {
  using It=map<List,Data>::iterator;
  vector<It> active;
  for(auto it=stats.begin();it!=stats.end();it++)active.push_back(it);
  int rounds=0;
  while(true){
   int best[12][166];
   for(auto& row:best)fill(row,row+166,1000);
   for(auto it:active){
    auto& [x,b]=*it;
    int m=misses(x);
    for(int i:x)best[i][b.count[i]]=min(best[i][b.count[i]],m);
   }
   for(int i=0;i<12;i++)for(int j=164;j>=0;j--)best[i][j]=min(best[i][j],best[i][j+1]);
   for(int i=0;i<3;i++)best[i][0]=11-i; // allow even unlisted low-degree profiles
   vector<It> next;
   int minSum=100000;
   for(auto it:active){
    auto& [x,b]=*it;
    int m=misses(x),w=m,wmin=m;
    for(int i:x){
     int z=max(lower(b,i),best[i][C3(i)-b.count[i]]);
     w+=z;wmin+=max(m,z);
    }
    if(w<=upper)next.push_back(it);
    minSum=min(minSum,wmin);
   }
   cout<<"pass "<<rounds+1<<", survivors "<<next.size()<<", minimum sum "<<minSum<<endl;
   if(minSum>upper){cout<<"At least 85 blue triples."<<endl;return 0;}
   if(active.size()==next.size())return 1;
   active.swap(next);
   rounds++;
  }
 }
}
