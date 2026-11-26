#include<bits/stdc++.h>
#define ll long long
#define task "cteam"
#define fi first
#define se second
#define pb push_back
using namespace std;

const int N = 5e4+20;
int n, m, x;
ll w[N];
vector<int> adj[N];
int deg[N], pos[N], ord[N];
bool vis[N];
ll ans = -1;

void sub1()
{
    int adj_mask[15];
    memset(adj_mask, 0, sizeof(adj_mask));
    for(int i=1;i<=n;i++)
    {
        for(int v : adj[i])
        {
            adj_mask[i-1] |= (1 << (v-1));
        }
    }
    int lim = 1 << n;
    for(int mask=1;mask<lim;mask++)
    {
        if(__builtin_popcount(mask) < 2) continue;
        bool ok = 1;
        ll sum = 0;
        int common = (lim - 1) ^ mask;
        for(int i=0;i<n;i++)
        {
            if(mask & (1 << i))
            {
                sum += w[i+1];
                if(((adj_mask[i] | (1 << i)) & mask) != mask)
                {
                    ok = 0;
                    break;
                }
                common &= adj_mask[i];
            }
        }
        if(ok && __builtin_popcount(common) >= x)
        {
            ans = max(ans, sum);
        }
    }
    cout<<ans<<'\n';
}

void sub2()
{
    for(int i=1;i<=n;i++) sort(adj[i].begin(), adj[i].end());
    for(int u=1;u<=n;u++)
    {
        int k = adj[u].size();
        int adj_nb[15];
        memset(adj_nb, 0, sizeof(adj_nb));
        for(int i=0;i<k;i++)
        {
            adj_nb[i] |= (1 << i);
            for(int j=i+1;j<k;j++)
            {
                if(binary_search(adj[adj[u][i]].begin(), adj[adj[u][i]].end(), adj[u][j]))
                {
                    adj_nb[i] |= (1 << j);
                    adj_nb[j] |= (1 << i);
                }
            }
        }
        int lim = 1 << k;
        for(int mask=1;mask<lim;mask++)
        {
            bool ok = 1;
            ll sum = w[u];
            int common = (lim - 1) ^ mask;
            for(int i=0;i<k;i++)
            {
                if(mask & (1 << i))
                {
                    sum += w[adj[u][i]];
                    if((adj_nb[i] & mask) != mask)
                    {
                        ok = 0;
                        break;
                    }
                    common &= adj_nb[i];
                }
            }
            if(ok && __builtin_popcount(common) >= x)
            {
                ans = max(ans, sum);
            }
        }
    }
    cout<<ans<<'\n';
}

void sub34()
{
    queue<int> q;
    for(int i=1;i<=n;i++)
    {
        if(deg[i] <= 11)
        {
            q.push(i);
            vis[i] = 1;
        }
    }
    int idx = 0;
    while(!q.empty())
    {
        int u = q.front();
        q.pop();
        idx++;
        ord[idx] = u;
        pos[u] = idx;
        for(int v : adj[u])
        {
            if(!vis[v])
            {
                deg[v]--;
                if(deg[v] <= 11)
                {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
    }
    for(int i=1;i<=n;i++) sort(adj[i].begin(), adj[i].end());
    for(int step=1;step<=n;step++)
    {
        int u = ord[step];
        vector<int> R;
        for(int v : adj[u])
        {
            if(pos[v] > pos[u]) R.pb(v);
        }
        int k = R.size();
        if(k == 0) continue;
        int adj_R[15];
        memset(adj_R, 0, sizeof(adj_R));
        for(int i=0;i<k;i++)
        {
            adj_R[i] |= (1 << i);
            for(int j=i+1;j<k;j++)
            {
                if(binary_search(adj[R[i]].begin(), adj[R[i]].end(), R[j]))
                {
                    adj_R[i] |= (1 << j);
                    adj_R[j] |= (1 << i);
                }
            }
        }
        int lim = 1 << k;
        for(int mask=1;mask<lim;mask++)
        {
            bool ok = 1;
            ll sum = w[u];
            for(int i=0;i<k;i++)
            {
                if(mask & (1 << i))
                {
                    sum += w[R[i]];
                    if((adj_R[i] & mask) != mask)
                    {
                        ok = 0;
                        break;
                    }
                }
            }
            if(!ok) continue;
            if(x == 0)
            {
                ans = max(ans, sum);
                continue;
            }
            int ext = 0;
            for(int v : adj[u])
            {
                bool is_in = 0;
                bool all_conn = 1;
                for(int i=0;i<k;i++)
                {
                    if(mask & (1 << i))
                    {
                        if(v == R[i]) is_in = 1;
                        else if(!binary_search(adj[v].begin(), adj[v].end(), R[i]))
                        {
                            all_conn = 0;
                            break;
                        }
                    }
                }
                if(!is_in && all_conn)
                {
                    ext++;
                    if(ext >= x) break;
                }
            }
            if(ext >= x) ans = max(ans, sum);
            if(__builtin_popcount(mask) >= 2 && 1 >= x)
            {
                ans = max(ans, sum - w[u]);
            }
        }
    }
    cout<<ans<<'\n';
}

void solve()
{
    cin>>n>>m>>x;
    int max_deg = 0;
    for(int i=1;i<=n;i++) cin>>w[i];
    for(int i=1;i<=m;i++)
    {
        int u, v;
        cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
        deg[u]++;
        deg[v]++;
        max_deg = max({max_deg, deg[u], deg[v]});
    }
    if(n < 11) sub1();
    else if(max_deg <= 11 && x <= 1) sub2();
    else if(x <= 1) sub34();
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
    while(t--) solve();
}