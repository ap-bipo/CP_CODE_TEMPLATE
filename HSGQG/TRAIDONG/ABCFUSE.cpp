#include<bits/stdc++.h>
#define ll long long
#define task "ABCFUSE"
using namespace std;

const int N = 200005;
int a[N];
ll pre[N];
ll res[4];
ll pre_cnt[4][N];
ll cnt[N];
int n;

ll f(ll x)
{
    if(x<=2) return 0;
    return ((x%2==1 ? x+1 : x) - 2)/2;
}

void solve()
{
    cin>>n;
    pre[0] = 0;
    for(int i=1;i<=n;i++)
    {
        char c; cin>>c;
        a[i] = (c - 'A' + 1);
        pre[i] = pre[i-1] ^ a[i];
        for(int j=1;j<=3;j++) pre_cnt[j][i] = pre_cnt[j][i-1] + (a[i] == j); 
    }
    cnt[0]++;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=3;j++) res[j] += cnt[pre[i] ^ j];
        cnt[pre[i]]++;
        int l=1,r=i,ans=-1;
        while(l<=r)
        {
            int mid = l+(r-l)/2;
            if(pre_cnt[a[i]][r] - pre_cnt[a[i]][mid-1] == r-mid+1)
            {
                ans = mid;
                r = mid-1;
           }else l = mid+1;
        }
        if(ans==-1) continue;
       // cout<< i - ans + 1<<' '<<i<<' '<<ans<<' '<<f(i-ans+1)<<'\n';
        res[a[i]] -= f(i-ans+1);
        //cout<<i<<' '<<ans<<'\n';
    }
    for(int i=1;i<=3;i++) cout<<res[i]<<' ';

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