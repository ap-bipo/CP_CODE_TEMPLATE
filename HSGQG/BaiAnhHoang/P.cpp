#include<bits/stdc++.h>
#define ll long long
#define task "P"
#define fi first
#define se second
using namespace std;

const int N = 500005;
int n;
int a[N];
ll b[N], w[N];
ll ans = 0;
const ll MOD = 1e9+7;
const ll INF = 1e18;

struct segment
{
    struct node
    {
        ll sum;
        ll min1;   
        ll min2;   
        int min_cnt; 
        ll lazy_add;
    };
    
    vector<node> st;
    segment(int _sz) : st(4 * _sz + 5) {}
    
    void merge(int id)
    {
        int lc = id * 2, rc = id * 2 + 1;
        st[id].sum = st[lc].sum + st[rc].sum;
        if(st[lc].min1 == st[rc].min1)
        {
            st[id].min1 = st[lc].min1;
            st[id].min2 = min(st[lc].min2, st[rc].min2);
            st[id].min_cnt = st[lc].min_cnt + st[rc].min_cnt;
        }else if(st[lc].min1 < st[rc].min1)
        {
            st[id].min1 = st[lc].min1;
            st[id].min2 = min(st[lc].min2, st[rc].min1);
            st[id].min_cnt = st[lc].min_cnt;
        }else
        {
            st[id].min1 = st[rc].min1;
            st[id].min2 = min(st[lc].min1, st[rc].min2);
            st[id].min_cnt = st[rc].min_cnt;
        }
    }

    void build(int id, int l, int r)
    {
        st[id].lazy_add = 0;
        if(l == r)
        {
            st[id].sum = 0;
            st[id].min1 = 0;
            st[id].min2 = INF; 
            st[id].min_cnt = 1;
            return;
        }
        int mid = l + (r - l) / 2;
        build(id * 2, l, mid);
        build(id * 2 + 1, mid + 1, r);
        merge(id);
    }

    void apply_add(int id, int l, int r, ll x)
    {
        ll len = r - l + 1;
        st[id].sum += x * len;
        st[id].min1 += x;
        if (st[id].min2 != INF) st[id].min2 += x;
        st[id].lazy_add += x;
    }

    void apply_chmax(int id, ll x) {
        if (st[id].min1 >= x) return; 
        st[id].sum += (x - st[id].min1) * st[id].min_cnt;
        st[id].min1 = x; 
    }

    void down(int id, int l, int r) {
        int mid = l + (r - l) / 2;
        int lc = id * 2, rc = id * 2 + 1;
    
        if (st[id].lazy_add != 0) {
            apply_add(lc, l, mid, st[id].lazy_add);
            apply_add(rc, mid + 1, r, st[id].lazy_add);
            st[id].lazy_add = 0;
        }
        apply_chmax(lc, st[id].min1);
        apply_chmax(rc, st[id].min1);
    }

    void upd_add(int id, int l, int r, int u, int v, ll x)
    {
        if(u > v || r < u || v < l) return;
        if (u <= l && r <= v) {
            apply_add(id, l, r, x);
            return;
        }
        down(id, l, r);
        int mid = l + (r - l) / 2;
        upd_add(id * 2, l, mid, u, v, x);
        upd_add(id * 2 + 1, mid + 1, r, u, v, x);
        merge(id);
    }

    void upd_chmax(int id, int l, int r, int u, int v, ll x)
    {
        if(u > v || r < u || v < l || st[id].min1 >= x) return; 
        if (u <= l && r <= v && st[id].min2 > x) {    
            apply_chmax(id, x); 
            return;
        }
        down(id, l, r);
        int mid = l + (r - l) / 2;
        upd_chmax(id * 2, l, mid, u, v, x);
        upd_chmax(id * 2 + 1, mid + 1, r, u, v, x);
        merge(id);
    }

    ll get_sum(int id, int l, int r, int u, int v)
    {
        if(u > v || r < u || v < l) return 0;
        if (u <= l && r <= v) return st[id].sum;
        down(id, l, r);
        int mid = l + (r - l) / 2;
        return get_sum(id * 2, l, mid, u, v) + get_sum(id * 2 + 1, mid + 1, r, u, v);
    }
} st(N), right_st(N);

void solve()
{
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    right_st.build(1, 1, n);
    for(int i = n; i >= 1; i--)
    {
        b[i] = right_st.get_sum(1, 1, n, a[i] + 1, n);
        right_st.upd_add(1, 1, n, a[i], a[i], 1);
    }
    right_st.build(1, 1, n);
    for(int i = n; i >= 1; i--)
    {
        w[i] = right_st.get_sum(1, 1, n, a[i] + 1, n);
        right_st.upd_add(1, 1, n, a[i], a[i], b[i]);
    }
    st.build(1, 1, n);
    for(int i = 1; i <= n; i++)
    {
        if(b[i] > 0)
        {
            st.upd_add(1, 1, n, 1, a[i] - 1, -b[i]);
            st.upd_chmax(1, 1, n, 1, a[i] - 1, 0); 
        }
        ll sum = st.get_sum(1, 1, n, a[i] + 1, n);
        ans = (ans + sum % MOD) % MOD;
        st.upd_add(1, 1, n, a[i], a[i], w[i]);
    }
    cout << ans;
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
    int t = 1;
    while(t--) solve();
}