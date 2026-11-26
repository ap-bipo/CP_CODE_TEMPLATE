#include<bits/stdc++.h>
#define ll long long
#define task "M"
#define pb push_back
#define fi first
#define se second
using namespace std;

const int N = 200005;

int n,k;
int a[N];
int c[3][N];
vector<int> line[2*N+5];
deque<int> dq[2*N+5];


struct segment
{
    vector<ll> st;
    segment(int _sz) : st(4*_sz+5,1e18){}
    void reset_tree(int id,int l,int r)
    {
        if(l==r)
        {
            st[id] = 1e18;
            return ;
        }
        int mid=(l+r)>>1;
        reset_tree(id*2,l,mid);
        reset_tree(id*2+1,mid+1,r);
        st[id]=min(st[id*2],st[id*2+1]);
    }
    void upd(int id,int l,int r,int i,ll x)
    {
        if(r<i || i<l) return ;
        if(l==r)
        {
            st[id] = x;
            return ;
        }
        int mid=(l+r)>>1;
        upd(id*2,l,mid,i,x);
        upd(id*2+1,mid+1,r,i,x);
        st[id] = min(st[id*2],st[id*2+1]);
    }
    ll get(int id,int l,int r,int u,int v)
    {
        if(r<u || v<l) return 1e18;
        if(u<=l&&r<=v) return st[id];
        int mid =(l+r)>>1;
        return min(get(id*2,l,mid,u,v),get(id*2+1,mid+1,r,u,v));
    }   
} p(2*N);

ll f(int mx_color,int fi_color,int se_color)
{
    int base = n+1;
    int lim = 2*n+1;
    ll ans=0;
    p.reset_tree(1,1,lim);
    c[fi_color][0] = 0;
    c[se_color][0] = 0;
    for(int i=1;i<=n;i++)
    {
        c[fi_color][i] = c[fi_color][i-1];
        c[se_color][i] = c[se_color][i-1];
        if(a[i] == mx_color)
        {
            c[fi_color][i]++;
            c[se_color][i]++;
        }else if(a[i] == fi_color) c[fi_color][i]--;
        else c[se_color][i]--;
    }
    for(int i=0;i<=n;i++) line[c[fi_color][i]+base].pb(i);
    for(int x=1;x<=lim;x++)
    {
        for(int i:line[x])
        {
            int y = c[se_color][i] + base;
            // tai tung do y neu co gia tri >=i -> ko toi uu
            while(!dq[y].empty() && dq[y].back() >=i) dq[y].pop_back();
            dq[y].pb(i);
            if(dq[y].size()==1) p.upd(1,1,lim,y,dq[y].front());
        }
        for (int r : line[x])
        {
            int y=c[se_color][r]+base;
            ll pre_l=p.get(1,1,lim,max(1,y-k),y);
            if (pre_l!=1e18) ans=max(ans,(ll)r-pre_l);
        }
        int old_x = x-k;
        if(old_x >= 1)
        {
            for(int i:line[old_x])
            {
                int y = c[se_color][i]+base;
                if (dq[y].empty()==false && dq[y].front()==i)
                {
                    dq[y].pop_front();
                    if(dq[y].empty()) p.upd(1,1,lim,y,1e18);
                    else p.upd(1,1,lim,y,dq[y].front());
                }
            }
        }
    }
    for(int i=1;i<=lim;i++) line[i].clear();
    return ans;
}

void solve()
{
    cin>>n>>k;
    for(int i=1;i<=n;i++) 
    {
        cin>>a[i];
        a[i]--;
    }
    cout<<max({f(0,1,2),f(1,0,2),f(2,0,1)});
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