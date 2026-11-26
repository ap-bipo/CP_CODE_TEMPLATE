#include<bits/stdc++.h>
#define ll long long
#define task "PAIRCLEAR"
#define fi first
#define se second
using namespace std;

const ll INF = 1e18;
const int N = 2e5+20;

struct segment
{
    vector<pair<ll,ll>> st;
    segment(int _sz) : st(4*_sz+5,{INF,-INF}){}
    void upd(int id,int l,int r,int i,ll x)
    {
        if(r<i || l>i) return ;
        if(l==r)
        {
            st[id] = {x,x};
            return ;
        }
        int mid = l+(r-l)/2;
        if(i<=mid) upd(id*2,l,mid,i,x);
        else upd(id*2+1,mid+1,r,i,x);
        st[id].fi = min(st[id*2].fi,st[id*2+1].fi);
        st[id].se = max(st[id*2].se,st[id*2+1].se);
    }
    ll get_min(int id,int l,int r,int u,int v)
    {
        if(r<u || v<l) return INF;
        if(u<=l&&r<=v) return st[id].fi;
        int mid = l+(r-l)/2;
        return min(get_min(id*2,l,mid,u,v),get_min(id*2+1,mid+1,r,u,v));
    }
    ll get_max(int id,int l,int r,int u,int v)
    {
        if(r<u || v<l) return -INF;
        if(u<=l&&r<=v) return st[id].se;
        int mid = l+(r-l)/2;
        return max(get_max(id*2,l,mid,u,v),get_max(id*2+1,mid+1,r,u,v));
    }
} st1(N),st2(N);
int n,q;
ll a[N];
ll pre[N];
ll S[N];


void solve()
{  
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    ll w = 1; 
    pre[0] = 0;
    S[0] = 0;
    for(int i=1;i<=n;i++)
    {
        pre[i] = pre[i-1] + a[i];
        S[i] = S[i-1] + w*a[i];
        if(i%2==1) st1.upd(1,1,n,i,S[i]);
        else st2.upd(1,1,n,i,S[i]);
        w*=(-1);
    }
    while(q--)
    {
        int l,r; cin>>l>>r;
        ll ans = (pre[r] - pre[l-1])/2;
        if(l==r && a[l]==0)
        {
            cout<<(a[l]==0?0:-1)<<'\n';
            continue;
        }
        if(st2.get_max(1,1,n,l,r-1) - S[l-1] <= 0 && st1.get_min(1,1,n,l,r-1) - S[l-1] >= 0 && S[r] - S[l-1] == 0) cout<<ans<<'\n';
        else cout<<-1<<'\n';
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