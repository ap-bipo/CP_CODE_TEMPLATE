#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define pb push_back
#define task "TWOLINKS"
#define DEBUG cout<<"\n________\n"
using namespace std;


const int N = 1e4+20;
vector<int> adj[N];
int n,m,q;
int num[N];
bool del[N];
int low[N];
int id[N];
int up = 0;
int scc = 0;
bitset<N> in[N];
bitset<N> out[N];
vector<pair<int,int>> edges;
stack<int> st;

void tarjan(int u)
{
    low[u] = num[u] = ++up;
    st.push(u);
    for(int v:adj[u])
    {
        if(del[v] == true) continue;
        if(num[v] == 0)
        {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        }else low[u] = min(low[u], num[v]);
    }
    if(low[u] == num[u])
    {
        scc++;
        int v;
        // DEBUG;
        // cout<<scc<<" : ";
        do
        {
            v = st.top();
            // cout<<v<<' ';
            in[scc][v] = 1;
            out[scc][v] = 1;
            id[v] = scc;
            del[v] = true;
            st.pop();
        }while(v!=u);
        // DEBUG;
    }
}

void print(bitset<N> x)
{
    for(int i=0;i<10;i++) cout<<x[i];
}

void solve()
{
    cin>>n>>m>>q;
    for(int i=1;i<=m;i++)
    {
        int u,v; cin>>u>>v;
        edges.pb({u,v});
        adj[u].pb(v);
    }
    for(int i=1;i<=n;i++) if(num[i] == 0) tarjan(i);
    for(int i=1;i<=n;i++) adj[i].clear();
    for(pair<int,int> i : edges)  if(id[i.fi] != id[i.se]) adj[id[i.fi]].pb(id[i.se]);
    for(int i=1;i<=scc;i++)
    {
        sort(adj[i].begin(),adj[i].end());
        adj[i].erase(unique(adj[i].begin(),adj[i].end()),adj[i].end());
    }
    // for(int i=1;i<=scc;i++) for(int j:adj[i]) cout<<i<<' '<<j<<'\n';
    // thuan chieu topo
    for(int u=scc;u>=1;u--) for(int v:adj[u]) in[v] |= in[u];
    // nguoc chieu topo
    for(int u=1;u<=scc;u++) for(int v:adj[u]) out[u] |= out[v];
    // DEBUG;
    // cout<<"IN:\n";
    // for(int i=1;i<=scc;i++)
    // {
    //     cout<<i<<" : ";
    //     print(in[i]);
    //     cout<<'\n';
    // }
    // DEBUG;
    // cout<<"OUT:\n";
    // for(int i=1;i<=scc;i++)
    // {
    //     cout<<i<<' ';
    //     print(out[i]);
    //     cout<<'\n';
    // }
    // DEBUG;
    


    while(q--)
    {
        int a,b,c,d;
        cin>>a>>b>>c>>d;
        bitset<N> in_a,out_a;
        int ia,ib,ic,id_d;
        ia = id[a];
        ib = id[b];
        ic = id[c];
        id_d = id[d];
        out_a = out[ia] | out[ib];
        in_a = in[ia];
        if(out_a[c] == true) out_a |= out[ic] | out[id_d];
        if(in_a[d] == true) in_a |= in[ic] | in[id_d];
        cout<<(in_a & out_a).count()<<'\n';
        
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