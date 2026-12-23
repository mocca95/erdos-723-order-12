#include <bitset>
#include <array>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <cassert>
#include <numeric>
using namespace std;
using P = array<int,5>;
using S = bitset<121>;
int size(P a){return 5-count(a.begin(),a.end(),0);}
int main(){
 vector<P> p;
 for(int k=1;k<243;k++){
    P a={}; int t=k;
    for(int j=0;j<5;j++,t/=3) a[j]=(t+1)%3-1;
    if(*find_if(a.rbegin(),a.rend(),[](int j){return j!=0;})==1)p.push_back(a);
 }
 assert(p.size()==121);
 vector<S> rows;
 for(P f:p) {
    S b;
    for(int i=0;i<121;i++) if(inner_product(f.begin(),f.end(),p[i].begin(),0)%3) b.set(i);
    assert(b.count()==81); rows.push_back(b);
 }
 S axes; vector<S> stdform;
 for(int i=0;i<121;i++)if(size(p[i])==1) { axes ^= rows[i]; stdform.push_back(rows[i]); }
 assert(stdform.size()==5);
 for(int odd:{7,11}){
    long long n=0, len=0, axis=0, valid=0;
    for(int h=2;h<=5;h++){
        P f={};fill(f.begin(),f.begin()+h,1);
        S half=axes^rows[find(p.begin(),p.end(),f)-p.begin()];
        vector<S> avail; for(int i=0;i<121;i++) if(size(p[i])>=h&&p[i]!=f) avail.push_back(rows[i]);
        int k=odd-6, m=int(avail.size());
        vector<int> idx(k);iota(idx.begin(),idx.end(),0);
        while(true){
            S b=half;for(int i:idx)b^=avail[i];
            n++; if(b.count()==35){
               len++;
               if(all_of(stdform.begin(),stdform.end(),[&](S a){auto w=(b&a).count();return w==27||(w==33&&odd==7);})){
                   axis++;
                   int bad=0; for(auto a:rows) switch((a&b).count()){case 18:case 24:case 27:case 30:case 33:break;default:bad++;} if(!bad)valid++;
               }
            }
            int u=k-1;while(u>=0&&idx[u]==m-k+u)u--; if(u<0)break;
            idx[u]++;for(int i=u+1;i<k;i++)idx[i]=idx[i-1]+1;
        }
    }
    printf("odd %d total %lld length %lld axes %lld feasible %lld\n",odd,n,len,axis,valid);
 }
}
