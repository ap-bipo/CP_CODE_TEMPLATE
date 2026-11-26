#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define task "MO"
using namespace std;

const int N = 2e5 + 20;
const int LIM = 2e5 + 20;

struct segment
{
    vector<int> st;
    segment(int _sz) : st(4*_sz+5){}
    void reset_tree()
    {
        for(int i=0;i<st.size();i++) st[i] = -LIM;
    }
    void upd(int id,int l,int r,int i,int x)
    {
        if(i<l || r<i) return;
        if(l==r)
        {
            st[id] = max(st[id],x);
            return ;
        }
        int mid = l+(r-l)/2;
        upd(id*2,l,mid,i,x);
        upd(id*2+1,mid+1,r,i,x);
        st[id] = min(st[id*2],st[id*2+1]);
    }
    int walk(int id,int l,int r,int query_l)
    {
        if(st[id] >= query_l) return -1;
        if(l==r) return l;
        int mid = l+(r-l)/2;
        if(st[id*2] < query_l) return walk(id*2,l,mid,query_l);
        else return walk(id*2+1,mid+1,r,query_l);
    }
};

int n,que;
int a[N];
int res[N];

struct query
{
    int l,r,id;
} q[N];
bool operator<(const query& x,const query& y)
{
    if(x.r==y.r) return x.l < y.l;
    return x.r<y.r;
}

void solve()
{
    cin>>n>>que;
    segment tree(N);
    tree.reset_tree();
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        a[i]++;
    }
    for(int i=1;i<=que;i++)
    {
        cin>>q[i].l>>q[i].r;
        q[i].id = i;
    }

    sort(q+1,q+1+que);
    int cur = 1;
    for(int i=1;i<=que;i++)
    {
        while(cur <= q[i].r)
        {
            tree.upd(1,1,2e5+2,a[cur],cur);
            cur++;
        }
        res[q[i].id] = tree.walk(1,1,2e5+2,q[i].l) - 1;
    }

    for(int i=1;i<=que;i++) cout<<res[i]<<'\n';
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