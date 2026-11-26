#include <bits/stdc++.h>
#include "radiolib.h"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

namespace personA {
    string Alice(int n, int m, const vector<pair<int, int>>& edges)
    {
        vector<unordered_set<int>> adj(n+1);
        vector<vector<int>> orig_adj(n+1);
        for (auto& e : edges)
        {
            int u = e.first, v = e.second;
            adj[u].in(v);
            adj[v].in(u);
            orig_adj[u].pb(v);
            orig_adj[v].pb(u);
        }
        vector<bool> active(n+1, true);
        vector<tuple<int, int, int, int>> ops; 
        vector<int> par(n+1);
        for (int i = 1; i <= n; ++i) par[i] = i;

        int cnt = n;
        while(cnt > 0)
        {
            int best_v = -1;
            for (int i = 1; i <= n; ++i)
            {
                if (active[i])
                {
                    if (best_v == -1 || adj[i].size() < adj[best_v].size()) {
                        best_v = i;
                        if (adj[best_v].size() <= 4) break; 
                    }
                }
            }
            
            int curr_v = best_v;
            active[curr_v] = false;
            cnt--;

            if (adj[curr_v].size() <= 4) {
                ops.pb({1, curr_v, -1, -1});
                for (int x : adj[curr_v]) {
                    adj[x].erase(curr_v);
                }
                adj[curr_v].clear();
            } else {
                vector<int> nbrs(adj[curr_v].begin(), adj[curr_v].end());
                int u = -1, w = -1;
                for (int i = 0; i < nbrs.size(); ++i) {
                    for (int j = i + 1; j < nbrs.size(); ++j) {
                        if (adj[nbrs[i]].find(nbrs[j]) == adj[nbrs[i]].end()) {
                            u = nbrs[i];
                            w = nbrs[j];
                            break;
                        }
                    }
                    if (u != -1) break;
                }

                par[w] = u;
                ops.pb({2, curr_v, u, w});

                for (int x : adj[curr_v]) {
                    adj[x].erase(curr_v);
                }
                adj[curr_v].clear();

                active[w] = false;
                cnt--;

                for (int x : adj[w])
                {
                    if(x != u)
                    {
                        adj[x].erase(w);
                        adj[x].in(u);
                        adj[u].in(x);
                    }
                }
                adj[w].clear();
            }
        }

        function<int(int)> find_set = [&](int i) {
            return par[i] == i ? i : par[i] = find_set(par[i]);
        };

        vector<int> color(n + 1, 0);
        for (int i = (int)ops.size() - 1; i >= 0; i--)
        {
            int type = get<0>(ops[i]);
            int node = get<1>(ops[i]);

            vector<bool> used(6, false);
            for (int x : orig_adj[node])
            {
                int rx = find_set(x);
                if(color[rx] != 0) used[color[rx]] = true;
            }

            for (int c = 1; c <= 5; c++)
            {
                if(!used[c])
                {
                    color[node] = c;
                    break;
                }
            }
        }
        string S = "";
        for(int i = 1; i <= n; i++) S += to_string(color[find_set(i)]);
        return S;
    }
}

namespace personB {
    vector<int> Bob(int n, const vector<int>& W, const string& S) 
    {
        long long sum[6] = {0}; 
        for (int i = 0; i < n; ++i)
        {
            int c = S[i] - '0';
            sum[c] += W[i];
        }
        int best_c = 1;
        for(int c = 2; c <= 5; ++c) {
            if (sum[c] > sum[best_c]) best_c = c;
        }
        
        vector<int> res;
        for(int i = 0; i < n; ++i)
        {
            if (S[i] - '0' == best_c) {
                res.pb(i + 1);
            }
        }
        return res;
    }
}