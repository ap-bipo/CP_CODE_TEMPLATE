#include<bits/stdc++.h>
#define ll long long
#define task "GATEZONE"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

const int N = 200025;
const int MOD = 998244353;
vector<int> adj[N];
vector<int> rev_adj[N];
int low[N];
int num[N];
int up = 0;
int n,m,S,T;
bool del[N];
int scc=0;
stack<int> st;
int scc_id[N];
bool res[N];
ll f[N];
ll rev_f[N];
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
            scc_id[v] = scc;
            st.pop();
            del[v] = true;
        }while(v!=u);
    }
}

ll dfs2(int u, int target, int type)
{
    if (type == 1)
    {
        if(u == target) return f[u] = 1; 
        if(f[u] != -1) return f[u]%MOD;
        f[u] = 0;
        for(int v : adj[u]) f[u] = f[u]%MOD + dfs2(v, target, type)%MOD;
        return f[u]%MOD;
    }
    else
    {
        if(u == target) return rev_f[u] = 1;
        if(rev_f[u] != -1) return rev_f[u]%MOD;
        rev_f[u] = 0;
        for(int v : rev_adj[u]) rev_f[u] = rev_f[u]%MOD + dfs2(v, target, type)%MOD;
        return rev_f[u]%MOD;
    }
}

void solve()
{
    cin>>n>>m>>S>>T;
    for(int i=1;i<=m;i++)
    {
        int u,v; cin>>u>>v;
        edges.pb({u,v});
        adj[u].pb(v);
    }
    for(int i=1;i<=n;i++) if(num[i] == 0) dfs(i);
    for(int i=1;i<=n;i++) adj[i].clear();
    for(pair<int,int> p : edges)  
    {
        int u = p.fi;
        int v = p.se;
        if(scc_id[u] != scc_id[v]) adj[scc_id[u]].pb(scc_id[v]);
    }
    for(int i=1;i<=scc;i++)
    {
        sort(adj[i].begin(),adj[i].end());
        adj[i].erase(unique(adj[i].begin(),adj[i].end()),adj[i].end());
        for(int j : adj[i]) rev_adj[j].pb(i);
    }

    // cout<<"____\n";
    // for(int i=1;i<=scc;i++) for(int j : adj[i]) cout<<i<<' '<<j<<'\n';
    // cout<<"____\n";

    // cout<<scc_id[S]<<' '<<scc_id[T]<<'\n';
    
    if(scc_id[S] == scc_id[T])
    {
        for(int i=1;i<=scc;i++)
        {
            if(i==scc_id[S] || i==scc_id[T])
            {
                res[i] = 1;
                continue;
            }
            res[i] = 0;
        }
        for(int i=1;i<=n;i++) cout<<res[scc_id[i]];
        return ;
    }

    dfs2(scc_id[S],scc_id[T],1);
    ll target = f[scc_id[S]];
    dfs2(scc_id[T],scc_id[S],2);

    // for(int i=1;i<=n;i++) cout<<i<<" : "<<rev_f[i]<<'\n';
    // cout<<"____\n";
    // for(int i=1;i<=n;i++) cout<<i<<" : "<<f[i]<<'\n';

    for(int i=1;i<=scc;i++) 
    {
        if(i == scc_id[S] || i == scc_id[T])
        {
            res[i] = 1;
            continue;
        }
        if(rev_f[i] == -1) rev_f[i] = 0;
        if(f[i] == -1) f[i] = 0;
        ll op = rev_f[i]%MOD * f[i]%MOD;
        //cout<<op<<'\n';
        if(op == target) res[i] = 1;
        else res[i] = 0;
        
    }
    for(int i=1;i<=n;i++) cout<<res[scc_id[i]];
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
    memset(rev_f,-1,sizeof(rev_f));
    memset(f,-1,sizeof(f));
    while(t--) solve();
}