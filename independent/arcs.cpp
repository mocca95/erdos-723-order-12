#ifdef NDEBUG
#error Assertions required
#endif
#include <cassert>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;
using mask=__uint128_t;
using tr=array<int,3>;
using cl=array<int,9>;
using fingerprint = array<array<short,80>,117>;
int g[117][117];
vector<int> blocks;
vector<cl> classes;
vector<mask> eligible[4681];
mask pairs[4681], past[131];
vector<int> pencils[27];
tr base[] = {{0,1,2},{0,3,6},{0,4,8},{0,5,7},{1,3,8},{1,4,7},{1,5,6},{2,3,7},{2,4,6},{2,5,8},{3,4,5},{6,7,8}};
int place[9][9][9];
int rank3(){
    int pivot[27][27]={},r=0;
    for(auto b:blocks){
        int v[27];
        for(int j=0;j<27;j++)v[j]=(b>>j)&1;
        for(int j=26;j>=0;j--) if(v[j]){
            if(pivot[j][j]==0) {
                for(int k=0;k<=j;k++)pivot[j][k]=v[j]*v[k]%3;
                r++; break;
            }
            int f=3-v[j];
            for(int k=0;k<=j;k++) v[k]=(v[k]+f*pivot[j][k])%3;
        }
    }
    return r;
}
void make_blocks(int w,string b) {
    for(auto &p:pencils)p.clear();
    blocks.clear();
    map<tr,int> t;
    int seen[27][27]={};
    for(int x=0;x<27;x++)for(int y=x+1;y<27;y++)for(int z=y+1;z<27;z++){
        int i=x/3,j=y/3,k=z/3;
        tr key;
        if(i==k)key={-1,i,0};
        else {
            int l=place[i][j][k];
            if(l<0)continue;
            int a=1-2*((w<<8)>>(2*l)&1);
            int c=1-2*((w<<8)>>(2*l+1)&1);
            if((60+x+a*y+c*z)%3!=b[l]-48)continue;
            key={l,x,y};
        }
        t[key]=(1<<x)+(1<<y)+(1<<z);
        assert(++seen[x][y]==1&&++seen[y][z]==1&&++seen[x][z]==1);
    }
    for(int x=0;x<27;x++)for(int y=x+1;y<27;y++)assert(seen[x][y]==1);
    for(auto [_,b]:t) {
        for(int k=b;k;k&=k-1)pencils[__builtin_ctz(k)].push_back(blocks.size());
        blocks.push_back(b);
    }
    assert(blocks.size()==117 && rank3()==24);
    int h=0;
    for(int i=1;i<117;i++)for(int j=0;j<i;j++)if(!(blocks[i]&blocks[j])){
        g[i][j]=g[j][i]=++h;
        pairs[h]=(mask(1)<<i)+(mask(1)<<j);
        eligible[h].clear();
    }else g[i][j]=g[j][i]=0;
    assert(h==4680);
}
cl chosen;
void enum_cl(int left,int depth) {
    if(!left) {
        assert(depth==9);
        cl v=chosen;
        sort(v.begin(),v.end(),[](int a,int b){return __builtin_ctz(blocks[a])<__builtin_ctz(blocks[b]);});
        classes.push_back(v);
        return;
    }
    for(int b:pencils[31-__builtin_clz(left)])if((left&blocks[b])==blocks[b]){
        chosen[depth]=b;
        enum_cl(left-blocks[b],depth+1);
    }
}
fingerprint build(){
    classes.clear();
    enum_cl((1<<27)-1,0);
    sort(classes.begin(),classes.end());
    for(cl&c:classes) {
        mask m=0;
        for(auto b:c)m|=mask(1)<<b;
        for(int i:c)for(int j:c)if(i<j)eligible[g[i][j]].push_back(m);
    }
    fingerprint f;
    for(int i=0;i<117;i++){
        int k=0;
        for(int j=0;j<117;j++)if(g[i][j]){
            int cnt=eligible[g[i][j]].size();
            assert(cnt<32768);
            f[i][k++]=cnt;
        }
        assert(k==80);
        sort(f[i].begin(),f[i].end());
    }
    sort(f.begin(),f.end());
    return f;
}
int nodes,mdepth;
bool ok(mask m,int depth) {
    while(depth) {
        mask common=m&past[--depth];
        if(common & (common-1))return false;
    }
    return true;
}
void play(istringstream &ss,int depth){
    int p;
    assert((ss>>p)&& 1<=p && p<=4680 && ok(pairs[p],depth));
    nodes++;
    mdepth=max(mdepth,depth);
    for(mask cand:eligible[p])if(ok(cand,depth)){
        past[depth]=cand;
        play(ss,depth+1);
    }
}
int main(){
    for(auto &a:place)for(auto &b:a)for(auto &c:b)c=-1;
    for(int l=0;l<12;l++){auto [i,j,k]=base[l];place[i][j][k]=l;}
    ifstream counts("counts.txt"),pivots("tmp/certificate.txt");
    string row,tree;
    set<fingerprint> seen;
    size_t classes_sum=0;
    int total=0;
    while(getline(counts,row)){
        string b,extra;
        int w,c,n,d;
        istringstream a(row);
        assert((a>>w>>b>>c>>n>>d)&&!(a>>extra)&&getline(pivots,tree));
        make_blocks(w,b);
        auto f=build();
        assert(seen.insert(f).second&&int(classes.size())==c);
        classes_sum+=classes.size();
        nodes=mdepth=0;
        istringstream ss(tree);
        play(ss,0);
        assert(!(ss>>extra)&&n==nodes&&d==mdepth);
        total+=nodes;
        if(seen.size()%400==0)cerr<<seen.size()<<endl;
    }
    assert(seen.size()==2624&&!getline(pivots,tree));
    cout<<seen.size()<<" systems, "<<classes_sum<<" classes, "<<total<<" pivots accepted\n";
}
