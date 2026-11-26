#include<bits/stdc++.h>
#define ll long long
#define task "BERNUM"
#define pb push_back
using namespace std;

const int N = 2005;


struct edge
{
    int u;
    ll dis;
};
bool operator>(edge a,edge b) {return a.dis > b.dis;}

int n;
ll MOD;
ll k;
ll a[N];
ll res[N];
ll ans = 1e9;

vector<edge> adj[N];

void solve()
{
    cin>>n>>k;
    MOD = 1e9;
    for(int i=1;i<=n;i++) 
    {
        cin>>a[i];
        MOD = min(MOD,a[i]);
    }
    for(int i=0;i<MOD;i++)
    {
        res[i] = 1e9;
        for(int j=1;j<=n;j++) adj[i].pb({(i+a[j])%MOD, a[j]});
    }
    priority_queue<edge,vector<edge>,greater<edge>> pq;
    res[0] = 0;
    pq.push({0,0});
    while(!pq.empty()) 
    {
        edge u = pq.top();
        pq.pop();
        for(edge v : adj[u.u])
        {
            if(res[v.u] > v.dis + u.dis)
            {
                //cout<<v.u<<' '<<v.dis+u.dis<<'\n';
                res[v.u] = v.dis + u.dis;
                pq.push({v.u,res[v.u]});
            }
        }
    }
    for(int i=0;i<MOD;i++)
    {
        if(res[i] >= k) ans = min(ans,res[i]);
        else ans = min(ans, res[i] + ((k - res[i] + MOD - 1) / MOD) * MOD);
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