#include<bits/stdc++.h>
#define pb push_back
#define ll long long
#define task "TREASURE"
using namespace std;

const int N = 300205;
int n,q;
int t[N];
ll c[N];
int a[2*N];
int par[N];
int chainID[N];
int chainHead[N];
int sz[N];
int tout[N];
int tin[N];
int depth[N];
int num[N];
bool khobau[N];
vector<int> adj[N];
vector<int> min_adj[N];
int up = 0;
ll ans = 0;
int curChain = 1;

struct Dynamic
{
    struct Node
    {
        ll max_val=0;
        int left=0;
        int right=0;
    };
    Node tree[30000005]; 
    int num_nodes;
    int n;
    int roots[N];
    
    void init(int _n, int num_countries)
    {
        n = _n;
        num_nodes = 0;
        for(int i = 0; i <= num_countries; i++) roots[i] = 0;
    }
    
    int upd(int cur, int l, int r, int pos, ll val)
    {
        if(!cur)
        {
            cur = ++num_nodes;
            tree[cur].max_val = 0;
            tree[cur].left = 0;
            tree[cur].right = 0;
        }
        if(l==r)
        {
            tree[cur].max_val = val;
            return cur;
        }
        int m = l + (r - l) / 2;
        if (pos <= m)
        {
            int left_child = upd(tree[cur].left, l, m, pos, val);
            tree[cur].left = left_child;
        }else
        {
            int right_child = upd(tree[cur].right, m + 1, r, pos, val);
            tree[cur].right = right_child;
        }
        ll max_l = tree[cur].left ? tree[tree[cur].left].max_val : 0;
        ll max_r = tree[cur].right ? tree[tree[cur].right].max_val : 0;
        tree[cur].max_val = max(max_l, max_r);
        return cur;
    }

    void update(int country, int pos, ll val)
    {
        roots[country] = upd(roots[country], 1, n, pos, val);
    }

    ll get(int cur, int l, int r, int u, int v)
    {
        if (!cur||v<l||u>r) return 0;
        if (u <= l && r <= v) return tree[cur].max_val;
        int m = l+(r-l)/2;
        return max(get(tree[cur].left, l, m, u, v),get(tree[cur].right, m + 1, r, u, v));
    }

    ll query(int country, int u, int v)
    {
        if (u > v) return 0;
        return get(roots[country],1,n,u,v);
    }
} sptree;

void euler(int u,int p)
{
    tin[u] = ++up;
    sz[u] = 1;
    depth[u] = depth[p] + 1; 
    for(int v:adj[u])
    {
        if(v==p) continue;
        euler(v,u);
        sz[u] += sz[v];
        par[v] = u;
    }
    tout[u] = up;
}

void hld(int u,int p)
{
    if(chainHead[curChain] == 0) chainHead[curChain] = u;
    chainID[u] = curChain;
    int nxt = 0;
    for(int v:adj[u])
    {
        if(v==p) continue;
        if(nxt == 0 || sz[v] > sz[nxt]) nxt = v;
    }
    if(nxt != 0) hld(nxt,u);
    for(int v:adj[u])
    {
        if(v!=p && v!=nxt)
        {
            curChain++;
            hld(v,u);
        }
    }
}

int get_lca(int u,int v)
{
    while(chainID[u] != chainID[v])
    {
        if(depth[chainHead[chainID[u]]] < depth[chainHead[chainID[v]]]) swap(u,v);
        u = par[chainHead[chainID[u]]];
    }
    return (depth[u] < depth[v]) ? u : v;
}

ll get(int u,int v,int color)
{
    ll res = 0;
    while(chainID[u] != chainID[v])
    {
        if(depth[chainHead[chainID[u]]] < depth[chainHead[chainID[v]]]) swap(u,v);
        int z = chainHead[chainID[u]];
        res = max(res, sptree.query(color,tin[z],tin[u]));
        u = par[z];
    }
    if(depth[u] > depth[v]) swap(u,v);
    res = max(res,sptree.query(color,tin[u],tin[v]));
    return res;
}

bool cmp(int u,int v){return tin[u]<tin[v];}
bool in_sub(int u, int v){return tin[u] <= tin[v] && tout[v] <= tout[u];}

void dfs_virtual(int u, int color)
{
    num[u] = (khobau[u]==true) ? 1 : 0;
    for (int v : min_adj[u])
    {
        dfs_virtual(v, color);
        num[u] += num[v];
        ll max_c_on_path = get(u, v, color);
        ans = max(ans, max_c_on_path * num[v]);
    }
    if(t[u] == color) ans = max(ans, c[u] * num[u]);
}

void solve_query(int color,int k)
{
    ans = 0;
    stack<int> st;
    for(int i=1;i<=k;i++)
    {
        cin>>a[i];
        khobau[a[i]] = true;
    }
    a[++k] = 1;
    sort(a+1, a+1+k, cmp);
    k = unique(a+1, a+1+k) - a - 1;
    int ori_k = k;
    for(int i = 1; i < ori_k; i++)
    {
        a[++k] = get_lca(a[i], a[i+1]);
    }
    sort(a+1,a+1+k,cmp);
    k = unique(a+1,a+1+k)-a-1;
    st.push(a[1]);
    for(int i=2;i<=k;i++)
    {
        while(!in_sub(st.top(),a[i])) st.pop();
        min_adj[st.top()].pb(a[i]);
        st.push(a[i]);
    }
    dfs_virtual(1,color);
    cout<<ans<<'\n';
    for(int i=1;i<=k;i++)
    {
        int u = a[i];
        num[u] = 0;
        khobau[u] = false;
        min_adj[u].clear();
    }
}

void solve()
{
    cin>>n>>q;
    for(int u=2;u<=n;u++)
    {
        int v; cin>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    sptree.init(n,n);
    for(int i=1;i<=n;i++) cin>>t[i];
    for(int i=1;i<=n;i++) cin>>c[i];
    euler(1,0);
    hld(1,0);

    for(int i=1;i<=n;i++) sptree.update(t[i],tin[i],c[i]);

    while(q--)
    {
        int type; cin>>type;
        if(type==1)
        {
            int v,t_new;
            cin>>v>>t_new;
            sptree.update(t[v],tin[v],0);
            t[v] = t_new;
            sptree.update(t_new,tin[v],c[v]);
        }else
        {
            int color,k; cin>>color>>k;
            solve_query(color,k);
        }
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