#include<bits/stdc++.h>
#define ll long long 
#define i28 __int128
#define pb push_back
#define task "LiChaoTree"
using namespace std;


const ll N = 2e5+20;
const ll MAX_X = 4e12+2;
const i28 INF = (i28)1e15 * (i28)1e15;

int q;

struct Line
{
    i28 a,b;
    Line() : a(0), b((i28)-INF){}
    Line(i28 _a,i28 _b) : a(_a), b(_b){} 
    i28 cal(ll x){return (i28)a*x+b;}
};

struct Node
{
    Line f;
    int left_id, right_id;
    Node() : f(Line()), left_id(0), right_id(0){}
};

struct LiChao
{
    vector<Node> st;
    LiChao(ll _sz)
    {
        st.reserve((ll)45* _sz + 2);
        st.pb(Node());
        st.pb(Node());
    };

    int new_node()
    {
        st.pb(Node());
        return st.size()-1;
    }

    void upd(ll id,ll l,ll r,Line f)
    {
        ll mid = l + (r-l)/2;
        if(st[id].f.cal(mid) < f.cal(mid)) swap(st[id].f,f);
        if(l==r) return;
        if(st[id].f.cal(l) < f.cal(l)) 
        {
            if(st[id].left_id == 0) 
            {
                int tmp = new_node();
                st[id].left_id = tmp;
            }
            upd(st[id].left_id, l, mid, f);
        }
        if(st[id].f.cal(r) < f.cal(r))
        {
            if(st[id].right_id == 0)
            {
                int tmp = new_node();
                st[id].right_id = tmp;
            }
            upd(st[id].right_id, mid+1, r,f);
        }
    }

    i28 get(ll id,ll l,ll r,ll x)
    {
        if(id == 0) return (i28)-INF;
        i28 val = st[id].f.cal(x);
        if(l==r) return val;
        ll mid = l+(r-l)/2;
        if(x<=mid) return max(val, get(st[id].left_id, l, mid, x));
        else return max(val, get(st[id].right_id, mid+1, r, x));
    }
};

string print(__int128 x)
{
    if (x == 0) return "0";
    bool neg = false;
    if (x < 0) {
        neg = true;
        x = -x;
    }
    string s = "";
    while (x > 0) {
        s += (char)(x % 10 + '0');
        x /= 10;
    }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

void solve()
{
    cin>>q;
    LiChao tree(q);
    for(int i=1;i<=q;i++)
    {
        int t;
        cin>>t;
        if(t==1)
        {
            ll a,b; cin>>a>>b;
            tree.upd(1,-1e12,1e12,{a,b});
        }
        else
        {
            ll x; cin>>x;
            cout<<print(tree.get(1,-1e12,1e12,x))<<'\n';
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