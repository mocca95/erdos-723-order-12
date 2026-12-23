#include <iostream>
#include <algorithm>
#include <set>
#include <cassert>
#include <bitset>
#include <vector>
using namespace std;
using P=unsigned long long;
using B=bitset<129>;
struct Part {
    vector<int> blocks;
    B mask;
    bool alive=true;
};
struct Solver{
 int n, m;
 vector<P> blocks;
 vector<int> through[33], here[129];
 vector<Part> parts;
 void gen(P used,Part &t){
    P rest=((1ULL<<n)-1)^used;
    if(rest==0) {
        for(int i:t.blocks)here[i].push_back(parts.size());
        parts.push_back(t);return;
    }
    if(__builtin_popcountll(rest)>4*(13-int(t.blocks.size())))return;
    int x=63-__builtin_clzll(rest);
    for(int i:through[x])if(!(blocks[i]&used)){
        t.mask.set(i);t.blocks.push_back(i);
        gen(used|blocks[i],t);
        t.blocks.pop_back();t.mask.reset(i);
    }
 }
 int pivot, target,remain;
 vector<char> marked;
 vector<int> chosen;
 void dfs(vector<int>const& need,vector<int>const& avail){
    if(need.empty()){
        assert(chosen.size()==target);
        for(int a:chosen)if(!marked[a]){marked[a]=1;remain--;}
        return;
    }
    unsigned int cnt[129]={};
    for(int a:avail)for(int b:parts[a].blocks)cnt[b]++;
    int next=need.back();for(int b:need)if(cnt[b]<cnt[next])next=b;
    if(!cnt[next])return;
    vector<int> shrunk,live;
    shrunk.reserve(need.size());live.reserve(avail.size());
    for(int a:avail)if(parts[a].mask.test(next)){
        B row=parts[a].mask;row.reset(pivot);
        shrunk.clear();live.clear();
        for(int j:need)if(!row.test(j))shrunk.push_back(j);
        for(int j:avail)if((row&parts[j].mask).none())live.push_back(j);
        chosen.push_back(a);
        dfs(shrunk,live);
        chosen.pop_back();
        if(remain==0)return;
    }
 }
 int prune(){
    bool delta=true;
    while(delta){
        delta=false;
        for(int i=m-1;i>=0;i--){
            pivot=i;target=13-__builtin_popcountll(blocks[i]);
            vector<int> need,avail;
            for(int j=0;j<m;j++)if(!(blocks[i]&blocks[j]))need.push_back(j);
            for(int j:here[i])if(parts[j].alive)avail.push_back(j);
            marked.assign(parts.size(),0);
            remain=avail.size();
            dfs(need,avail);
            if(remain==int(avail.size()))return i;
            if(remain){
                delta=true;
                for(int k:avail)if(!marked[k])parts[k].alive=false;
            }
        }
    }
    return -1;
 }
 void finish(){
    int q=0,occ[129][129]={};
    for(Part const& p:parts)if(p.alive){
        q++;
        for(int i:p.blocks)for(int j:p.blocks)if(i<j)occ[i][j]++;
    }
    vector<P> lines=blocks;
    int newpt=n;
    for(Part const& p:parts)if(p.alive){
        bool forced=false;
        for(int i:p.blocks)for(int j:p.blocks)if(i<j&&occ[i][j]==1)forced=true;
        if(!forced)continue;
        assert(newpt<40);
        for(int i:p.blocks)lines[i]|=1ULL<<newpt;
        newpt++;
    }
    assert(newpt==40);
    for(int i=n;i<40;i++){
        P more=(1ULL<<40)-1;
        int degree=0;
        for(int j=0;j<m;j++)if(lines[j]>>i&1){
            degree++;
            more&=~lines[j];
        }
        more|=1ULL<<i;
        if(degree==12&&find(lines.begin(),lines.end(),more)==lines.end())lines.push_back(more);
    }
    assert(lines.size()==130);
    P join[40][40]={};
    for(P b:lines) {
        assert(__builtin_popcountll(b)==4);
        for(int i=0;i<40;i++)if(b>>i&1)for(int j=0;j<i;j++)if(b>>j&1) {
            assert(!join[i][j]);join[i][j]=join[j][i]=b;
        }
    }
    set<P> planes;
    for(int i=0;i<40;i++)for(int j=0;j<i;j++){
        assert(join[i][j]);
        for(int k=0;k<j;k++)if(!(join[i][j]>>k&1)){
            P x=(1ULL<<i)|(1ULL<<j)|(1ULL<<k),y=x;
            while(y&&__builtin_popcountll(x)<=13){
                int a=__builtin_ctzll(y);y&=y-1;
                P extra=0;
                for(P z=x;z;z&=z-1)extra|=join[a][__builtin_ctzll(z)];
                y|=extra&~x;x|=extra;
            }
            if(__builtin_popcountll(x)==13)planes.insert(x);
        }
    }
    int t=0;
    for(P b:lines){
        int w=0;
        for(P x:planes) {
            int o=__builtin_popcountll(b&x); assert(o==1||o==4);
            w+=(o==4);
        }
        t=max(t,w);
    }
    assert(t==4);
    cout<<" retained "<<q<<" subplanes "<<planes.size()<<" maximum on one line "<<t<<endl;
 }
 void go(int i,int j){
    blocks.resize(m);
    for(auto &b:blocks)cin>>b;
    sort(blocks.begin(),blocks.end(),[](P x,P y){
        int u=__builtin_popcountll(x),v=__builtin_popcountll(y);
        return u!=v?u<v:x<y;
    });
    for(int k=0;k<m;k++)for(int a=0;a<n;a++)if(blocks[k]>>a&1)through[a].push_back(k);
    Part t;gen(0,t);
    cout<<n<<" model "<<i<<" design "<<j<<" blocks "<<m<<" partitions "<<parts.size()<<flush;
    int r=prune();
    if(r>=0)cout<<" no resolution at "<<r<<endl;else finish();
 }
};
int main(){
 int n,i,j,m;
 while(cin>>n>>i>>j>>m){
    Solver s;s.n=n;s.m=m;s.go(i,j);
 }
}
