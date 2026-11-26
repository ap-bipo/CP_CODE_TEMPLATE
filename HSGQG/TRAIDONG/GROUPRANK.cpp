#include<bits/stdc++.h>
#define ll long long
#define task "GROUPRANK"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

const int N = 500025;
const int M = 10004;
vector<int> adj[N];
int low[N];
int num[N];
int up = 0;
int n,m,L,R;
bool del[N];
int scc = 0;
bitset<M> sz[M];
bitset<M> rev_sz[M];
int org_sum[N];
int visited[N];
ll pre[N];
ll suf[N];
int topo_list[N];
stack<int> st;
int scc_id[N];
vector<pair<int,int>> edges;

void dfs(int u)
{
    num[u] = low[u] = ++up;
    st.push(u);
    for(int v:adj[u])
    {
        if(del[v]) continue;
        if(!num[v])
        {
            dfs(v);
            low[u] = min(low[u],low[v]);
        }else low[u]=min(low[u],num[v]);
    }
    if(low[u] == num[u])
    {
        scc++;
        int v;
        do
        {
            v = st.top();
            sz[scc][v]=1;
            org_sum[scc]++;
            rev_sz[scc][v]=1;
            scc_id[v] = scc;
            st.pop();
            del[v] = true;
        }while(v!=u);
    }
}

stack<int> topo;

void topo_dfs(int u)
{
    visited[u] = 1;
    for (int v : adj[u])
    {
        if(!visited[v]) topo_dfs(v);
    }
    topo.push(u);
    visited[u] = 2;
}


void solve()
{
    cin>>n>>m;
    for(int i=1;i<=m;i++)
    {
        int u,v; cin>>u>>v;
        edges.pb({u,v});
        adj[u].pb(v);
    }
    for(int i=1;i<=n;i++) if(num[i] == 0) dfs(i);
    for(int i=1;i<=n;i++) adj[i].clear();
    for(int i=0;i<m;i++)  
    {
        int u = edges[i].fi;
        int v = edges[i].se;
        if(scc_id[u] != scc_id[v]) adj[scc_id[u]].pb(scc_id[v]);
    }
    for(int i=1;i<=scc;i++)
    {
        sort(adj[i].begin(),adj[i].end());
        adj[i].erase(unique(adj[i].begin(),adj[i].end()),adj[i].end());
    }
    // for(int i=1;i<=scc;i++)
    // {
    //     for(int j:adj[i]) cout<<i<<' '<<j<<' '<<sz[i].count()<<' '<<sz[j].count()<<'\n';
    // }
    for(int i=1;i<=scc;i++) if(!visited[i]) topo_dfs(i);

    int idx=0;
    while(!topo.empty())
    {
        topo_list[++idx] = topo.top();
        topo.pop();
    }
    for(int i=1;i<=scc;i++)
    {
        int u = topo_list[i];
        for(int v : adj[u]) sz[v] |= sz[u];
    }
    for(int i=scc;i>=1;i--)
    {
        int u = topo_list[i];
        for(int v : adj[u]) rev_sz[u] |= rev_sz[v];
    }


    for(int i=1;i<=n;i++)
    {
        int u = scc_id[i];
        //cout<<u<<' '<<sz[u].count()<<' '<<rev_sz[u].count()<<'\n';
        int pre_i = sz[u].count();
        int suf_i = n-(rev_sz[u].count()-org_sum[u]);
        cout<<pre_i<<' '<<suf_i<<'\n';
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
    memset(del,false,sizeof(del));
    while(t--) solve();
}