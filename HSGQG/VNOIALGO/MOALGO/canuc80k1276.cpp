#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define task "MO"
using namespace std;

const int N = 1e5+20;
int a[N];
int n,q;
int B;
int res[N];

struct que
{
    int l,r,k,id;
} queries[N];

struct fenwick
{
    int n;
    vector<int> st;
    fenwick(int _sz) : n(_sz), st(_sz+5, 0){}
    void upd(int idx,ll x)
    {
        for(; idx <= n; idx += idx & -idx) st[idx] += x;
    }
    ll query(int idx)
    {
        ll sum = 0;
        for(; idx>0 ; idx -= idx & -idx) sum += st[idx];
        return sum;
    }
    ll get(int l,int r)
    {
        if(l>r) return 0;
        return query(r) - query(l-1);
    }
};

struct compressor
{
    vector<ll> v;
    void add(ll x) {v.pb(x);}
    void compress()
    {
        sort(v.begin(),v.end());
        v.erase(unique(v.begin(),v.end()),v.end());
    }
    int get(ll x){ return (lower_bound(v.begin(),v.end(),x) - v.begin() + 1);}
    int sz(){return v.size();}
} COMP;


bool cmp(que x,que y)
{
    if(x.l/B != y.l/B) return x.l < y.l;
    return (x.l/B & 1) ? x.r > y.r : x.r < y.r;
}

void solve()
{   
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        COMP.add(a[i]);
    }
    cin>>q;
    B = max(1LL, (ll)(n / sqrt(q)));
    for(int i=1;i<=q;i++)
    {
        cin>>queries[i].l>>queries[i].r>>queries[i].k;
        queries[i].id = i;
        COMP.add(queries[i].k);
    }
    COMP.compress();    
    for(int i=1;i<=n;i++) a[i] = COMP.get(a[i]);
    sort(queries+1,queries+1+q,cmp);
    fenwick tree(COMP.sz());
    int L = 1;
    int R = 0;
    for(int i=1;i<=q;i++)
    {
        int l = queries[i].l;
        int r = queries[i].r;
        int op = COMP.get(queries[i].k);
        while (R < r) tree.upd(a[++R],1);
        while (L > l) tree.upd(a[--L],1);
        while (R > r) tree.upd(a[R--],-1);
        while (L < l) tree.upd(a[L++],-1);
        res[queries[i].id] = tree.get(op+1,COMP.sz());
    }
    for(int i=1;i<=q;i++) cout<<res[i]<<'\n';

}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    if(fopen(task".INP","r"))
    {
        freopen(task".INP","r",stdin);
        freopen(task".OUT","w",stdout);
    }
    int t=1;
    while(t--) solve();
}