#include<bits/stdc++.h>
#define ll long long
#define task "ROUNDPAIR"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

const int N = 200005;
vector<int> adj[N];
int x[N];
int low[N];
int num[N];
int up = 0;
int n,m,L,R;
bool del[N];
int scc = 0;
ll ans = 0;
set<pair<int,int>> s;
stack<int> st;
vector<int> adj_scc[N];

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
            adj_scc[scc].pb(x[v]);
            st.pop();
            del[v] = true;
        }while(v!=u);
    }
}

void process(int id)
{
    sort(adj_scc[id].begin(),adj_scc[id].end());
    int n = (int)adj_scc[id].size();
    //for(int i : adj_scc[id]) cout<<i<<'\n';
    for(int i=0;i<n-1;i++)
    {
        int it1 = lower_bound(adj_scc[id].begin()+i+1,adj_scc[id].end(),adj_scc[id][i]+L) -  adj_scc[id].begin();
        int it2 = upper_bound(adj_scc[id].begin()+i+1,adj_scc[id].end(),adj_scc[id][i]+R) - adj_scc[id].begin();
        ans += (it2-it1);
    }
    //cout<<"__\n";
}
  

void solve()
{
    cin>>n>>m>>L>>R;
    for(int i=1;i<=n;i++) cin>>x[i];
    for(int i=1;i<=m;i++)
    {
        int u,v; cin>>u>>v;
        if(u==v) continue;
        s.in({u,v});
    }
    for(pair<int,int> i:s) adj[i.fi].pb(i.se);
    for(int i=1;i<=n;i++) if(num[i] == 0) dfs(i);
    for(int i=1;i<=scc;i++) process(i);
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
    memset(del,false,sizeof(del));
    while(t--) solve();
}