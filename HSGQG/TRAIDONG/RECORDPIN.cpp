#include<bits/stdc++.h>
#define ll long long
#define task "RECORDPIN"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

const int N = 105;
const ll MOD = 1e9+7;
string A,B;
int n,k;
ll dp[105][12][12];

ll f(string &s,int i,bool tight,int val,int pre_max)
{
    if(i<0)
    {
        if(val == k) return 1;
        else return 0;
    }
    if(dp[i][val][pre_max] != -1 && tight == false) return dp[i][val][pre_max]%MOD;
    int lim = 9;
    if(tight==true) lim = s[i]-'0';
    bool n_tight;
    ll ans = 0;
    for(int d=0;d<=lim;d++)
    {
        if(d == s[i]-'0' && tight == true) n_tight = true;
        else n_tight = false;
        if(d > pre_max && val+1 <= k) ans = ans%MOD + f(s,i-1,n_tight,val+1,d)%MOD;
        else if(d <= pre_max) ans = ans%MOD + f(s,i-1,n_tight,val,pre_max)%MOD;   
    }
    if(tight == false) dp[i][val][pre_max] = ans%MOD;
    return ans;
}

void erase_zero(string &S)
{
    int i = 0;
    while(S[i] == 0) i++;
    if(i==0 && S[i]!=0) S = S;
    else S =  S.substr(i+1,S.size()-(i+1)+1);
    
}

void solve()
{
    cin>>n>>k;
    cin>>A>>B;
    //cout<<A<<'\n'<<B<<'\n';
    memset(dp,-1,sizeof(dp));
    reverse(A.begin(),A.end());
    reverse(B.begin(),B.end());
    ll r = f(B,B.size()-1,1,0,-1);
    ll l = f(A,A.size()-1,1,0,-1);
    int pre_max = -1;
    int pos = 0;
    for(int i=(int)A.size()-1;i>=0;i--)
    {
        if(A[i]-'0' > pre_max) 
        {
            pos++;
            pre_max = max(pre_max,A[i]-'0');
        }
    }
    //cout<<l<<' '<<r<<'\n';
    cout<< (r - l + (pos == k) + MOD)%MOD;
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