#include<bits/stdc++.h>
#define ll long long
#define task "Q"
#define pb push_back
using namespace std;


int n,m,k;

bool don_dieu(vector<ll> &v)
{
    for(int i=2;i<=m;i++) if(v[i] < v[i-1]) return true;
    return false;
}

vector<ll> pre;


void solve()
{  
    cin>>n>>m>>k;
    vector<vector<ll>> a(n+2,vector<ll>(m+2,0));
    for(int i=1;i<=n;i++) for(int j=1;j<=m;j++) cin>>a[i][j];
    for(int i=1;i<=n;i++)
    {
        if(don_dieu(a[i]) == false) for(ll x : a[i]) pre.pb(x);
    }
    
    for(int i = 1;i < (int)pre.size(); i++) pre[i] += pre[i-1];
    for(int i = 0; i < (int)pre.size(); i++)
    {
        pre[i] =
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