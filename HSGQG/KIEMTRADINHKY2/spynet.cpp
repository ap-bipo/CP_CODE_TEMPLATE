#include<bits/stdc++.h>
#define ll long long
#define task "SPYNET"
#define in insert
#define pb push_back
#define se second
#define fi first
using namespace std;

const int N = 1e5+20;
vector<int> adj[N];
vector<int> out[N];
int deg[N], pos[N];
bool visited[N];
int n, m, S;
bool cmp(int a, int b) {return pos[a]<pos[b];}

bool has_edge(int a, int b)
{
    int u,v;
    if(pos[a]<pos[b]) u=a, v=b;
    else u=b, v=a;
    for(int x : out[u]) if(x == v) return true;
    return false;
}

void solve()
{
    memset(visited,false,sizeof(visited));
    memset(deg,0,sizeof(deg));
    cin>>n>>m>>S;
    for(int i=1;i<=m;i++)
    {
        int u, v;
        cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
        deg[u]++;
        deg[v]++;
    }

    if(S == 1) 
    {
        cout<<n;
        return;
    }
    else if(S == 2)
    {
        cout<<m;
        return;
    }
    else if(S>=5)
    {
        cout<<0;
        return;
    } 

    set<pair<int,int>> s;
    for(int i = 1; i <= n; i++) s.in({deg[i], i});
    //cout<<"CAC"<<'\n';
    int cur = 0;
    while(!s.empty())
    {
        pair<int,int> p = *s.begin();
        s.erase(s.begin());
        int u = p.se;
        visited[u] = true;
        pos[u] = ++cur;
        for(int v:adj[u])
        {
            if(visited[v]==false)
            {
                s.erase({deg[v], v});
                deg[v]--;
                s.in({deg[v], v});
            }
        }
    }

    for(int u=1;u<=n;u++)
    {
        for(int v : adj[u]) if(pos[u]<pos[v]) out[u].pb(v);
        sort(out[u].begin(),out[u].end(),cmp);
    }

    ll ans=0;
    for(int u=1;u<=n;u++)
    {
        int K = out[u].size();
        if(K<S-1) continue;
        for(int mask = 1; mask<(1 << K); mask++)
        {
            if(__builtin_popcount(mask)==S-1)
            {
                vector<int> op;
                for(int i=0;i<K;i++) if((mask >> i) & 1) op.pb(out[u][i]);
                bool kt = true;
                for(int i=0;i<op.size();i++)
                {
                    if(kt == false) break;
                    for(int j=i+1;j<op.size();j++)
                    {
                        if(has_edge(op[i],op[j])==false)
                        {
                            kt = false;
                            break;
                        }
                    }
                }
                if(kt==true) ans++;
            }
        }
    }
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
    int t = 1;
    while(t--) solve();
}