#include <bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define task "TRADE"
using namespace std;

const int N = 1000005;
const ll INF = 1e18;

int n, k;
ll a[N];
pair<ll, int> calc(ll lambda)
{
    pair<ll, int> dp0 = {0, 0};       
    pair<ll, int> dp1 = {-INF, 0};    

    for (int i = 1; i <= n; i++)
    {
        pair<ll, int> next_dp0 = max(dp0, {dp1.fi + a[i] - lambda, dp1.se + 1});
        pair<ll, int> next_dp1 = max(dp1, {dp0.fi - a[i], dp0.se});
        dp0 = next_dp0;
        dp1 = next_dp1;
    }
    return dp0;
}

void solve()
{
    cin>>n>>k;
    ll max_a = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        max_a = max(max_a, a[i]);
    }
    pair<ll, int> base = calc(0);
    if (base.se <= k) {
        cout << base.fi << "\n";
        return;
    }

    ll l= 0, r= max_a;
    ll ans = 0;

    while (l<=r)
    {
        ll mid = (l+r)>>1;
        pair<ll, int> res = calc(mid);
        if (res.se >= k) {
            ans = res.fi + 1LL * k * mid;
            l= mid + 1;
        } else {
            r= mid - 1;
        }
    }

    cout << ans << "\n";
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    if (fopen(task".INP", "r")) {
        freopen(task".INP", "r", stdin);
        freopen(task".OUT", "w", stdout);
    }
    int t = 1;
    while (t--) solve();
    return 0;
}