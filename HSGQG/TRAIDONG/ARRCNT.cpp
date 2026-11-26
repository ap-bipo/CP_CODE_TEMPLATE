#include<bits/stdc++.h>
#define ll long long
#define task "ARRCNT"
#define fi first
#define se second
using namespace std;

const int N = 1e6+20;
const ll MOD = 1e6+3;

int n;
ll a[N];
ll fact[N], invFact[N], pw3[N];
vector<int> pos;

ll mu(ll a, ll b)
{
    ll res = 1;
    a %= MOD;
    while(b > 0)
    {
        if(b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

void init(int maxn)
{
    fact[0] = pw3[0] = 1;
    for(int i=1;i<=maxn;i++)
    {
        fact[i] = fact[i-1] * i % MOD;
        pw3[i] = pw3[i-1] * 3 % MOD;
    }
    invFact[maxn] = mu(fact[maxn], MOD - 2);
    for(int i=maxn;i>=1;i--)
    {
        invFact[i-1] = invFact[i] * i % MOD;
    }
}

ll W(int k, ll delta)
{
    ll d = abs(delta);
    if(d > k) return 0;
    ll ans = 0;
    int start_z = (k - d) & 1;
    for(int z=start_z;z<=k-d;z+=2)
    {
        int u = (k - z + delta) / 2;
        int v = (k - z - delta) / 2;
        ll ways = fact[k] * invFact[u] % MOD * invFact[v] % MOD * invFact[z] % MOD;
        ans += ways;
        if(ans >= MOD) ans -= MOD;
    }
    return ans;
}

void sub1()
{
    ll mn = 1e18, mx = -1e18;
    for(int idx : pos)
    {
        mn = min(mn, a[idx]);
        mx = max(mx, a[idx]);
    }
    if(mx - mn > n)
    {
        cout<<0;
        return;
    }
    if(mn > n)
    {
        ll shift = mn - n;
        for(int idx : pos) a[idx] -= shift;
    }

    int maxv = 2 * n;
    vector<ll> dp(maxv + 2, 0), ndp(maxv + 2, 0);

    if(a[1] > 0) dp[a[1]] = 1;
    else for(int v=1;v<=maxv;v++) dp[v] = 1;

    for(int i=2;i<=n;i++)
    {
        fill(ndp.begin(), ndp.end(), 0);
        if(a[i] > 0)
        {
            int v = a[i];
            ndp[v] = (dp[v-1] + dp[v] + dp[v+1]) % MOD;
        }
        else
        {
            for(int v=1;v<=maxv;v++) ndp[v] = (dp[v-1] + dp[v] + dp[v+1]) % MOD;
        }
        dp = ndp;
    }

    ll ans = 0;
    for(int v=1;v<=maxv;v++)
    {
        ans += dp[v];
        if(ans >= MOD) ans -= MOD;
    }
    cout<<ans;
}

void sub2()
{
    init(n);
    ll ans = 1;
    ans = ans * pw3[pos[0] - 1] % MOD;
    for(int i=0;i+1<(int)pos.size();i++)
    {
        int l = pos[i], r = pos[i+1];
        ans = ans * W(r - l, a[r] - a[l]) % MOD;
    }
    ans = ans * pw3[n - pos.back()] % MOD;
    cout<<ans;
}

void solve()
{
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        if(a[i] > 0) pos.push_back(i);
    }

    if(n <= 1000)
    {
        sub1();
        return;
    }

    bool ok_sub2 = true;
    for(int idx : pos)
    {
        if(a[idx] < n)
        {
            ok_sub2 = false;
            break;
        }
    }
    if(ok_sub2)
    {
        sub2();
        return;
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