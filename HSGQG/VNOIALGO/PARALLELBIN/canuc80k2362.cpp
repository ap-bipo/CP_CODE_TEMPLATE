#include<bits/stdc++.h>
#define ll long long
#define task "task"
#define fi first
#define se second
#define pb push_back
using namespace std;

const int N = 2e5+20;
int a[N];
int n,q;

struct MST
{
    vector<vector<int>> st;
    void build(int id,int l,int r)
    {
        if(l==r)
        {
            st[id].pb(a[l]);
            return ;
        }
        int mid = l+(r-l)/2;
        build(id*2,l,mid);
        build(id*2+1,mid+1,r);
        merge(st[id*2].begin(),st[id*2].end(),st[id*2+1].begin(),st[id*2+1].end(),back_inserter(st[id]));
    }
    int get(int id, int l, int r, int u, int v, int k)
    {
        if(v<l||r<u) return 0;
        if(u<=l&&r<=v)
        {
            return st[id].end()-upper_bound(st[id].begin(),st[id].end(), k);
        }
        int mid = l+(r-l)/2;
        return get(id*2,l,mid,u,v,k) + get(id*2+1,mid+1,r,u,v,k);
    }
} tree;


void solve()
{
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    tree.build(1,1,n);
    while(q--)
    {
        int l,r;
        cin>>l>>r;
        int l_q = 1;
        int r_q = n;
        int res = 1;
        while(l_q <= r_q)
        {
            int mid = (l_q + r_q)>>1;
            if(tree.get(1,1,n,l,r,mid) >= mid) 
            {
                res = mid;
                l_q = mid+1;
            }else r_q = mid-1;
        }
        cout<<res<<'\n';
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