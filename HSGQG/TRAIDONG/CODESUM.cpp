#include<bits/stdc++.h>
#define ll long long
#define task "CODESUM"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

const int N = 505;
const ll MOD = 1e9+7;
string A,B;
int n,k;
ll w[N];

void sang()
{
    w[0] = 1;
    for(int i=1;i<N;i++) w[i] = (w[i-1]*10%MOD + 1)%MOD;
}

struct node
{
    int cnt;
    ll sum;
    node(int _a = -1,ll _b = 0) : cnt(_a),sum(_b){}
};

node dp[505][60][12][12];

node f(string &s, int i, bool tight, int val, int pre_val_1, int pre_val_2)
{
    if(i < 0)
    {
        if(val == k) return node(1,0);
        else return node(0,0);
    }
    if(dp[i][val][pre_val_1][pre_val_2].cnt != -1 && tight == false) return dp[i][val][pre_val_1][pre_val_2];
    bool n_tight;
    int lim = 9;
    if(tight == true) lim = s[i] - '0';
    node ans(0,0);
    for(int d = 0; d <= lim; d++)
    {
        if(tight == true && d == s[i] - '0') n_tight = true;
        else n_tight = false;
        node nxt(0,0);
        if(d == pre_val_1) nxt = f(s, i - 1, n_tight, val, pre_val_1, pre_val_2);
        else 
        {
            if(pre_val_1 == 10 || pre_val_2 == 10)
            {
                nxt = f(s, i - 1, n_tight, val, d, pre_val_1);
            }
            else if(pre_val_1 > d && pre_val_1 > pre_val_2)
            {
                if(val + 1 <= k) nxt = f(s, i - 1, n_tight, val + 1, d, pre_val_1);
            }
            else nxt = f(s, i - 1, n_tight, val, d, pre_val_1);
        }
        if(nxt.cnt > 0)
        {
            ans.cnt = (ans.cnt + nxt.cnt%MOD)%MOD;
            ll contrib = 1LL * d * ((int)s.size() - i) % MOD * w[i] % MOD * nxt.cnt % MOD;
            ans.sum = (ans.sum + nxt.sum + contrib) % MOD;
        }
    }
    if(tight == false) dp[i][val][pre_val_1][pre_val_2] = ans;
    return ans;
}

bool subOne(string &a)
{
    int i = (int)a.size() - 1;
    while(i >= 0 && a[i] == '0')
    {
        a[i] = '9';
        i--;
    }
    if (i < 0) return false;
    a[i]--;
    return true;
}

void solve()
{
    cin>>n>>k;
    cin>>A>>B;
    reverse(B.begin(),B.end());
    node r = f(B,B.size()-1,1,0,10,10);
    node l(0,0);
    if(subOne(A))
    {
        reverse(A.begin(),A.end());
        l = f(A,A.size()-1,1,0,10,10);
    }
    cout<<(r.sum-l.sum+MOD)%MOD;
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
    sang();
    while(t--) solve();
}