#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define task "ALIENPOINT2"
using namespace std;

const ll N = 1e5+20;
ll a[N];
ll d[N];
ll n,k;

pair<ll,ll> cmp(pair<ll,ll> x,pair<ll,ll> y)
{
    if(x.fi == y.fi)
    {
        if(x.se > y.se) return x;
        else return y;
    }  
    else
    {
        if(x.fi < y.fi) return x;
        else return y;
    }
}

pair<ll,ll> kt(ll lambda)
{
    pair<ll,ll> dp0,dp1,ndp0,ndp1;
    dp0 = {0,0};
    dp1 = {d[1]-lambda,1};
    for(ll i=2;i<n;i++)
    {
        ndp0 = cmp(dp0,dp1);
        ndp1 = {dp0.fi+d[i]-lambda,dp0.se+1};
        dp0 = ndp0;
        dp1 = ndp1;
    }
    return cmp(dp0,dp1);
}


void solve()
{
    cin>>n>>k;
    for(ll i=1;i<=n;i++) cin>>a[i];
    sort(a+1,a+1+n);
    for(ll i=1;i<n;i++) d[i] = a[i+1] - a[i];
    ll l=0;
    ll r=2e9+20;
    ll res = 0;
    //cout<<"CAC"<<'\n';
    while(l<=r)
    {
        ll mid = (l+r)>>1;
        if(kt(mid).se >= k)
        {
            res = mid;
            r=mid-1;
        }else l=mid+1;
    }
    cout<<kt(res).fi + res*k;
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
    solve();
}