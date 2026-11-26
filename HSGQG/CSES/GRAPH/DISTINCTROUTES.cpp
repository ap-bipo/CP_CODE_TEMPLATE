#include<bits/stdc++.h>
#define ll long long
#define task "task"
#define pb push_back
using namespace std;

int n,m;
const ll INF = 1e18;

struct edge
{
    int to;
    ll cap;
};

struct dinic
{
    vector<edge> e;
    vector<vector<int>> adj;
    vector<int> lvl,ptr;
    dinic(int _sz) : adj(_sz+2), lvl(_sz+2), ptr(_sz+2){}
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
            int u = q.front();
            q.pop();
            for(int id : adj[u])
            {
                int v = e[id].to;
                ll cap = e[id].cap;
                if(lvl[v] == -1 && cap > 0)
                {
                    lvl[v] = lvl[u]+1;
                    q.push(v);
                }
            }
        }
        return (lvl[t]!=-1);
    }

    ll dfs(int u,int t,ll pushed)
    {
        if(u==t || pushed == 0) return pushed;
        for(;ptr[u] < (int)adj[u].size(); ptr[u]++)
        {
            int id = adj[u][ptr[u]];
            int v = e[id].to;
            ll cap = e[id].cap;
            if(lvl[v] != lvl[u] + 1 || cap == 0) continue;
            ll tr = dfs(v,t,min(pushed,cap));
            if(tr == 0) continue;
            e[id].cap -= tr;
            e[id^1].cap += tr;
            return tr;
        }
        return 0;
    }

    ll MaxFlow(int s,int t,ll lim = INF)
    {
        ll flow = 0;
        while(flow < lim && bfs(s,t))
        {
            fill(ptr.begin(),ptr.end(),0);
            while(flow < lim)
            {
                ll pushed = dfs(s,t,lim - flow);
                if(pushed == 0) break;
                flow += pushed;
            }
        }
        return flow;
    }   

    bool trace_one(int u,int t,vector<int>& path)
    {
        path.pb(u);
        if(u==t) return true;
        for(int id : adj[u])
        {
            int v = e[id].to;
            if(id%2==0 && e[id^1].cap > 0) 
            {
                e[id^1].cap--;
                if(trace_one(v,t,path)) return true;
            }
        }
        return false;
    }

    void trace(int s,int t,int num_paths)
    {
        for(int i=0;i<num_paths;i++)
        {
            vector<int> path;
            if(trace_one(s,t,path)) 
            {
                cout<<(int) path.size()<<'\n';
                for(int x:path) cout<<x<<' ';
                cout<<'\n';
            }
        }
        
    }
};



namespace subfull
{
    void solve()
    {
        cin>>n>>m;
        dinic Dinic(n);
        for(int i=1;i<=m;i++) 
        {
            int u,v; cin>>u>>v;
            Dinic.add(u,v,1);
        }
        ll ans = Dinic.MaxFlow(1,n);
        cout<<ans<<'\n';
        Dinic.trace(1,n,ans);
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
    while(t--) subfull::solve();
}