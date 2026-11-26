#include<bits/stdc++.h>
#define ll long long
#define in insert
#define pb push_back
#define task "BROADGAME"
using namespace std;


const int N = 20002;
int mobi[N];
int pref[N];

void sang()
{
    mobi[1] = 1;
    for(int i=1;i<N;i++)
    {
        for(int j=2*i; j<N; j+=i)
        {
            mobi[j] -= mobi[i];
        }
    }
    for(int i=1;i<N;i++) pref[i] = pref[i-1] + mobi[i];
}

int conv(int n,int m)
{
    if(n>m) swap(n,m);
    int ans = 0;
    int cur = 1;
    while(cur<=n)
    {
        int last_n_cur = n/(int)(n/cur);
        int last_m_cur = m/(int)(m/cur);
        int left = cur;
        int right = min(last_n_cur,last_m_cur);
        ans += (n/cur) * (m/cur) * (pref[right] - pref[left-1]);
        cur = right+1;
    }
    return ans;
}

void solve()
{
    int k; cin>>k;
    int ans = 0;
    for(int i=1;i<=k;i++)
    {
        int n,m; cin>>n>>m;
        ans ^= conv(n,m);
    }
    if(ans==0) cout<<"NO\n";
    else cout<<"YES\n";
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
    int t=3;
    sang();
    while(t--) solve();
}