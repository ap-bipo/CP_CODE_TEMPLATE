#include<bits/stdc++.h>
#define ll long long
#define task "RUNRANK"
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;


const int N = 85;
const ll LIM = 1e18;
ll dp[N][12][12][12];
string res = "";
int n;
ll Q;

ll f(int i,string &L,string &R,bool tightL,bool tightR,int val,int cur_len,int last_len)
{
    if(i<0) return (cur_len>=last_len);
    if(dp[i][val][cur_len][last_len] != -1 && tightL == false && tightR == false) return dp[i][val][cur_len][last_len];
    int l = ((tightL == true) ? L[i]-'0' : 0);
    int r = ((tightR == true) ? R[i]-'0' : 9);
    bool n_tightL,n_tightR;
    ll ans = 0;
    for(int d = l; d <= r; d++)
    {
        if(tightL == true && d==l) n_tightL = true;
        else n_tightL = false;
        if(tightR == true && d==r) n_tightR = true;
        else n_tightR = false;
        if(d>val) ans = min(LIM, ans + f(i-1,L,R,n_tightL,n_tightR,d,cur_len+1,last_len));
        else
        {
            if(cur_len < last_len) continue;
            ans = min(LIM, ans + f(i-1,L,R,n_tightL,n_tightR,d,1,cur_len));
        }
        if(ans < 0) ans = LIM;
    }
    if(tightL == false && tightR == false) dp[i][val][cur_len][last_len] = ans;
    return ans;
}

void trace(int i,string &L,string &R,bool tightL,bool tightR,int val,int cur_len,int last_len,ll Q)
{
    if(i<0) return ;
    int l = ((tightL == true) ? L[i]-'0' : 0);
    int r = ((tightR == true) ? R[i]-'0' : 9);
    bool n_tightL,n_tightR;
    for(int d=l; d<=r; d++)
    {
        if(tightL == true && d==l) n_tightL = true;
        else n_tightL = false;
        if(tightR == true && d==r) n_tightR = true;
        else n_tightR = false;
        ll cnt = 0;
        if(d>val) cnt += f(i-1,L,R,n_tightL,n_tightR,d,cur_len+1,last_len);
        else
        {
            if(cur_len < last_len) continue;
            cnt += f(i-1,L,R,n_tightL,n_tightR,d,1,cur_len);
        }
        if(cnt>=Q)
        {
            res += (char)(d+'0');
            if(d>val) trace(i-1,L,R,n_tightL,n_tightR,d,cur_len+1,last_len,Q);
            else trace(i-1,L,R,n_tightL,n_tightR,d,1,cur_len,Q);
            return ;
        }
        Q-=cnt;
    }
}

void solve()
{
    cin>>n>>Q;
    string A,B;
    cin>>A>>B;
    memset(dp,-1,sizeof(dp));
    reverse(A.begin(),A.end());
    reverse(B.begin(),B.end());
    if(f(n-1,A,B,1,1,0,0,0) < Q)
    {
        cout << -1;
        return;
    }
    trace(n-1,A,B,1,1,0,0,0,Q);
    cout<<res;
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