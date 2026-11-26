#include<bits/stdc++.h>
#define ll long long
#define task "MIRROR"
using namespace std;

const int N = 250005;

struct mirror
{
    ll d,h,c;
} a[N];
vector<ll> v;

void solve()
{
    int n,q;
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i].d>>a[i].h>>a[i].c;
    while(q--)
    {
        int t; cin>>t;
        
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


/*
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const long long MAX_TIME = 1000000000000LL; // 10^12
const __int128 MAX_INF = (__int128)2e18;

struct Group {
    long long d;
    vector<long long> C_list;
    int ptr;
};

// Hàm nhóm các quy tắc có cùng khoảng cách d
vector<Group> build_groups(vector<pair<long long, long long>>& raw) {
    sort(raw.begin(), raw.end());
    vector<Group> res;
    for (size_t i = 0; i < raw.size(); i++) {
        if (res.empty() || res.back().d != raw[i].first) {
            res.push_back({raw[i].first, {raw[i].second}, 0});
        } else {
            res.back().C_list.push_back(raw[i].second);
        }
    }
    for (auto& g : res) {
        sort(g.C_list.begin(), g.C_list.end());
    }
    return res;
}

// Hàm sinh dãy tọa độ và số lượng gương tại đó
void generate_sequence(vector<Group>& groups, vector<pair<long long, long long>>& seq) {
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    
    for (size_t i = 0; i < groups.size(); i++) {
        pq.push({groups[i].d, (int)i});
    }

    __int128 current_sum = 0;
    while (!pq.empty() && current_sum <= MAX_TIME) {
        long long X = pq.top().first;
        long long total_count = 0;
        
        while (!pq.empty() && pq.top().first == X) {
            int idx = pq.top().second;
            pq.pop();
            long long d = groups[idx].d;
            long long k = X / d;
            
            // Tìm số lượng quy tắc có thể tạo gương ở bước thứ k
            while (groups[idx].ptr < groups[idx].C_list.size() && groups[idx].C_list[groups[idx].ptr] < k) {
                groups[idx].ptr++;
            }
            long long cnt = (long long)groups[idx].C_list.size() - groups[idx].ptr;
            
            if (cnt > 0) {
                total_count += cnt;
                pq.push({X + d, idx});
            }
        }
        
        if (total_count > 0) {
            seq.push_back({X, total_count});
            current_sum += (__int128)X * total_count;
        }
    }
}

// Hàm hỗ trợ để tìm tọa độ thứ k và tổng quãng đường từ mảng nén
pair<long long, __int128> get_kth(long long k, const vector<pair<long long, long long>>& seq, 
                                  const vector<long long>& pref_count, const vector<__int128>& pref_sum) {
    auto it = upper_bound(pref_count.begin(), pref_count.end(), k - 1);
    int idx = (it - pref_count.begin()) - 1;
    long long X = seq[idx].first;
    long long prev_count = pref_count[idx];
    __int128 prev_sum = pref_sum[idx];
    __int128 sum_k = prev_sum + (__int128)(k - prev_count) * X;
    return {X, sum_k};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<pair<long long, long long>> rawR, rawL;
    for (int i = 0; i < n; i++) {
        char h;
        long long d, c;
        cin >> h >> d >> c;
        if (d > MAX_TIME) continue; 
        if (h == 'R') rawR.push_back({d, c});
        else rawL.push_back({d, c});
    }

    vector<Group> groupsR = build_groups(rawR);
    vector<Group> groupsL = build_groups(rawL);

    vector<pair<long long, long long>> seqR, seqL;
    generate_sequence(groupsR, seqR);
    generate_sequence(groupsL, seqL);

    vector<long long> pref_countR(1, 0), pref_countL(1, 0);
    vector<__int128> pref_sumR(1, 0), pref_sumL(1, 0);

    for (auto& p : seqR) {
        pref_countR.push_back(pref_countR.back() + p.second);
        pref_sumR.push_back(pref_sumR.back() + (__int128)p.first * p.second);
    }
    for (auto& p : seqL) {
        pref_countL.push_back(pref_countL.back() + p.second);
        pref_sumL.push_back(pref_sumL.back() + (__int128)p.first * p.second);
    }

    long long total_N_R = pref_countR.back();
    long long total_N_L = pref_countL.back();

    // Lambda tính thời gian ngay khi va chạm gương ở lần thứ m
    auto get_T = [&](long long m) -> __int128 {
        if (m == 0) return 0;
        long long k = (m + 1) / 2;
        if (m % 2 == 1) { // Đang ở gương Right
            if (k > total_N_R) return MAX_INF;
            __int128 sumR_prev = (k - 1 == 0) ? 0 : get_kth(k - 1, seqR, pref_countR, pref_sumR).second;
            __int128 sumL = (k - 1 == 0) ? 0 : get_kth(k - 1, seqL, pref_countL, pref_sumL).second;
            long long rk = get_kth(k, seqR, pref_countR, pref_sumR).first;
            return 2 * sumR_prev + 2 * sumL + rk;
        } else { // Đang ở gương Left
            if (k > total_N_L || k > total_N_R) return MAX_INF;
            __int128 sumR = get_kth(k, seqR, pref_countR, pref_sumR).second;
            __int128 sumL_prev = (k - 1 == 0) ? 0 : get_kth(k - 1, seqL, pref_countL, pref_sumL).second;
            long long lk = get_kth(k, seqL, pref_countL, pref_sumL).first;
            return 2 * sumR + 2 * sumL_prev + lk;
        }
    };

    while (q--) {
        long long T;
        cin >> T;
        
        long long low = 0, high = total_N_R + total_N_L;
        while (low < high) {
            long long mid = low + (high - low + 1) / 2;
            if (get_T(mid) <= T) {
                low = mid;
            } else {
                high = mid - 1;
            }
        }
        
        long long M = low;
        long long pos = 0;
        
        if (M == 0) {
            pos = T;
        } else if (M % 2 == 1) {
            long long k = (M + 1) / 2;
            long long rk = get_kth(k, seqR, pref_countR, pref_sumR).first;
            __int128 TM = get_T(M);
            pos = rk - (long long)(T - TM);
        } else {
            long long k = M / 2;
            long long lk = get_kth(k, seqL, pref_countL, pref_sumL).first;
            __int128 TM = get_T(M);
            pos = -lk + (long long)(T - TM);
        }
        cout << pos << "\n";
    }

    return 0;
}

*/