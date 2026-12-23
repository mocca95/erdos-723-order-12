// Check refutation trees with no dancing links and no symmetry reductions.
// Usage: verify counts.txt pivots.txt
#ifdef NDEBUG
#error Assertions required
#endif
#include <algorithm>
#include <array>
#include <cassert>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;
using Row=array<int,9>;
using Fingerprint=vector<vector<int>>;
struct Verify {
    vector<int> blocks, by[27];
    vector<Row> through[4681];
    int pair_id[117][117]{};
    bool occupied[4681]{};
    Row partial{};
    int classes=0, visits=0, depth=0;
    void append(int bits) {
        for(int p=0;p<27;++p) if((bits>>p)&1)
            by[p].push_back((int)blocks.size());
        for(int old:blocks) assert(__builtin_popcount(old&bits)<2);
        blocks.push_back(bits);
    }
    void build(int word,const string &rhs) {
        assert(rhs.size()==12 && 0<=word && word<65536);
        for(int i=0;i<9;++i) append(7<<(3*i));
        int l=0;
        for(int i=0;i<9;++i) for(int j=i+1;j<9;++j) {
            int k=3*((6-i/3-j/3)%3)+(18-i-j)%3;
            if(k<=j) continue;
            int ysign=l>=4 && ((word>>(2*l-8))&1) ? 2:1;
            int zsign=l>=4 && ((word>>(2*l-7))&1) ? 2:1;
            for(int x=0;x<3;++x) for(int y=0;y<3;++y) for(int z=0;z<3;++z)
                if((x+ysign*y+zsign*z)%3==rhs[l]-'0')
                    append((1<<(3*i+x))|(1<<(3*j+y))|(1<<(3*k+z)));
            ++l;
        }
        assert(l==12 && blocks.size()==117);
        int n=0;
        for(int i=0;i<117;++i) for(int j=0;j<i;++j)
            if(!(blocks[i]&blocks[j])) pair_id[i][j]=pair_id[j][i]=++n;
        assert(n==4680);
    }
    int rank() const {
        int a[117][27];
        for(int i=0;i<117;++i) for(int j=0;j<27;++j) a[i][j]=(blocks[i]>>j)&1;
        int r=0;
        for(int j=0;j<27;++j) {
            int k=r;
            while(k<117 && !a[k][j]) ++k;
            if(k==117) continue;
            swap(a[r],a[k]);
            for(int i=r+1;i<117;++i) {
                int m=(3-a[i][j]*a[r][j]%3)%3;
                for(int h=j;h<27;++h) a[i][h]=(a[i][h]+m*a[r][h])%3;
            }
            ++r;
        }
        return r;
    }
    void enumerate(int used,int d) {
        if(d==9) {
            ++classes;
            for(int i:partial) for(int j:partial) if(i<j)
                through[pair_id[i][j]].push_back(partial);
            return;
        }
        int p=__builtin_ctz(~(unsigned)used);
        for(int b:by[p]) if(!(blocks[b]&used)) {
            partial[d]=b;
            enumerate(used|blocks[b],d+1);
        }
    }
    Fingerprint fingerprint() const {
        Fingerprint f;
        for(int i=0;i<117;++i) {
            vector<int> row;
            for(int j=0;j<117;++j) if(pair_id[i][j])
                row.push_back((int)through[pair_id[i][j]].size());
            sort(row.begin(),row.end()); f.push_back(row);
        }
        sort(f.begin(),f.end());
        return f;
    }
    void check(istream &in,int d,int limit) {
        ++visits; depth=max(depth,d);
        int c=0;
        in>>c;
        assert(in && 1<=c && c<=4680 && !occupied[c] && visits<=limit);
        for(const Row &r:through[c]) {
            int ids[36], n=0;
            bool ok=true;
            for(int i=1;i<9 && ok;++i) for(int j=0;j<i;++j) {
                int id=pair_id[r[i]][r[j]];
                if(occupied[id]) {ok=false; break;}
                ids[n++]=id;
            }
            if(!ok) continue;
            assert(n==36);
            for(int k:ids) occupied[k]=true;
            check(in,d+1,limit);
            for(int k:ids) occupied[k]=false;
        }
    }
};

int main(int argc,char **argv) {
    assert(argc==3);
    ifstream counts(argv[1]), proof(argv[2]);
    assert(counts && proof);
    set<Fingerprint> shapes;
    int word,n,nodes,d,total=0;
    string rhs;
    while(counts>>word>>rhs>>n>>nodes>>d) {
        Verify v;
        v.build(word,rhs);
        assert(v.rank()==24);
        v.enumerate(0,0);
        assert(n==v.classes);
        if(!shapes.insert(v.fingerprint()).second) {
            cerr<<"Repeated invariant at "<<word<<" "<<rhs<<endl; return 1;
        }
        v.check(proof,0,nodes);
        assert(nodes==v.visits && d==v.depth);
        total+=nodes;
    }
    string extra;
    assert(counts.eof() && !(proof>>extra) && proof.eof());
    cout<<shapes.size()<<" distinct rank-24 systems, "<<total<<" verified nodes"<<endl;
    assert(shapes.size()==2624);
}
