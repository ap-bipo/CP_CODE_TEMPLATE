#include<bits/stdc++.h>
#define ll long long
#define task "K"
#define fi first
#define se second
using namespace std;

const int N = 1e3+2;
const int BASE = 55;
int n,h,w;
int X[N];
int S[N];
int E[N];
int idx[]={-1,0,1};


struct bird
{
    int x;
    int y;
    int v;
};

bool kt(int x,int y, int S_i, int E_i,int v)
{
    if(v + BASE < 0 || v + BASE > 115) return false;
    if(y>=0 && y<h && x>=0 && x<=n-1) 
    {
        if(S_i == -1 || E_i == -1) return true;
        if(S_i <= y && y <= E_i) return true;
        else return false;
    }else return false;
}

void solve()
{
    cin>>n>>h>>w;
    vector<vector<vector<bool>>> dp(n+2,vector<vector<bool>>(h+2, vector<bool>(120, false)));
    for(int i=0;i<=n;i++)
    {
        S[i] = -1;
        E[i] = -1;
    }
    for(int i=1;i<=w;i++) cin>>X[i];
    for(int i=1;i<=w;i++) cin>>S[X[i]];
    for(int i=1;i<=w;i++) cin>>E[X[i]];
    queue<bird> q;
    q.push({0,(int)h/2,0});
    dp[0][(int)h/2][0+BASE] = true;
    while(!q.empty())
    {
        bird u = q.front();
        q.pop();
        if(u.x == n-1) continue;
        //cout<<u.x<<' '<<u.y<<' '<<u.v<<'\n';
        
        for(int i=0;i<3;i++)
        {
            int n_v = u.v + idx[i];
            int n_y = u.y + n_v;
            int n_x = u.x+1;
            //cout<<n_x<<' '<<n_y<<' '<<n_v<<' '<<S[n_x]<<' '<<E[n_x]<<'\n';
            if(kt(n_x,n_y,S[n_x],E[n_x],n_v) == true)
            {
                if(dp[n_x][n_y][n_v+BASE] == false)
                {
                    dp[n_x][n_y][n_v+BASE] = true;
                    q.push({n_x,n_y,n_v});
                }
            }
        }
    }
    bool ans = false;
    for(int i=0;i<h;i++) for(int j=0;j<120;j++) ans |= dp[n-1][i][j];
    if(ans == true) cout<<"YES\n";
    else cout<<"NO\n";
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
    int t=1; cin>>t;
    while(t--) solve();
}