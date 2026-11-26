#include<bits/stdc++.h>
#define ll long long
#define task "RIDGECODE"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

const int N = 105;
const ll MOD = 1e9+7;
string A,B;
int n,k;
ll dp[505][60][12][12];

ll f(string &s,int i,bool tight,int val,int pre_val_1,int pre_val_2)
{
    if(i<0)
    {
        if(val == k) return 1;
        else return 0;
    }
    if(dp[i][val][pre_val_1][pre_val_2] != -1 && tight == false) return dp[i][val][pre_val_1][pre_val_2];
    bool n_tight;
    int lim = 9;
    if(tight == true) lim = s[i] - '0';
    ll ans = 0;
    for(int d=0; d<=lim; d++)
    {
        if(tight==true && d==s[i]-'0') n_tight = true;
        else n_tight = false; 
        if(d == pre_val_1) ans = (ans%MOD + f(s,i-1,n_tight,val,pre_val_1,pre_val_2))%MOD;
        else 
        {
            if(pre_val_1 == 10 || pre_val_2 == 10)
            {
                ans = (ans%MOD + f(s,i-1,n_tight,val,d,pre_val_1)%MOD)%MOD;
                continue;
            }
            if(pre_val_1 > d && pre_val_1 > pre_val_2)
            {
                if(val+1 <= k) ans = (ans%MOD + f(s,i-1,n_tight,val+1,d,pre_val_1)%MOD)%MOD;
            }
            else ans = (ans%MOD + f(s,i-1,n_tight,val,d,pre_val_1)%MOD)%MOD;
        }
    }
    if(tight == false) dp[i][val][pre_val_1][pre_val_2] = ans%MOD;
    return ans%MOD;
}

bool check(string &s)
{
    int pre_1 = -1;
    int pre_2 = -1;
    int pos = 0;
    for(char c : s)
    {
        if(c-'0' != pre_1)
        {
            if(pre_1 == -1)
            {
                pre_1 = c-'0';
                continue;
            }
            if(pre_2 == -1)
            {
                pre_2 = pre_1;
                pre_1 = c-'0';
                continue;
            }
            if(pre_1 > c-'0' && pre_1 > pre_2) pos++; 
            pre_2 = pre_1;
            pre_1 = c-'0';
        }
    }
    if(pos == k) return true;
    else return false;
}


void solve()
{
    cin>>n>>k;
    cin>>A>>B;
    memset(dp,-1,sizeof(dp));
    reverse(A.begin(),A.end());
    reverse(B.begin(),B.end());
    ll r = f(B,B.size()-1,1,0,10,10);
    ll l = f(A,A.size()-1,1,0,10,10);
    //cout<<l<<' '<<
    cout<<(r-l+check(A)+MOD)%MOD;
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