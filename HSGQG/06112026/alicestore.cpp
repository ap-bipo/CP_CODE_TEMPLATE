#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define pb push_back
#define task "alicestore"
using namespace std;

const int N = 250200;
long long a[N], b[N];
int n;
vector<int> v;
priority_queue<pair<ll,int>> pq;
void solve()
{
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=n;i++) cin>>b[i];
    ll cur=0;

    for(int i=1;i<=n;i++)
    {
        cur += a[i];
        if(cur>=b[i])
        {
            cur-=b[i];
            pq.push({b[i], i});
        } 
        else if(!pq.empty() && pq.top().fi>b[i])
        {
            cur += pq.top().fi; 
            pq.pop();
            cur -= b[i];
            pq.push({b[i], i});
        }
    }
    cout<<(int)pq.size()<<'\n';
    while(!pq.empty())
    {
        v.pb(pq.top().se);
        pq.pop();
    }
    sort(v.begin(),v.end());
    for(int x:v) cout<<x<<' ';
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
    return 0;
}