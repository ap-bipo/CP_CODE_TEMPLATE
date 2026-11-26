#include<bits/stdc++.h>
#define ll long long
#define task "SHLGOOD"
#define in insert
#define pb push_back
#define fi first
#define se second
using namespace std;

const int N = 5e5+20;

/*
1 0
0 1
1 1 0 0 1 1 
0 0 1 1 0 0 
*/

int n;
vector<int> adj[N];
set<int> s;
ll a[N];

struct compressor
{
    vector<ll> v;
    void compress()
    {
        sort(v.begin(),v.end());
        v.erase(unique(v.begin(),v.end()),v.end());
    }
    void add(ll x) {v.pb(x);}
    int get(ll x) {return (int) (lower_bound(v.begin(),v.end(),x) - v.begin() + 1);}
    void clear_comp(){v.clear();}
} comp;

struct segment
{
    vector<ll> st;
    segment(int _sz):st(4*_sz+5){}
    void reset_tree(){ for(int i=0;i<st.size();i++) st[i] = 0;}
    void upd(int id,int l,int r,int i,int x)
    {
        if(r<i || i<l) return ;
        if(l==r) 
        {
            st[id] += x;
            return ;
        }
        int mid = l+(r-l)/2;
        if(i<=mid) upd(id*2,l,mid,i,x);
        if(i>mid) upd(id*2+1,mid+1,r,i,x);
        st[id] = st[id*2] + st[id*2+1];
    }
    // right
    int walk_right(int id,int l,int r,int u,int v, int q)
    { 
        // right most
        if(r<u || l>v) return 0;
        if(q == 1 && st[id] == 0) return 0;
        if(q == 0 && st[id] == r-l+1) return 0;
        if(l==r) return l;
        int mid = l + (r-l)/2;
        int res = walk_right(id*2+1,mid+1,r,u,v,q);
        if(res != 0) return res;
        else return walk_right(id*2,l,mid,u,v,q);
    }
    // left
    int walk_left(int id,int l,int r,int u,int v, int q)
    { 
        // right most
        if(r<u || l>v) return n+1;
        if(q == 1 && st[id] == 0) return n+1;
        if(q == 0 && st[id] == r-l+1) return n+1;
        if(l==r) return l;
        int mid = l + (r-l)/2;
        int res = walk_left(id*2,l,mid,u,v,q);
        if(res <= n) return res;
        else return walk_left(id*2+1,mid+1,r,u,v,q);
    }
} st(N);


void solve()
{   
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        comp.add(a[i]);
    }
    comp.compress();
    for(int i=1;i<=n;i++)
    {
        a[i] = comp.get(a[i]);
        s.in(a[i]);
        adj[a[i]].pb(i);
    }
    set<int>::reverse_iterator it;
    ll res = 0;
    for(it = s.rbegin(); it != s.rend(); it++)
    {
        int x = *it; 
        pair<int,int> pre_block = {-1,-1};
        for(int u : adj[x]) st.upd(1,1,n,u,1);
        for(int i = adj[x].size() - 1;i>=0;i--)
        {
            int cur_pos = adj[x][i];
            if(cur_pos >= pre_block.fi && cur_pos <= pre_block.se) continue;
            int l = st.walk_right(1,1,n,1,cur_pos-1,0) + 1;
            int r = st.walk_left(1,1,n,cur_pos+1,n,0) - 1;
            pre_block = {l,r};
            // TH1:
            int nxt_r = st.walk_left(1,1,n,r+1,n,1) - 1;
            int min_len = r-cur_pos+1;
            int max_len = min(r-l+1,nxt_r - (r+1) + 1);
            res += max(0,max_len-min_len+1);
            // TH3:
            int pre_l = st.walk_right(1,1,n,1,l-1,1) + 1;
            int max_expand = min(r-l,((l-1) - pre_l +1)) + min(r-l,(nxt_r - (r+1) + 1));
            res += max(0,max_expand-(r-l+1)+1); 
        }
    }
    // th2 and th4
    st.reset_tree();
    set<int>::iterator it2;
    for(it2 = s.begin(); it2 != s.end(); it2++)
    {
        int x = *it2; 
        pair<int,int> pre_block = {-1,-1};
        for(int u : adj[x]) st.upd(1,1,n,u,1);
        for(int i = adj[x].size() - 1;i>=0;i--)
        {
           
            int cur_pos = adj[x][i];
            if(cur_pos >= pre_block.fi && cur_pos <= pre_block.se) continue;
            int l = st.walk_right(1,1,n,1,cur_pos-1,0) + 1;
            int r = st.walk_left(1,1,n,cur_pos+1,n,0) - 1;
            pre_block = {l,r};
            // TH1:
            int nxt_r = st.walk_left(1,1,n,r+1,n,1) - 1;
            int min_len = r-cur_pos+1;
            int max_len = min(r-l+1,nxt_r - (r+1) + 1);
            res += max(0,max_len-min_len+1);
            // TH3:
            int pre_l = st.walk_right(1,1,n,1,l-1,1) + 1;
            int max_expand = min(r-l,((l-1) - pre_l +1)) + min(r-l,(nxt_r - (r+1) + 1));
            res += max(0,max_expand-(r-l+1)+1); 
        }
    }

    cout<<res;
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