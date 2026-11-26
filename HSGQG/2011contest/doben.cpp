#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define pb push_back
#define in insert
#define task "task"
using namespace std;

const int fa[10]={0,0,1,0,2,0,1,0,3,0};
const int fb[10]={0,0,0,1,0,0,1,0,0,2};
const int fc[10]={0,0,0,0,0,1,0,0,0,0};
const int fd[10]={0,0,0,0,0,0,0,1,0,0};

int id_map[31][21][11][11];
vector<Node> prdli;
ll max_num[11][4005];
int D[4005];
ll best_suff[4005][10][11];
ll pw10[12];

struct Node
{
    ll val;
    int a,b,c,d;
};

bool cmp(Node x,Node y)
{
    return x.val<y.val;
}

void dfs(int rem,int last_d,ll cur_num,ll cur_val,int a,int b,int c,int d)
{
    int id=id_map[a][b][c][d];
    if(id==-1)
    {
        id=prdli.size();
        prdli.pb({cur_val,a,b,c,d});
        id_map[a][b][c][d]=id;
    }
    if(cur_num>max_num[rem][id]) max_num[rem][id]=cur_num;
    if(rem==10) return;
    for(int dig=last_d;dig>=1;dig--)
    {
        dfs(rem+1,dig,cur_num*10+dig,cur_val*dig,a+fa[dig],b+fb[dig],c+fc[dig],d+fd[dig]);
    }
}

void init()
{
    memset(id_map,-1,sizeof(id_map));
    memset(max_num,-1,sizeof(max_num));
    memset(best_suff,-1,sizeof(best_suff));
    pw10[0]=1;
    for(int i=1;i<=11;i++) pw10[i]=pw10[i-1]*10;
    dfs(0,9,0,1,0,0,0,0);
    int m=prdli.size();
    vector<ll> old_max[10];
    for(int r=0;r<=9;r++)
    {
        old_max[r].resize(m);
        for(int i=0;i<m;i++) old_max[r][i]=max_num[r][i];
    }
    vector<int> old_idx(m);
    for(int i=0;i<m;i++) old_idx[i]=i;
    sort(prdli.begin(),prdli.end(),cmp);
    vector<int> remp(m);
    for(int i=0;i<m;i++)
    {
        int old_id=id_map[prdli[i].a][prdli[i].b][prdli[i].c][prdli[i].d];
        remp[old_id]=i;
        id_map[prdli[i].a][prdli[i].b][prdli[i].c][prdli[i].d]=i;
    }
    for(int r=0;r<=9;r++)
    {
        for(int i=0;i<m;i++) max_num[r][remp[i]]=old_max[r][i];
    }
    for(int i=0;i<m;i++)
    {
        ll v=prdli[i].val;
        if(v<10)
        {
            D[i]=0;
            continue;
        }
        int na=0,nb=0,nc=0,nd=0;
        bool zero=0;
        while(v>0)
        {
            int dig=v%10;
            if(dig==0)
            {
                zero=1;
                break;
            }
            na+=fa[dig];
            nb+=fb[dig];
            nc+=fc[dig];
            nd+=fd[dig];
            v/=10;
        }
        if(zero) D[i]=1;
        else D[i]=1+D[id_map[na][nb][nc][nd]];
    }
    for(int r=0;r<=9;r++)
    {
        vector<pair<int,ll>> valid_q;
        for(int q=0;q<m;q++)
        {
            if(max_num[r][q]!=-1) valid_q.pb({q,max_num[r][q]});
        }
        for(int p=0;p<m;p++)
        {
            for(int j=0;j<(int)valid_q.size();j++)
            {
                int q=valid_q[j].fi;
                ll suf=valid_q[j].se;
                int idx=id_map[prdli[p].a+prdli[q].a][prdli[p].b+prdli[q].b][prdli[p].c+prdli[q].c][prdli[p].d+prdli[q].d];
                if(idx==-1) continue;
                int k=1+D[idx];
                if(suf>best_suff[p][r][k]) best_suff[p][r][k]=suf;
            }
        }
    }
}

int calc_D(ll x)
{
    int res=0;
    while(x>=10)
    {
        ll p=1;
        while(x>0)
        {
            p*=x%10;
            x/=10;
        }
        x=p;
        res++;
    }
    return res;
}

void solve()
{
    init();
    ll n;
    while(cin>>n)
    {
        int best_k=calc_D(n-1);
        ll best_ans=n-1;
        string s=to_string(n);
        int len=s.size();
        int id1=id_map[0][0][0][0];
        if(len-1>=2)
        {
            for(int k=2;k<=9;k++)
            {
                ll cand=best_suff[id1][len-1][k];
                if(cand!=-1&&(k>best_k||(k==best_k&&cand>best_ans)))
                {
                    best_k=k;
                    best_ans=cand;
                }
            }
        }
        ll pref=0;
        int a=0,b=0,c=0,d=0;
        for(int i=0;i<len;i++)
        {
            int lim=s[i]-'0';
            int rem=len-1-i;
            for(int dig=1;dig<lim;dig++)
            {
                int pid=id_map[a+fa[dig]][b+fb[dig]][c+fc[dig]][d+fd[dig]];
                for(int k=2;k<=9;k++)
                {
                    ll suf=best_suff[pid][rem][k];
                    if(suf!=-1)
                    {
                        ll cand=(pref*10+dig)*pw10[rem]+(rem==0?0:suf);
                        if(k>best_k||(k==best_k&&cand>best_ans))
                        {
                            best_k=k;
                            best_ans=cand;
                        }
                    }
                }
            }
            if(lim==0) break;
            pref=pref*10+lim;
            a+=fa[lim];
            b+=fb[lim];
            c+=fc[lim];
            d+=fd[lim];
        }
        cout<<best_ans<<'\n';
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