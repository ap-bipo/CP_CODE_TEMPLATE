#include<bits/stdc++.h>
#define ll long long
#define task "DATE"
#define pb push_back
#define fi first
#define se second
using namespace std;

const int N = 2e5+5;
const int M = 4e5+5;
const int LOG = 19;

int n, q;
int a[N];
vector<int> adj[N];
struct query
{   
    int k;
    int id;
    int type;
};
vector<query> v[N];

pair<int,int> res[M];
int qx[M];
int qy[M];
int mp[N];

int par_node[LOG][N];
ll par_sum[LOG][N];
int high[N];

int euler[N*2];
int pos[N];
int lg2[N*2];
int st[LOG+1][N*2];
int up=0;

ll calc(ll len)
{
    if(len <= 0) return 0;
    return len*(len+1)/2;
}

void dfs(int u, int p)
{
    euler[++up]=u;
    pos[u]=up;
    int old=mp[a[u]];
    par_node[0][u]=old;
    if(old!=-1) par_sum[0][u]=calc(high[u]-high[old]-1);
    else par_sum[0][u]=0;
    mp[a[u]] = u;
    for(query x : v[u])
    {
        if(mp[x.k]!=-1)
        {
            if(x.type==0) res[x.id].fi = mp[x.k];
            else res[x.id].se = mp[x.k];
        }
    }
    // cout<<u<<'\n';
    for(int nxt : adj[u])
    {
        // cout<<nxt<<' ';
        if(nxt==p) continue;
        high[nxt]=high[u]+1;
        dfs(nxt,u);
        euler[++up]=u;
    }
    // cout<<'\n';
    mp[a[u]] = old;
}

void build_lca()
{
    lg2[1]=0;
    for(int i=2;i<=up;i++) lg2[i]=lg2[i>>1]+1;
    for(int i=1;i<=up;i++) st[0][i]=euler[i];
    for(int j=1;j<=lg2[up];j++)
    {
        for(int i=1;i+(1<<j)-1<=up;i++)
        {
            int u = st[j-1][i];
            int w = st[j-1][i+(1<<(j-1))];
            st[j][i] = (high[u]<high[w] ? u : w);
        }
    }
}

int get_lca(int u, int v)
{
    int l=pos[u];
    int r=pos[v];
    if(l>r) swap(l,r);
    int k=lg2[r-l+1];
    int x=st[k][l];
    int y=st[k][r-(1<<k)+1];
    return (high[x]<high[y] ? x : y);
}

ll query(int u, int v, int id)
{
    int parent=get_lca(u, v);
    int dis=high[u]+high[v]-2*high[parent];
    ll ans=calc(dis+1);
    int col_u=res[id].fi;
    int col_v=res[id].se;
    bool ok_u=(col_u!=-1 && high[col_u]>=high[parent]);
    bool ok_v=(col_v!=-1 && high[col_v]>=high[parent]);
    if(ok_u==false && ok_v==false) return 0;
    ll tmp=0;
    if(ok_u)
    {
        tmp += calc(high[u] - high[col_u]);
        for(int i=LOG-1;i>=0;i--)
        {
            int nxt_col= par_node[i][col_u];
            if(nxt_col==-1) continue;
            if(high[nxt_col]>=high[parent])
            {
                tmp += par_sum[i][col_u];
                col_u = nxt_col;
            }
        }
    }
    if(ok_v==true)
    {
        tmp += calc(high[v] -high[col_v]);
        for(int i=LOG-1;i>=0;i--)
        {
            int nxt_col=par_node[i][col_v];
            if(nxt_col==-1) continue;
            if(high[nxt_col]>=high[parent])
            {
                tmp+=par_sum[i][col_v];
                col_v=nxt_col;
            }
        }
    }

    if(ok_u==true && ok_v==true)
    {
        if(col_u!=parent || col_v!=parent) tmp += calc((high[col_u]-high[parent])+(high[col_v]-high[parent])-1);
    }
    else if(ok_u==true) tmp += calc((high[col_u]-high[parent])+(high[v]-high[parent]));
    else tmp += calc((high[u]-high[parent])+(high[col_v]-high[parent]));
    return ans-tmp;
}

void solve()
{
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=2;i<=n;i++)
    {
        int x; cin>>x;
        adj[x].pb(i);
        adj[i].pb(x);
    }
    for(int i = 1; i <= q; i++) 
    {
        int x,y,k; cin>>x>>y>>k;
        qx[i]=x;
        qy[i]=y;
        
        v[x].pb({k,i,0});
        v[y].pb({k,i,1});
    }
    // cout<<"CAC\n";
    high[1] = 0;
    dfs(1, 0);
    build_lca();
    // for(int i=0;i<=n;i++) cout<<par[i][0]<<'\n';
    for(int j=1;j<LOG;j++)
    {
        for(int i=1;i<=n;i++)
        {
            int mid=par_node[j-1][i];
            if(mid!=-1)
            {
                par_node[j][i]=par_node[j-1][mid];
                par_sum[j][i]=par_sum[j-1][i] + par_sum[j-1][mid];
            }
        }
    }
    // cout<<"_____\n";
    for(int i=1;i<=q;i++) cout<<query(qx[i],qy[i],i)<<'\n';
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    if(fopen(task".inp", "r"))
    {
        freopen(task".inp", "r", stdin);
        freopen(task".out", "w", stdout);
    }
    int t=1;
    memset(res,-1,sizeof(res));
    memset(mp,-1,sizeof(mp));
    memset(par_node,-1,sizeof(par_node));
    while(t--) solve();
}