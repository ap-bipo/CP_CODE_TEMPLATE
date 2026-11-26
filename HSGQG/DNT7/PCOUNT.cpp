#include<bits/stdc++.h>
#define ll long long
#define task "PCOUNT"
using namespace std;

const ll MOD = 1e9+7;
const int N = 1e3+20;
ll dp[N][N];
int n,k;

void solve()
{
    memset(dp,0,sizeof(dp));
    cin>>n>>k;
    dp[1][0] = 1;
    for(int i=2;i<=n;i++)
    {
        for(int j=0;j<=i;j++)
        {
            dp[i][j] = dp[i-1][j]%MOD*(j+1)%MOD;
            if(j>0) dp[i][j] = (dp[i][j]%MOD+dp[i-1][j-1]%MOD*(i-j))%MOD;
        }
    }
    cout<<dp[n][k]%MOD;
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