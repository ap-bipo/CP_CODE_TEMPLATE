#include<bits/stdc++.h>
#define ll long long
#define task "MOBIUS"
using namespace std;

const int N = 1e6+20;

int mb[N];
ll cnt[N];
ll f[N];


void sang()
{
    mb[1] = 1;
    for(int i=1;i<N;i++)
    {
        for(int j = 2*i; j<N; j+=i) mb[j] -= mb[i];
    }
}

void solve()
{
    int n; cin>>n;
    for(int i=1;i<=n;i++)
    {
        int x; cin>>x;
        cnt[x]++;
    }
    for(int i=1;i<N;i++)
    {
        for(int j=i;j<N;j+=i) f[i] += cnt[j];
    }
    for(int i=1;i<N;i++) f[i] = (f[i] * (f[i]-1))/2;
    ll ans = 0;
    for(int i=1;i<N;i++) ans += mb[i] * f[i];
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
    sang();
    int t=1;
    while(t--) solve();
}