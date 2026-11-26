#include<bits/stdc++.h>
#define ll long long
#define task "task"
using namespace std;


const int N = 2e5+20;
const int M = 16;
const ll INF = 1e18;


int n,k;
ll a[N];


bool kt(ll mid)
{
    int cnt = 1;
    ll sum = 0;
    for(int i=1;i<=n;i++)
    {
        if(mid<a[i]) return false;
        if(sum+a[i]>mid)
        {
            cnt++;
            sum = a[i];
        }else sum += a[i];
    }
    //cout<<sum<<' '<<mid<<' '<<cnt<<'\n';
    if(cnt<=k) return true;
    else return false;
}

void solve()
{
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>a[i];
    ll l=0;
    ll r=1e15;
    ll res=1e15;
    while(l<=r)
    {
        ll mid = l+(r-l)/2;
        if(kt(mid) == true)
        {
            res = mid;
            r = mid-1;
        }else l=mid+1;
    }
    cout<<res;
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