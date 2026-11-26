#include <bits/stdc++.h>
using namespace std;

#define FOR(i, a, b) for (int i = (a); i <= (b); i++)
#define all(a) a.begin(), a.end()
#define len(a) (int)a.size()

using ll = long long;

const int N = 2e5 + 24;
const int B = 2200;

int n, q, a[N], cnt[N], ans[N], active[N];
int cnt_of_cnt[N];

bitset<24> S;

struct Update {
    int i, old_val, new_val;
} update[N]; int cntUpdate;

struct Query {
    int l, r, t, bl, br, id;

    bool operator < (const Query& oth) {
        if (bl != oth.bl) return bl < oth.bl;
        if (br != oth.br) {
            if (bl & 1) return br < oth.br;
            return br > oth.br;
        }
        return t < oth.t;
    }

} query[N]; int cntQuery;

void add_value(int x) {
    if ((cnt_of_cnt[x]++) == 0) S[x] = 0;
}

void del_value(int x) {
    if ((--cnt_of_cnt[x]) == 0) S[x] = 1;
}

void add(int i) {
    active[i] = 1;
    int x = a[i];
    if (cnt[x] > 0) {
        del_value(cnt[x]);
    }
    add_value(++cnt[x]);
}

void del(int i) {
    active[i] = 0;
    int x = a[i];
    del_value(cnt[x]);
    if ((--cnt[x]) > 0) {
        add_value(cnt[x]);
    }
}   

void change(int i, int x) {
    if (active[i]) del(i);
    a[i] = x;
    if (active[i]) add(i);
}

int main() {
    cin.tie(0) -> sync_with_stdio(0);

    #define task "MO"
    freopen(task ".inp", "r", stdin);
    freopen(task ".out", "w", stdout);

    cin >> n >> q;

    FOR (i, 1, n) {
        cin >> a[i];
    }

    S.set(); S[0] = 0;

    FOR (i, 1, q) {
        int type; cin >> type;
        
        if (type == 1) {
            int l, r; cin >> l >> r;
            query[++cntQuery] = {l, r, cntUpdate, l / B, r / B, cntQuery};
        }
        else {
            int i, x; cin >> i >> x;
            update[++cntUpdate] = {i, a[i], x};
            a[i] = x;
        }
    }

    sort(query + 1, query + cntQuery + 1);

    int L = 1, R = 0, T = cntUpdate;

    FOR (_, 1, cntQuery) {
        int l = query[_].l, r = query[_].r, t = query[_].t;
        int i = query[_].id;

        while (T > t) {
            change(update[T].i, update[T].old_val);
            T--;
        }
        while (T < t) {
            T++;
            change(update[T].i, update[T].new_val);
        }

        while (R < r) add(++R);
        while (L > l) add(--L);
        while (R > r) del(R--);
        while (L < l) del(L++);

        cout << S << '\n';

        ans[i] = S._Find_first();
    }

    FOR (i, 1, cntQuery) {
        cout << ans[i] << '\n';
    }
}