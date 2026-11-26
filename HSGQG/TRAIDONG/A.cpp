#include<bits/stdc++.h>
#define ll long long
#define task "task"
using namespace std;


const int N = 1e4+20;
ll n,m;
int a[N],p[N];
ll pre[N];
void solve()
{
    cin>>n>>m;
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<m;i++) cin>>p[i];
    ll ans = 0;
    for(int d=0;d<m;d++)
    {
        ll sum = 0;
        pre[0] = 0;
        for(int i=1;i<=n;i++) pre[i] = pre[i-1] + (a[i-1]==p[(i+d-1)%m] ? 1 : 0);
        for(int i=1;i<=n;i++) if(i>=m) ans = max(ans, pre[i] - pre[i-m]);
    }
    cout<<m-ans;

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