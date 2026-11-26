#include<bits/stdc++.h>
#define ll long long
#define task "ncom"
#define fi first
#define se second
#define pb push_back
using namespace std;

const int N = 2e5+20;
int n, m;
int a[N], dep[N], laz[N];
vector<int> adj[N], End[N];
multiset<int> s[N];
int ans = 0;

void dfs(int u)
{
    for(int v : adj[u])
    {
        dep[v] = dep[u] + 1;
        dfs(v);
        if(s[u].size() < s[v].size())
        {
            swap(s[u], s[v]);
            swap(laz[u], laz[v]);
        }
        for(int x : s[v])
        {
            s[u].insert(x + laz[v] - laz[u]);
        }
        s[v].clear();
    }
    for(int d : End[u])
    {
        s[u].insert(d - laz[u]);
    }
    while(!s[u].empty() && *s[u].rbegin() + laz[u] > dep[u])
    {
        s[u].erase(prev(s[u].end()));
    }
    while((int)s[u].size() > a[u])
    {
        s[u].erase(s[u].begin());
        ans++;
    }
}

void solve()
{
    cin>>n>>m;
    for(int i=2;i<=n;i++)
    {
        int p;
        cin>>p;
        adj[p].pb(i);
    }
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++)
    {
        int u, v;
        cin>>u>>v;
        adj[0].clear();
        End[u].pb(dep[v]);
    }
    End[0].clear();
}

void solve_main()
{
    cin>>n>>m;
    for(int i=2;i<=n;i++)
    {
        int p;
        cin>>p;
        adj[p].pb(i);
    }
    for(int i=1;i<=n;i++) cin>>a[i];
    dep[1] = 1;
    vector<pair<int,int>> q(m);
    for(int i=0;i<m;i++) cin>>q[i].fi>>q[i].se;
    auto calc_dep = [&](auto& self, int u) -> void {
        for(int v : adj[u])
        {
            dep[v] = dep[u] + 1;
            self(self, v);
        }
    };
    calc_dep(calc_dep, 1);
    for(int i=0;i<m;i++)
    {
        End[q[i].fi].pb(dep[q[i].se]);
    }
    dfs(1);
    cout<<ans<<'\n';
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    if(fopen(task".inp","r"))
    {
        freopen(task".inp","r",stdin);
        freopen(task".out","w",stdout);
    }
    else if(fopen(task".INP","r"))
    {
        freopen(task".INP","r",stdin);
        freopen(task".OUT","w",stdout);
    }
    int t=1;
    while(t--) solve_main();
}