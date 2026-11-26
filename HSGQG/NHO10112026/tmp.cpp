#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_NODES = 15000000;
int ls[MAX_NODES], rs[MAX_NODES];
int max_val[MAX_NODES];
int rt[200005];
int node_cnt = 0;

int n, q;
vector<int> adj[200005];
int t[200005];
int c[200005];

int par[200005], depth[200005], sz[200005], h_child[200005];
int head[200005], tin[200005], tout[200005], pos[200005];
int timer = 0;

vector<int> vt_adj[200005];
int is_treasure[200005];
long long num[200005];

void dfs1(int v, int p) {
    par[v] = p;
    depth[v] = depth[p] + 1;
    sz[v] = 1;
    h_child[v] = 0;
    int max_sub = 0;
    for (int u : adj[v]) {
        if (u != p) {
            dfs1(u, v);
            sz[v] += sz[u];
            if (sz[u] > max_sub) {
                max_sub = sz[u];
                h_child[v] = u;
            }
        }
    }
}

void dfs2(int v, int p, int h) {
    head[v] = h;
    tin[v] = ++timer;
    pos[v] = timer;
    if (h_child[v]) dfs2(h_child[v], v, h);
    for (int u : adj[v]) {
        if (u != p && u != h_child[v]) {
            dfs2(u, v, u);
        }
    }
    tout[v] = timer;
}

void update(int &id, int l, int r, int p, int val) {
    if (!id) id = ++node_cnt;
    if (l == r) {
        max_val[id] = val;
        return;
    }
    int mid = l + (r - l) / 2;
    if (p <= mid) update(ls[id], l, mid, p, val);
    else update(rs[id], mid + 1, r, p, val);
    max_val[id] = max(max_val[ls[id]], max_val[rs[id]]);
}

int query(int id, int l, int r, int ql, int qr) {
    if (!id || ql > r || qr < l) return 0;
    if (ql <= l && r <= qr) return max_val[id];
    int mid = l + (r - l) / 2;
    return max(query(ls[id], l, mid, ql, qr),
               query(rs[id], mid + 1, r, ql, qr));
}

bool is_ancestor(int u, int v) {
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int get_lca(int u, int v) {
    while (head[u] != head[v]) {
        if (depth[head[u]] < depth[head[v]]) swap(u, v);
        u = par[head[u]];
    }
    return depth[u] < depth[v] ? u : v;
}

int get_max_path(int v, int p, int color) {
    int res = 0;
    while (head[v] != head[p]) {
        res = max(res, query(rt[color], 1, n, pos[head[v]], pos[v]));
        v = par[head[v]];
    }
    if (depth[v] > depth[p]) {
        res = max(res, query(rt[color], 1, n, pos[p] + 1, pos[v]));
    }
    return res;
}

void dfs_vt(int u, int target_t, long long &ans) {
    num[u] = is_treasure[u];
    for (int v : vt_adj[u]) {
        dfs_vt(v, target_t, ans);
        num[u] += num[v];
        if (num[v] > 0) {
            int max_c = get_max_path(v, u, target_t);
            ans = max(ans, 1LL * max_c * num[v]);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> n >> q)) return 0;

    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        adj[i].push_back(p);
        adj[p].push_back(i);
    }

    for (int i = 1; i <= n; i++) cin >> t[i];
    for (int i = 1; i <= n; i++) cin >> c[i];

    dfs1(1, 0);
    dfs2(1, 0, 1);

    for (int i = 1; i <= n; i++) {
        update(rt[t[i]], 1, n, pos[i], c[i]);
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int v, t_new;
            cin >> v >> t_new;
            update(rt[t[v]], 1, n, pos[v], 0); 
            t[v] = t_new;
            update(rt[t[v]], 1, n, pos[v], c[v]); 
        } else {
            int target_t, k;
            cin >> target_t >> k;
            vector<int> initial_treasures;
            vector<int> A;
            
            for (int i = 0; i < k; i++) {
                int a;
                cin >> a;
                initial_treasures.push_back(a);
                A.push_back(a);
                is_treasure[a] = 1;
            }
            A.push_back(1);

            auto cmp = [](int a, int b) { return tin[a] < tin[b]; };
            sort(A.begin(), A.end(), cmp);
            A.erase(unique(A.begin(), A.end()), A.end());

            int sz_A = A.size();
            for (int i = 0; i < sz_A - 1; i++) {
                A.push_back(get_lca(A[i], A[i + 1]));
            }
            sort(A.begin(), A.end(), cmp);
            A.erase(unique(A.begin(), A.end()), A.end());

            vector<int> st;
            st.push_back(A[0]);
            vt_adj[A[0]].clear();
            for (int i = 1; i < A.size(); i++) {
                vt_adj[A[i]].clear();
                while (!is_ancestor(st.back(), A[i])) {
                    st.pop_back();
                }
                vt_adj[st.back()].push_back(A[i]);
                st.push_back(A[i]);
            }

            long long ans = 0;
            dfs_vt(A[0], target_t, ans);

            if (t[A[0]] == target_t) {
                ans = max(ans, 1LL * c[A[0]] * num[A[0]]);
            }

            cout << ans << "\n";

            for (int a : initial_treasures) {
                is_treasure[a] = 0;
            }
        }
    }
    return 0;
}






#include <bits/stdc++.h>
using namespace std;

// Đổi class thành struct để loại bỏ hoàn toàn các từ khóa Public/Private
struct SparseSegtree {
    struct Node {
        int max_val = 0;
        int left = 0;
        int right = 0;
    };
    
    vector<Node> tree;
    int n;
    vector<int> roots; // Lưu index gốc segment tree của từng quốc gia

    SparseSegtree(int n, int num_countries) : n(n) {
        // Cấp phát trước bộ nhớ để tránh re-allocation tốn thời gian
        tree.reserve(8000000); 
        tree.push_back(Node()); // Node 0 là node rỗng
        roots.assign(num_countries + 1, 0);
    }

    void update_node(int& cur, int l, int r, int pos, int val) {
        if (!cur) {
            cur = tree.size();
            tree.push_back(Node());
        }
        if (l == r) {
            tree[cur].max_val = val;
            return;
        }
        int m = l + (r - l) / 2;
        if (pos <= m) update_node(tree[cur].left, l, m, pos, val);
        else update_node(tree[cur].right, m + 1, r, pos, val);
        
        int max_l = tree[cur].left ? tree[tree[cur].left].max_val : 0;
        int max_r = tree[cur].right ? tree[tree[cur].right].max_val : 0;
        tree[cur].max_val = max(max_l, max_r);
    }

    void update(int country, int pos, int val) {
        update_node(roots[country], 1, n, pos, val);
    }

    int query_node(int cur, int l, int r, int ql, int qr) {
        if (!cur || qr < l || ql > r) return 0;
        if (ql <= l && r <= qr) return tree[cur].max_val;
        int m = l + (r - l) / 2;
        return max(query_node(tree[cur].left, l, m, ql, qr),
                   query_node(tree[cur].right, m + 1, r, ql, qr));
    }

    int query(int country, int ql, int qr) {
        if (ql > qr) return 0;
        return query_node(roots[country], 1, n, ql, qr);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<int> par(n + 1, 0);
    vector<int> depth(n + 1, 0);
    vector<int> sz(n + 1, 1);
    vector<int> hv(n + 1, 0);
    vector<vector<int>> adj(n + 1);

    for (int i = 2; i <= n; i++) {
        cin >> par[i];
        adj[par[i]].push_back(i);
        depth[i] = depth[par[i]] + 1;
    }

    vector<int> t(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];

    vector<int> c(n + 1);
    for (int i = 1; i <= n; i++) cin >> c[i];

    // Khởi tạo các thông số HLD (không dùng đệ quy để tối ưu tốc độ)
    for (int i = n; i >= 2; i--) {
        sz[par[i]] += sz[i];
        if (hv[par[i]] == 0 || sz[i] > sz[hv[par[i]]]) {
            hv[par[i]] = i;
        }
    }

    vector<int> head(n + 1, 1);
    vector<int> tin(n + 1, 0);
    int timer = 0;

    auto dfs_hld = [&](auto& self, int u, int h) -> void {
        head[u] = h;
        tin[u] = ++timer;
        if (hv[u]) self(self, hv[u], h);
        for (int v : adj[u]) {
            if (v != hv[u]) self(self, v, v);
        }
    };
    dfs_hld(dfs_hld, 1, 1);

    auto get_lca = [&](int u, int v) {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            u = par[head[u]];
        }
        return depth[u] < depth[v] ? u : v;
    };

    auto is_anc = [&](int anc, int v) {
        return tin[anc] <= tin[v] && tin[v] < tin[anc] + sz[anc];
    };

    SparseSegtree st(n, n);
    for (int i = 1; i <= n; i++) {
        st.update(t[i], tin[i], c[i]);
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int v, t_new;
            cin >> v >> t_new;
            st.update(t[v], tin[v], 0); // Xóa khỏi quốc gia cũ
            t[v] = t_new;
            st.update(t[v], tin[v], c[v]); // Thêm vào quốc gia mới
        } else {
            int target_t, k;
            cin >> target_t >> k;
            vector<int> A(k);
            for (int i = 0; i < k; i++) cin >> A[i];

            // 1. Xây dựng tập đỉnh cho Cây Ảo
            vector<int> S = A;
            sort(S.begin(), S.end(), [&](int a, int b) { return tin[a] < tin[b]; });
            int sz_S = S.size();
            for (int i = 0; i < sz_S - 1; i++) {
                S.push_back(get_lca(S[i], S[i+1]));
            }
            S.push_back(1); // Gốc luôn nằm trong cây ảo
            sort(S.begin(), S.end(), [&](int a, int b) { return tin[a] < tin[b]; });
            S.erase(unique(S.begin(), S.end()), S.end());

            // 2. Tính số lượng kho báu tại từng đỉnh trong cây ảo
            vector<int> num(S.size(), 0);
            for (int x : A) {
                auto it = lower_bound(S.begin(), S.end(), x, [&](int a, int b) {
                    return tin[a] < tin[b];
                });
                num[it - S.begin()]++;
            }

            vector<int> parent_idx(S.size(), -1);
            vector<int> st_aux;
            st_aux.push_back(0); // 1 luôn nằm ở index 0

            // 3. Liên kết các đỉnh thành cây ảo
            for (int i = 1; i < S.size(); i++) {
                while (!st_aux.empty() && !is_anc(S[st_aux.back()], S[i])) {
                    st_aux.pop_back();
                }
                parent_idx[i] = st_aux.back();
                st_aux.push_back(i);
            }

            // Dồn lượng kho báu từ dưới lá lên rễ
            for (int i = (int)S.size() - 1; i > 0; i--) {
                num[parent_idx[i]] += num[i];
            }

            // 4. Truy vấn kết quả dọc theo các cạnh của Cây Ảo
            long long ans = 0;
            for (int i = 0; i < S.size(); i++) {
                int u = S[i];
                // Tính toán chính nó
                if (t[u] == target_t) {
                    ans = max(ans, 1LL * num[i] * c[u]);
                }
                // Tính toán đoạn đường đi lên cha trên cây ảo (loại trừ đỉnh cha)
                if (i != 0) {
                    int p = S[parent_idx[i]];
                    int max_c = 0;
                    int curr = par[u];
                    
                    // Nhảy HLD lên dần đỉnh p
                    while (head[curr] != head[p]) {
                        max_c = max(max_c, st.query(target_t, tin[head[curr]], tin[curr]));
                        curr = par[head[curr]];
                    }
                    if (depth[curr] > depth[p]) {
                        max_c = max(max_c, st.query(target_t, tin[p] + 1, tin[curr]));
                    }
                    
                    ans = max(ans, 1LL * num[i] * max_c);
                }
            }
            cout << ans << "\n";
        }
    }
    return 0;
}






#include<bits/stdc++.h>
#define pb push_back
#define ll long long
#define task "TREASURE"
using namespace std;

const int N = 200205;
int n, q;
ll color[N];
ll thue[N];
int par[N];
int high[N];
int sz[N];
int t[N];
int c[N];
int tin[N];
int tout[N];
int up = 0;

// Các biến HLD còn thiếu
vector<int> adj[N];
int chainHead[N];
int chainID[N];
int curChain = 1;

struct SparseSegtree
{
    struct Node
    {
        int max_val=0;
        int left=0;
        int right=0;
    };
    vector<Node> tree;
    int n;
    vector<int> roots;
    SparseSegtree(int n, int num_countries) : n(n)
    {
        tree.reserve(8000000); 
        tree.push_back(Node()); 
        roots.assign(num_countries + 1, 0);
    }
    void upd(int& cur, int l, int r, int pos, int val)
    {
        if (!cur) {
            cur = tree.size();
            tree.push_back(Node());
        }
        if (l == r) {
            tree[cur].max_val = val;
            return;
        }
        int m=l+(r-l)/2;
        if (pos <= m) upd(tree[cur].left,l,m,pos,val);
        else upd(tree[cur].right,m+1,r,pos,val);
        int max_l=tree[cur].left ? tree[tree[cur].left].max_val:0;
        int max_r=tree[cur].right ? tree[tree[cur].right].max_val:0;
        tree[cur].max_val = max(max_l, max_r);
    }
    void update(int country, int pos, int val) {upd(roots[country], 1, n, pos, val);}
    
    int get(int cur, int l, int r, int u, int v)
    {
        if (!cur||v<l||u>r) return 0;
        if (u <= l && r <= v) return tree[cur].max_val;
        int m = l+(r-l)/2;
        return max(get(tree[cur].left, l, m, u, v),get(tree[cur].right, m + 1, r, u, v));
    }
    int query(int country, int u, int v)
    {
        if (u > v) return 0;
        return get(roots[country],1,n,u,v);
    }
};

void euler(int u, int p)
{
    sz[u] = 1;
    high[u] = high[p] + 1; // Thêm high để tìm lca
    for(int v : adj[u])
    {
        if(v == p) continue;
        par[v] = u;
        euler(v, u);
        sz[u] += sz[v];
    }
}

void hld(int u, int p)
{
    tin[u] = ++up; // Đẩy tin và tout vào HLD để có mảng trải phẳng mượt
    if(chainHead[curChain] == 0) chainHead[curChain] = u;
    chainID[u] = curChain;
    int nxt = 0;
    for(int v : adj[u])
    {
        if(v == p) continue;
        if(nxt == 0 || sz[v] > sz[nxt]) nxt = v;
    }
    if(nxt != 0) hld(nxt, u);
    for(int v : adj[u])
    {
        if(v != p && v != nxt)
        {
            curChain++;
            hld(v, u);
        }
    }
    tout[u] = up;
}

// Tìm đỉnh cha chung gần nhất (LCA)
int get_lca(int u, int v) 
{
    while(chainID[u] != chainID[v]) {
        if(high[chainHead[chainID[u]]] < high[chainHead[chainID[v]]]) swap(u, v);
        u = par[chainHead[chainID[u]]];
    }
    return high[u] < high[v] ? u : v;
}

// Truy vấn Max trên đường đi từ u nhảy lên trên đến ĐÚNG TRƯỚC p (với p là tổ tiên của u)
ll query_path(int u, int p, int target_T, SparseSegtree& st) 
{
    ll res = 0;
    while(chainID[u] != chainID[p]) 
    {
        int head = chainHead[chainID[u]];
        res = max(res, (ll)st.query(target_T, tin[head], tin[u]));
        u = par[head];
    }
    if(tin[p] + 1 <= tin[u]) {
        res = max(res, (ll)st.query(target_T, tin[p] + 1, tin[u]));
    }
    return res;
}

void solve()
{
    if (!(cin >> n >> q)) return;
    
    for(int u = 2; u <= n; u++)
    {
        int v; cin >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    for(int i = 1; i <= n; i++) cin >> t[i];
    for(int i = 1; i <= n; i++) cin >> c[i];
    
    // Tiền xử lý HLD
    euler(1, 0);
    hld(1, 0);

    SparseSegtree st(n, n);
    for(int i = 1; i <= n; i++) {
        st.update(t[i], tin[i], c[i]);
    }

    while(q--)
    {
        int type; cin >> type;
        if(type == 1) 
        {
            int v, t_new; cin >> v >> t_new;
            st.update(t[v], tin[v], 0);
            t[v] = t_new;
            st.update(t[v], tin[v], c[v]);
        } 
        else 
        {
            int target_T, k; cin >> target_T >> k;
            vector<int> A(k);
            for(int i = 0; i < k; i++) cin >> A[i];

            // 1. Tạo Cây Ảo (Virtual Tree)
            vector<int> S = A;
            sort(S.begin(), S.end(), [](int a, int b) { return tin[a] < tin[b]; });
            int sz_S = S.size();
            for(int i = 0; i < sz_S - 1; i++) {
                S.pb(get_lca(S[i], S[i+1]));
            }
            S.pb(1); // Gốc luôn ở trong cây ảo
            sort(S.begin(), S.end(), [](int a, int b) { return tin[a] < tin[b]; });
            S.erase(unique(S.begin(), S.end()), S.end());

            // 2. Tính số kho báu đi qua từng đỉnh trên cây ảo
            vector<ll> weight(S.size(), 0);
            for(int x : A) {
                int idx = lower_bound(S.begin(), S.end(), x, [](int a, int b){ return tin[a] < tin[b]; }) - S.begin();
                weight[idx]++;
            }

            vector<int> st_aux;
            st_aux.pb(0); // 1 luôn là S[0]
            vector<int> virtual_par(S.size(), -1);
            
            // Xây dựng cạnh của cây ảo
            for(int i = 1; i < (int)S.size(); i++) {
                while(!st_aux.empty()) {
                    int p_idx = st_aux.back();
                    int p_node = S[p_idx];
                    if(tin[p_node] <= tin[S[i]] && tin[S[i]] <= tout[p_node]) break; // Kiểm tra tổ tiên
                    st_aux.pop_back();
                }
                virtual_par[i] = st_aux.back();
                st_aux.pb(i);
            }

            // Dồn kho báu từ lá lên rễ
            for(int i = (int)S.size() - 1; i > 0; i--) {
                weight[virtual_par[i]] += weight[i];
            }

            // 3. Tính toán Max Thuế dọc theo các cạnh
            ll ans = 0;
            for(int i = 1; i < (int)S.size(); i++) {
                int u = S[i];
                int p = S[virtual_par[i]];
                ll max_c = query_path(u, p, target_T, st);
                ans = max(ans, max_c * weight[i]);
            }
            
            // Kiểm tra luôn cả chính gốc 1 nếu nó thuộc quốc gia T
            if(t[1] == target_T) {
                ans = max(ans, (ll)c[1] * weight[0]);
            }
            
            cout << ans << "\n";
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
    int t_case = 1;
    while(t_case--) solve();
}