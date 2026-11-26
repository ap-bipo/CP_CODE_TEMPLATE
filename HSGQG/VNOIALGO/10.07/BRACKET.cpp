#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define task "BRACKET"
using namespace std;

const int N = 2e3 + 20;
const int MOD = 998244353;

int n;
string s;
ll dp[N];

void solve()
{
    cin>>n>>s;
    dp[0]=1;
    int tmp=0;
    for(char c : s)
    {
        if(c=='(')
        {
            for(int i=tmp;i>=0;i--)
            {
                dp[i+1]+=dp[i];
                if(dp[i+1] >= MOD) dp[i+1]-=MOD;
            }
            tmp++;
        }
        else
        {
            for(int i=1;i<=tmp;i++) dp[i-1] = (dp[i-1]+1LL*i*dp[i])%MOD;
        }
    }
    cout<<dp[0]<<'\n';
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
    int t=1;
    while(t--) solve();
}