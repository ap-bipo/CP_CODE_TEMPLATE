#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define task "LiChaoTree"
using namespace std;


const int N = 1e9+20;
const int M = 2e5+20;
// tim Min 

int n,q;

struct Line
{
    ll a,b;
    Line() : a(0), b(4e18){}
    Line(ll _a, ll _b) : a(_a), b(_b){}
    ll cal(ll x) {return a*x+b;}
    ll slope() {return a;}
};

struct Node
{
    Line f;
    int left_id;
    int right_id;
    Node() : f(Line()), left_id(0), right_id(0){}
};

struct LiChao
{   
    vector<Node> st;
    LiChao(int _sz)
    {
        st.reserve(32*_sz+5);
        st.pb(Node());
        st.pb(Node());
    }

    int new_node()
    {
        st.pb(Node());
        return st.size()-1;
    }

    void upd(int id,ll l,ll r,Line f)
    {
        int mid = l+(r-l)/2;
        if(st[id].f.cal(mid) > f.cal(mid)) swap(st[id].f,f);

        if(l==r) return;

        if(st[id].f.cal(l) > f.cal(l))
        {
            
            if(st[id].left_id == 0)
            {
                int tmp = new_node();
                st[id].left_id  = tmp;
            }
            upd(st[id].left_id,l,mid,f);
        }
        if(st[id].f.cal(r) > f.cal(r))
        {
            if(st[id].right_id == 0)
            {
                int tmp = new_node();
                st[id].right_id = tmp;
            }
            upd(st[id].right_id,mid+1,r,f);
        }
    }

    ll get(int id,int l,int r,int x)
    {
        if(id == 0) return 4e18;
        ll val = st[id].f.cal(x);
        if(l == r) return val;
        int mid = l+(r-l)/2;
        if(x<=mid) return min(val,get(st[id].left_id,l,mid,x));
        else return min(val,get(st[id].right_id,mid+1,r,x));
    }
};

void solve()
{
    cin>>n>>q;
    LiChao tree(q);
    for(int i=1;i<=n;i++) 
    {
        ll a,b;
        cin>>a>>b;
        tree.upd(1,-1e9,1e9,Line(a,b));
    }
    while(q--)
    {
        int t; cin>>t;
        if(t==0)
        {
            ll a,b; cin>>a>>b;
            tree.upd(1,-1e9,1e9,Line(a,b));
        }
        else
        {
            int x; cin>>x;
            cout<<tree.get(1,-1e9,1e9,x)<<'\n';
        }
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