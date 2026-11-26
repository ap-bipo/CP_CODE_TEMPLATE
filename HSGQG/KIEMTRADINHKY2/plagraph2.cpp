#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define se second
#define in insert
#define task "PLAGRAPH2"
using namespace std;

struct TWOSAT
{
    int n;
    vector<vector<int>> adj;
    vector<int> num, low, comp, st;
    int cur=0, scc_cnt=0;

    TWOSAT(int n) : n(n),adj(2*n),num(2*n,0),low(2*n,0),comp(2*n,-1) {}
    void add_xor(int u, int v)
    {
        adj[2*u].pb(2*v+1);
        adj[2*v].pb(2*u+1);
        adj[2*u+1].pb(2*v);
        adj[2*v+1].pb(2*u);
    }

    void dfs(int u)
    {
        num[u]=low[u]=++cur;
        st.pb(u);
        for(int v : adj[u])
        {
            if(!num[v])
            {
                dfs(v);
                low[u] = min(low[u], low[v]);
            }else if (comp[v] == -1) low[u] = min(low[u], num[v]);
        }
        if(low[u] == num[u])
        {
            while(true){
                int v = st.back();
                st.pop_back();
                comp[v] = scc_cnt;
                if (u == v) break;
            }
            scc_cnt++;
        }
    }

    bool solve()
    {
        for(int i=0;i<2*n;i++) if(!num[i]) dfs(i);
        for(int i=0;i<n;i++) if(comp[2*i]==comp[2*i+1]) return false;
        return true;
    }
};

void solve()
{
    int n, m;
    cin>>n>>m;
    vector<pair<int,int>> edges(m);
    for(int i=0;i<m;i++) cin>>edges[i].fi>>edges[i].se;

    vector<int> pos(n+1);
    for(int i=1;i<=n;i++)
    {
        int p; cin>>p;
        pos[p]=i;
    }
    set<pair<int,int>> s;
    vector<pair<int, int>> op;
    for(pair<int,int> x : edges)
    {
        int u=x.fi;
        int v=x.se;
        int l=pos[u],r=pos[v];
        if (l>r) swap(l,r);
        if (r-l==1||(l==1&&r==n)) continue; 
        s.in({l,r});
    }
    for(pair<int,int> x:s) op.pb(x);
    //cout<<"CAC"<<'\n';
    int k = op.size();
    if(n>=3&&k>3*n-6)
    {
        cout<<"NO\n";
        return;
    }
    TWOSAT sat(k);
    //cout<<"CAC"<<'\n';
    for(int i=0;i<k;i++)
    {
        for(int j=i+1;j<k;j++)
        {
            if (op[i].fi<op[j].fi && op[j].fi<op[i].se && op[i].se<op[j].se) sat.add_xor(i,j);
        }
    }
    if(sat.solve() == true) cout<<"YES\n";
    else cout<<"NO\n";
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    if(fopen(task".INP","r"))
    {
        freopen(task".INP","r",stdin);
        freopen(task".OUT","w",stdout);
    }
    int t;
    cin>>t;
    while(t--) solve();
    return 0;
}