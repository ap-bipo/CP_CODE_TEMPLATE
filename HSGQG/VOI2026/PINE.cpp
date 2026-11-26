#include<bits/stdc++.h>
#define ll long long
#define task "PINE"
#define pb push_back
using namespace std;

const int N = 2e5+20;

int chainID[N];
int chainHead[N];
int curChain = 1;
int up = 0;
int tin[N];
int tout[N];
int par[N];
int sz[N];
ll a[N];
vector<int> adj[N];
int n,q;
struct BIT
{
    vector<ll> bit;
    ll sum=0;
    ll lim=0;
    BIT(int _sz): bit(_sz+5), lim(_sz+1){}
    void add(ll idx,ll val)
    {
        if(idx <= 0) return;
        sum+=val;
        for(; idx <= lim; idx += idx & -idx) bit[idx]+=val;
    }
    ll query(ll idx)
    {
        ll ans = 0;
        for(; idx > 0; idx -= idx & -idx) ans += bit[idx];
        return ans;
    }
    ll get(ll x)
    {
        if(x <= 1) return sum;
        if(x > lim) return 0;
        return sum-query(x - 1);
    }
} bit(N);

struct segment
{
    struct node
    {
        ll sum;
        ll ma;
        node(): sum(0),ma(0){}
    };
    vector<node> st;
    segment(int _sz): st(4*_sz+5){}
    void upd_set(int id,int l,int r,int i,ll x)
    {
        if(r<i || i<l) return ;
        if(l==r) 
        {
            st[id].ma = x;
            st[id].sum = x;
            bit.add(x,1);
            return ;
        }
        int mid = (l+r)>>1;
        upd_set(id*2,l,mid,i,x);
        upd_set(id*2+1,mid+1,r,i,x);
        st[id].ma = max(st[id*2].ma, st[id*2+1].ma);
        st[id].sum = st[id*2].sum + st[id*2+1].sum;
    }
    void upd(int id,int l,int r,int u,int v,ll x)
    {
        if(r<u || v<l || st[id].ma < x) return;
        if(l==r)
        {
            bit.add(st[id].ma,-1);
            st[id].ma %= x;
            bit.add(st[id].ma,1);
            st[id].sum = st[id].ma;
            return ;
        }
        int mid = (l+r)>>1;
        upd(id*2,l,mid,u,v,x);
        upd(id*2+1,mid+1,r,u,v,x);
        st[id].ma = max(st[id*2].ma, st[id*2+1].ma);
        st[id].sum = st[id*2].sum + st[id*2+1].sum;
    }
    ll get(int id,int l,int r,int u,int v)
    {
        if(r<u || v<l) return 0;
        if(u<=l&&r<=v) return st[id].sum;
        int mid=(l+r)>>1;
        return get(id*2,l,mid,u,v) + get(id*2+1,mid+1,r,u,v);
    }
} st(N);

void dfs(int u,int p)
{
    sz[u]=1;
    for(int v:adj[u])
    {
        if(v==p) continue;
        dfs(v,u);
        sz[u] += sz[v];
        par[v] = u;
    }
}


void hld(int u,int p)
{
    tin[u] = ++up;
    if(chainHead[curChain] == 0) chainHead[curChain] = u;
    chainID[u] = curChain;
    int nxt = 0;
    for(int v:adj[u])
    {
        if(v==p) continue;
        if(nxt == 0 || sz[v] > sz[nxt]) nxt = v;
    }
    if(nxt != 0) hld(nxt,u);
    for(int v:adj[u])
    {
        if(v!=p && v!=nxt)
        {
            curChain++;
            hld(v,u);
        }
    }
    tout[u] = up;
}

void upd_tree(int u,int v,int t)
{
    while(chainID[u] != chainID[v])
    {
        if(tin[u] < tin[v]) swap(u,v);
        int z = chainHead[chainID[u]];
        st.upd(1,1,n,tin[z],tin[u],t);
        u = par[z];
    }
    if(tin[u] < tin[v]) swap(u,v);
    st.upd(1,1,n,tin[v],tin[u],t);
}



void solve()
{
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<n;i++)
    {
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs(1,0);
    hld(1,0);
    for(int i=1;i<=n;i++) st.upd_set(1,1,n,tin[i],a[i]);
    for(int i=1;i<=q;i++)
    {
        int u,v;
        ll x;
        cin>>u>>v>>x;
        upd_tree(u,v,x);
        ll ans = st.get(1,1,n,1,n);
        for(ll j=i;j<=N;j+=i) ans -= i*bit.get(j);
        cout<<ans<<'\n';
    }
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