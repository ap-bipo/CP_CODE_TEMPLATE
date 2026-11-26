#include<bits/stdc++.h>
#define ll long long
#define task "KROBOT"
#define pb push_back
#define fi first
#define se second
using namespace std;

const int N = 105;
int n,m,k;

int ID(int u,int t){ return t * n + u;}
vector<pair<int,int>> edges;

bool reach[N][N];

struct Edge{ int v; ll cap; };

struct Dinic
{
    int n;
    vector<Edge> e;
    vector<vector<int>> adj;
    vector<int> lvl,ptr;
    Dinic(int _sz) : adj(_sz+5), lvl(_sz+5), ptr(_sz+5){}
    void add(int u,int v,ll cap)
    {
        adj[u].pb(e.size()); e.pb({v,cap});
        adj[v].pb(e.size()); e.pb({u,0});
    }
    bool bfs(int s,int t)
    {
        fill(lvl.begin(),lvl.end(),-1);
        queue<int> q;
        lvl[s] = 0;
        q.push(s);
        while(!q.empty())
        {
            int u = q.front(); q.pop();
            for(int id : adj[u])
            {
                if(e[id].cap > 0 && lvl[e[id].v] == -1 )
                {
                    lvl[e[id].v] = lvl[u] + 1;
                    q.push(e[id].v);
                }
            }
        }
        return lvl[t] != -1;
    }

    ll dfs(int u,int t,ll pushed)
    {
        if(pushed == 0 || u == t) return pushed;
        for(int& i = ptr[u]; i < (int)adj[u].size(); i++)
        {
            int id = adj[u][i];
            int v = e[id].v;
            if( lvl[v] != lvl[u]+1 || e[id].cap == 0) continue;
            ll tr = dfs(v,t,min(pushed,e[id].cap));
            if(tr == 0) continue;
            e[id].cap -= tr;
            e[id^1].cap += tr;
            return tr;
        }
        return 0;
    }

    ll MaxFlow(int s,int t, ll limit)
    {
        ll flow = 0;
        while(flow < limit && bfs(s,t) == true)
        {
            fill(ptr.begin(),ptr.end(),0);
            while(flow < limit)
            {
                ll pushed = dfs(s,t,limit-flow);
                if(pushed == 0) break;
                flow += pushed;
            }
        }
        return flow;
    }
};



void solve()
{
    memset(reach,false,sizeof(reach));
    cin>>n>>m>>k;
    for(int i=1;i<=m;i++)
    {
        int u,v; cin>>u>>v;
        edges.pb({u,v});
    }
    Dinic dinic(n*n);
    ll flow = 0;
    int S = ID(1,0);
    int T = 0;
    reach[1][0] = true;
    for(int t=1;t<=n;t++)
    {
        for(pair<int,int> p : edges)
        {
            int u = p.fi;
            int v = p.se;
            if(u!=n && reach[u][t-1] == true)
            {
                reach[v][t] = true;
                dinic.add(ID(u,t-1), ID(v,t), 1);
            }
        }
        if(reach[n][t] == true)
        {
            dinic.add(ID(n,t),T,k);
            flow += dinic.MaxFlow(S,T,k-flow);
            if(flow == k)
            {
                cout<<t;
                return ;
            }
        }
    }
    cout<<-1;
    return ;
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