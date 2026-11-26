#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define task "task"
using namespace std;

const int N = 1e6+20;
const ll INF = 1e15;
int n,k,l;
ll a[N];
char c[N];

ll ans = 1e18;

pair<ll,int> operator+(const pair<ll,int>& a,const pair<ll,int>& b){return {a.fi+b.fi,a.se+b.se};}
pair<ll,int> operator+(const pair<ll,int>& a,const ll& x) {return {a.fi+x,a.se};}
pair<ll,int> f(ll lambda)
{
    
    pair<ll,int> dp[n+5];
    dp[0] = {0,0};
    pair<ll,int> delta = {lambda,1};
    for(int i=1;i<=n;i++)  dp[i] = min(dp[max(i-l,0)]+delta, dp[i-1]+a[i]);
    return dp[n];
}

ll get_dp(char c_left, char c_right)
{
    for(int i=1;i<=n;i++) a[i] = (c[i]>=c_left && c[i]<=c_right)?1:0;
    ll l=0;
    ll r=1e12;
    ll res = l;
    while(l<=r)
    {
        ll mid = l+(r-l)/2;
        if(f(mid).se <= k)
        {
            res = mid;
            r = mid-1;
        }else l = mid + 1;
    }
    pair<ll,int> ans = f(res);
    return ans.fi - k * res;
}

void solve()
{
    cin>>n>>k>>l;
    for(int i=1;i<=n;i++) cin>>c[i];
    cout<<min(get_dp('A','Z'),get_dp('a','z'));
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