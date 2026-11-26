#include<bits/stdc++.h>
#define ll long long
#define task "FINARY"
using namespace std;

const ll N = 1e5;

ll f[N];
ll n;

void solve()
{
    f[1] = 1;
    f[2] = 2;
    ll sum =0; 
    for(int i=3;i<=70;i++)
    {
        f[i] = f[i-1] + f[i-2];
        sum+=f[i];
    }
    cout<<sum;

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