#ifdef NDEBUG
#error Assertions required
#endif
// Enumerate the ternary lifts of AG(2,3) modulo changes of coordinates.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <set>
#include <vector>
using namespace std;

using Line = array<int,3>;
using Map = array<int,9>;
using Vec = array<int,12>;
vector<Line> lines;
vector<Map> group;
int index_of[9][9]{};

void init() {
    for(int a=0;a<9;++a) for(int b=a+1;b<9;++b) for(int c=b+1;c<9;++c)
        if((a/3+b/3+c/3)%3==0 && (a+b+c)%3==0) {
            for(int i:{a,b,c}) for(int j:{a,b,c}) if(i!=j)
                index_of[i][j]=(int)lines.size();
            lines.push_back({a,b,c});
        }
    Map p{};
    for(int i=0;i<9;++i) p[i]=i;
    do {
        bool ok=true;
        for(auto [i,j,k]:lines)
            if(index_of[p[i]][p[j]]!=index_of[p[i]][p[k]]) {ok=false; break;}
        if(ok) group.push_back(p);
    } while(next_permutation(p.begin(),p.end()));
    assert(group.size()==432 && lines.size()==12 && lines[3][0]==0);
}

// A 16-bit word stores the two signs after the first in each of the
// eight lines missing 0. Lines through 0 use all positive signs.
int sign_at(int word,int l,int i) {
    auto [a,b,c]=lines[l];
    assert(i==a || i==b || i==c);
    return (l<4 || i==a || !(word & (1<<(2*(l-4)+(i==c))))) ? 1 : -1;
}

struct Action {
    Vec dst{}, mult{};
    int apply(int word,const Map &p) {
        int f[9]={1};
        int s[12][9]{};
        for(int l=0;l<12;++l) {
            auto [i,j,k]=lines[l];
            dst[l]=index_of[p[i]][p[j]];
            for(int u:lines[l]) s[dst[l]][p[u]]=sign_at(word,l,u);
        }
        for(int i=1;i<9;++i) {
            int l=index_of[0][i];
            f[i]=s[l][0]*s[l][i];
        }
        int image=0;
        for(int l=0;l<12;++l) {
            int t=dst[l];
            auto [a,b,c]=lines[t];
            mult[l]=s[t][a]*f[a];
            for(int u:{b,c}) if(mult[l]*s[t][u]*f[u]<0) {
                assert(t>=4);
                image |= 1<<(2*(t-4)+(u==c));
            }
        }
        return image;
    }
    Vec operator()(Vec v) const {
        Vec w{};
        for(int i=0;i<12;++i) w[dst[i]]=(3+mult[i]*v[i])%3;
        return w;
    }
};

struct Quotient {
    Vec basis[12]{};
    int count=1;
    explicit Quotient(int w) {
        for(int i=0;i<9;++i) {
            Vec v{};
            for(int l=0;l<12;++l) for(int j:lines[l]) if(i==j)
                v[l]=(3+sign_at(w,l,i))%3;
            reduce(v);
            for(int j=0;j<12;++j) if(v[j]) {
                if(v[j]==2) for(int &x:v) x=(2*x)%3;
                basis[j]=v;
                break;
            }
        }
        for(int j=0;j<12;++j) if(!basis[j][j]) count*=3;
    }
    void reduce(Vec &v) const {
        for(int i=0;i<12;++i) if(basis[i][i] && v[i]) {
            int m=3-v[i];
            for(int j=i;j<12;++j) v[j]=(v[j]+m*basis[i][j])%3;
        }
    }
    Vec decode(int n) const {
        Vec v{};
        for(int j=0;j<12;++j) if(!basis[j][j]) {v[j]=n%3; n/=3;}
        assert(!n);
        return v;
    }
    int encode(Vec v) const {
        reduce(v);
        int n=0;
        for(int j=11;j>=0;--j) if(!basis[j][j]) n=3*n+v[j];
        return n;
    }
};

int main() {
    init();
    vector<bool> seen(65536);
    int types=0,signs=0;
    for(int w=0;w<65536;++w) if(!seen[w]) {
        ++signs;
        vector<Action> stabilizer;
        for(const auto &p:group) {
            Action act;
            int k=act.apply(w,p);
            assert(k>=w);
            seen[k]=true;
            if(k==w) stabilizer.push_back(act);
        }
        Quotient q(w);
        vector<bool> done(q.count);
        for(int n=0;n<q.count;++n) if(!done[n]) {
            Vec v=q.decode(n);
            for(const Action &act:stabilizer) {
                Vec u=act(v);
                done[q.encode(u)]=true;
                for(int &x:u) x=(2*x)%3;
                done[q.encode(u)]=true;
            }
            cout<<w<<" ";
            for(int x:v) cout<<x;
            cout<<"\n";
            ++types;
        }
    }
    cerr<<signs<<" sign orbits; "<<types<<" lifts\n";
    assert(types==2625);
}
