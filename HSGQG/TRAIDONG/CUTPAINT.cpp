#include<bits/stdc++.h>
#define ll long long
#define task "CUTPAINT"
using namespace std;

const int N = 1e5+20;
const ll INF = 1e18;

struct job
{
    int a,b,r,id;
} a[N];
int n;
ll dp[2][N];

struct cmp
{
    bool operator()(const job& a,const job& b) const
    {
        if(a.id == b.id)
        {
            if(a.id == 1) return a.a < b.a;
            else return a.b > b.b;
        }
        return a.id < b.id;
    }
};

void solve()
{
    cin>>n;
    for(int i=0;i<n;i++) 
    {
        cin>>a[i].a>>a[i].b>>a[i].r;
        if(a[i].a <= a[i].b) a[i].id = 1;
        else a[i].id = 2;
    }
    sort(a,a+n,cmp());
    //for(int i=0;i<n;i++) cout<<a[i].a<<' '<<a[i].b<<' '<<a[i].r<<' '<<a[i].id<<'\n';
    dp[0][0] = 0;
    for(int t=1;t<N;t++) dp[0][t] = INF;
    for(int i=0;i<n;i++)
    {
        for(int t=0;t<N;t++) dp[(i+1)&1][t] = INF;
        for(int t=0;t<N;t++)
        {
            if(dp[i&1][t] == INF) continue;
            dp[(i+1)&1][t] = min(dp[(i+1)&1][t], dp[i&1][t] + a[i].r);
            int n_t = max(0,t-a[i].a) + a[i].b;
            dp[(i+1)&1][n_t] = min(dp[(i+1)&1][n_t], dp[i&1][t] + a[i].a);
        }
    }

    ll ans = INF;
    for(int t=0;t<N;t++) ans = min(ans,dp[(n)&1][t] + t);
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