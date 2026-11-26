#include<bits/stdc++.h>
#define ll long long
#define task "LOGIC"
#define pb push_back
#define fi first
#define se second
using namespace std;

const int N = 1e5+5;
const int M = 2e5+5;
const int INF = 1e9+7;

int ql[N], qr[N];
int hu[M];
int hv[M];
int hx[M];
int n,m,k;
int ans[N];
int up[N];
int low[N];

void solve()
{
    cin>>n>>m>>k;
    for(int i=1;i<=m;i++)
    {
        cin>>ql[i]>>qr[i];
        ans[i]=-1;
    }
    for(int j=1;j<=k;j++) cin>>hu[j]>>hv[j]>>hx[j];
    for(int i=1;i<=n;i++)
    {
        up[i]=INF;
        low[i]=1;
    }

    for(int t=1;t<=k;t++)
    {
        for(int i=hu[t];i<=hv[t];i++) up[i] = min(up[i], hx[t]);
        for(int j=1;j<=t;j++)
        {
            int cnt=0, pos=-1;
            for(int i=hu[j];i<=hv[j];i++)
            {
                if(up[i] >= hx[j])
                {
                    //cout<<i<<' '<<j<<'\n';
                    cnt++;
                    pos=i;
                    if(cnt>1) break;
                }
            }
            if(cnt == 1) low[pos] = max(low[pos],hx[j]);
        }
        bool kt=true;
        for(int i=1;i<=m;i++)
        {
            if(ans[i] != -1) continue;
            kt=false;
            int mx_low=0, mx_up=0;
            for(int p=ql[i];p<=qr[i];p++)
            {
                mx_low = max(mx_low, low[p]);
                mx_up = max(mx_up, up[p]);
                // cout<<mx_low<<' '<<mx_up<<'\n';
            }
            if(mx_low == mx_up) ans[i] = t;
        }
        if(kt) break;
    }

    for(int i=1;i<=m;i++) cout << ans[i] << '\n';
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    if(fopen(task".inp", "r"))
    {
        freopen(task".inp", "r", stdin);
        freopen(task".out", "w", stdout);
    }
    int t = 1;
    while(t--) solve();
}