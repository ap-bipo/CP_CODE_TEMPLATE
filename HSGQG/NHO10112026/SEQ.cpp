#include<bits/stdc++.h>
#define pb push_back
#define ll long long
#define task "SEQ"
using namespace std;

const int N = 300205;

int a[N];
int mp[N];
int n,k;
vector<int> v;


void solve()
{
    cin>>n>>k;
    for(int i=0;i<n;i++) 
    {
        cin>>a[i];
        v.pb(a[i]);
    }
    sort(v.begin(),v.end());
    v.erase(unique(v.begin(),v.end()),v.end());
    for(int i=0;i<n;i++) a[i] = lower_bound(v.begin(),v.end(),a[i]) -  v.begin();
    int tmp = 0;
    int l = 0;
    int ans = 0;
    for(int r=0;r<n;r++)
    {
        mp[a[r]]++;
        tmp = max(tmp,mp[a[r]]); 
        if((r-l+1) - tmp > k)
        {
            mp[a[l]]--;
            l++;
        }else ans = max(ans,r-l+1);
    }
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
    int t=1;
    while(t--) solve();
}