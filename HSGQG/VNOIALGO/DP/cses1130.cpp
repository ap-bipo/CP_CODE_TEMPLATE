#include<bits/stdc++.h>
#define ll long long
#define task "task"
#define pb push_back
using namespace std;

const int N = 2e5+20;

vector<int> adj[N];
int n;
int res[N];
int sz[N];

bool cmp(int u,int v) {return sz[u]<sz[v];}

void dfs_sz(int u,int p)
{
    sz[u] = 1;
    for(int v:adj[u])
    {
        if(v==p) continue;
        dfs_sz(v,u);
        sz[u] += sz[v];
    }
}

void dfs(int u,int color,int p)
{
    int col = -1;
    for(int v : adj[u])
    {
        if(v==p) continue;
        col++;
        if(col == color) col++;
        res[col]++;
        dfs(v,col,u);
    
    }
}

void solve()
{
    cin>>n;
    for(int i=1;i<n;i++) 
    {
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs_sz(1,0);
    for(int i=1;i<=n;i++) sort(adj[i].begin(),adj[i].end(),cmp);
    dfs(1,-1,0);
    int ans = 0;
    for(int i=0;i<=n;i++) ans = max(ans,res[i]);
    cout<<ans;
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