#include<bits/stdc++.h>
#define task "task"
#define ll long long
#define pb push_back
using namespace std;

const int N = 2e5+20;
int n,q;
ll a[N];
int tin[N];
int up=0;
int tout[N];
vector<int> adj[N];

struct segment
{
    vector<ll> st;
    segment(int _sz) : st(4*_sz+5){}
    void upd(int id,int l,int r,int i,ll x)
    {
        if(r<i || i<l) return ;
        if(l==r) 
        {
            st[id] = x;
            return ;
        }
        int mid = l+(r-l)/2;
        upd(id*2,l,mid,i,x);
        upd(id*2+1,mid+1,r,i,x);
        st[id] = st[id*2+1] + st[id*2];
    }
    ll get(int id,int l,int r,int u,int v)
    {
        if(u>r || v<l) return 0;
        if(u<=l&&r<=v) return st[id];
        int mid = l+(r-l)/2;
        return get(id*2,l,mid,u,v) + get(id*2+1,mid+1,r,u,v);
    }
} st(N);


void dfs(int u,int p)
{
    tin[u] = ++up;
    st.upd(1,1,n,tin[u],a[u]);
    for(int v : adj[u])
    {
        if(v==p) continue;
        dfs(v,u);
    }
    tout[u] = up;
    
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
    while(q--)
    {
        int t; cin>>t;
        if(t==1)
        {
            int s;
            ll x;
            cin>>s>>x;
            st.upd(1,1,n,tin[s],x);
        }
        else
        {
            int s; cin>>s;
            cout<<st.get(1,1,n,tin[s],tout[s])<<'\n';
        }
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