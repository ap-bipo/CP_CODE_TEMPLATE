#include<bits/stdc++.h>
#define ll long long
#define task "EXAMPREP"
#define fi first
#define se second
using namespace std;

const int N = 2e5+20;

pair<ll,ll> a[N];

bool cmp(const pair<ll,ll> a,const pair<ll,ll>& b)
{
    if(a.se == b.se) return a.fi < b.fi;
    return a.se < b.se;
}

priority_queue<ll> pq;

void solve()
{
    int n; cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i].fi>>a[i].se;
    sort(a+1,a+1+n,cmp);
    ll sum = 0;
    for(int i=1;i<=n;i++)
    {
        sum += a[i].fi;   
        pq.push(a[i].fi);
        while(sum > a[i].se) 
        {
            sum -= pq.top();
            pq.pop();
        }
    }
    cout<<(int)pq.size()<<' '<<sum;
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