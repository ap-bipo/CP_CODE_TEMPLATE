#include<bits/stdc++.h>
#define ll long long
#define task "PARTY"
#define pb push_back
#define fi first
#define se second
using namespace std;

const int N = 3e5+5;
ll n, m;
int k;
int T[N];
ll V[N];

void solve()
{
    cin>>n>>m>>k;
    for(int i=1;i<=k;i++) cin>>T[i]>>V[i];

    for(int i=1;i<=k;i++)
    {
        vector<pair<ll,ll>> v;
        if(T[i] == 1)
        {
            ll S = V[i];
            if(S<=n+m)
            {
                ll min_a=max(0LL,S-m);
                ll max_a=min(n,S);
                if(min_a <= max_a)
                {
                    v.pb({max_a,S-max_a});
                    if(min_a!=max_a) v.pb({min_a,S-min_a});
                }
            }
        }
        else
        {
            ll D=V[i];
            if(D<=n)
            {
                ll max_a = min(n,m+D);
                if(D<=max_a) v.pb({max_a, max_a-D});
            }
            if(D>0&&D<=m)
            {
                ll max_b = min(m,n+D);
                if(D<=max_b) v.pb({max_b-D, max_b});
            }
        }

        if(v.empty())
        {
            cout<<i-1<<(i==k ? "":" ");
            continue;
        }
        int ans=i;
        for(int j=i+1;j<=k;j++)
        {
            vector<pair<ll, ll>> nxt_v;
            if(T[j] == 1)
            {
                ll S=V[j];
                ll best_a=-1;
                ll low_a=n+1;
                for(pair<ll,ll> &p : v)
                {
                    if(p.fi + p.se < S) continue;
                    ll hi = min(p.fi, S);
                    ll lo = max(0LL,S-p.se);
                    if(lo<=hi)
                    {
                        best_a = max(best_a, hi);
                        low_a = min(low_a, lo);
                    }
                }
                if(best_a != -1)
                {
                    nxt_v.pb({best_a, S - best_a});
                    if(low_a != best_a) nxt_v.pb({low_a, S - low_a});
                }
            }
            else
            {
                ll D = V[j];
                ll best_a1 = -1;
                for(pair<ll,ll> &p : v)
                {
                    ll a=min(p.fi, p.se + D);
                    ll b=a-D;
                    if(b>=0 && b<=p.se) best_a1 = max(best_a1, a);
                }
                if(best_a1 != -1) nxt_v.pb({best_a1, best_a1 - D});
                if(D > 0)
                {
                    ll best_a2 = -1;
                    for(pair<ll,ll> &p : v)
                    {
                        ll b=min(p.se, p.fi + D);
                        ll a=b-D;
                        if(a>=0&&a<=p.fi) best_a2 = max(best_a2, a);
                    }
                    if(best_a2 != -1) nxt_v.pb({best_a2, best_a2+D});
                }
            }
            if(nxt_v.empty()) break;
            ans=j;
            v=nxt_v;
        }
        cout<<ans<<(i==k ? "":" ");
    }
    cout<<'\n';
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    if(fopen(task".inp", "r"))
    {
        freopen(task".inp", "r", stdin);
        freopen(task".out", "w", stdout);
    }
    int t = 1;
    while(t--) solve();
}