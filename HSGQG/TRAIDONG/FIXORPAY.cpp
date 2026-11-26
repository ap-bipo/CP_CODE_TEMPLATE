#include<bits/stdc++.h>
#define ll long long
#define task "FIXORPAY"
#define fi first
#define se second
using namespace std;


const int N = 1003;
const int M = 1e5+20;

struct may
{
    ll t,w,r;
} a[N];

bool operator<(const may& x,const may& y){return (x.t*y.w < x.w*y.t);}
int n;
ll dp[2][M];

void solve()
{  
    dp[0][0] = 0;
    for(int i=1;i<M;i++) dp[0][i] = 0;
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i].t>>a[i].w>>a[i].r;
    sort(a+1,a+1+n);
    for(int i=1;i<=n;i++)
    {
        for(int j=0;j<M;j++) dp[(i&1)][j] = 1e18;
        for(int j=0;j<M;j++)
        {
            dp[i&1][j] = min(dp[(i-1)&1][j] + a[i].r, dp[i&1][j]);
            if(j >= a[i].t) dp[i&1][j] = min(dp[(i-1)&1][j-a[i].t] + a[i].w*j, dp[i&1][j]);
        }
    }
    ll ans = 1e18;
    for(int i=0;i<M;i++) ans = min(ans, dp[(n&1)][i]);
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