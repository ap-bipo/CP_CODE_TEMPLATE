#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define task "alicematch"
#define se second
using namespace std;

const int N = 2e5+20;
const ll INF = 1e15;

struct edge
{
    int v;
    ll w;
};

pair<ll,int> cong(pair<ll,int> a,pair<ll,int> b) {return {a.fi+b.fi,a.se+b.se};}

vector<edge> adj[N];
pair<ll,int> dp[N][2];
int n,k;

void dfs(int u,int p,ll lambda)
{
    pair<ll,int> ndp0,ndp1_1,ndp1_2;
    dp[u][0] = {0,0};
    dp[u][1] = {-INF,0};
    for(edge x:adj[u])
    {
        int v = x.v;
        ll w = x.w;
        if(v==p) continue;
        dfs(v,u,lambda);
        ndp0 = cong(dp[u][0],max(dp[v][0],dp[v][1]));
        ndp1_1 = cong(dp[u][1],max(dp[v][0],dp[v][1]));
        ndp1_2 = cong(dp[u][0],cong(dp[v][0],{w-lambda,1}));
        dp[u][0] = ndp0;
        dp[u][1] = max(ndp1_1,ndp1_2);
    }
}


void solve()
{
    cin>>n>>k;
    for(int i=1;i<n;i++)
    {
        ll w;
        int u,v; cin>>u>>v>>w;
        adj[u].pb({v,w});
        adj[v].pb({u,w});
    }
    ll l=-INF+20;
    ll r=INF+20;
    ll ans = l;
    while(l<=r)
    {
        int mid= l + (r-l)/2;
        dfs(1,0,mid);
        pair<ll,int> res = max(dp[1][0],dp[1][1]);
        if(res.se>=k)
        {
            ans = res.fi+mid*k;
            l = mid+1;
        }else r = mid-1 ;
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
    int t=1;
    while(t--) solve();
}