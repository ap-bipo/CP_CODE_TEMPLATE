#include<bits/stdc++.h>
#define ll long long
#define task "MOBIUS"
using namespace std;

const ll MOD = 1e9+7;
const ll INV2 = (MOD + 1)/2;
ll n;

ll cal(ll l,ll r,ll div)
{
    ll cnt=(r-l+1)%MOD;
    ll sum_lr=(l+r)%MOD;
    ll sum_d=cnt%MOD*sum_lr%MOD * INV2 % MOD;
    return (sum_d%MOD*div%MOD)%MOD;

}

void solve()
{
    cin>>n;
    ll cur = 1;
    ll ans = 0;
    while(cur <= n)
    {
        ll op = n / cur;
        ll last_cur = n/op;
        ans = ans%MOD + cal(cur,last_cur,op%MOD)%MOD;
        ans %= MOD;
        cur = last_cur+1;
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