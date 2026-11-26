#include<bits/stdc++.h>
#define ll long long
#define task "task"
#define fi first
#define se second
#define pb push_back
using namespace std;

const int N = 2e5+20;

int par[N];
int sz[N];
int n,m,num_q;
pair<int,int> a[N];
pair<int,int> q[N];
int l[N];
int res[N];
int r[N];

vector<int> at_mid[N];

int root(int u)
{
    if(u==par[u]) return u;
    else return par[u] = root(par[u]);
}

void ghep(int a,int b)
{
    a = root(a);
    b = root(b);
    if(a!=b)
    {
        if(sz[a] < sz[b]) swap(a,b);
        // sz[a] > sz[b]
        par[b] = a;
        sz[a] += sz[b];
    }
}


void solve()
{
    memset(res,-1,sizeof(res));
    cin>>n>>m>>num_q;
    for(int i=1;i<=m;i++) cin>>a[i].fi>>a[i].se;
    for(int i=1;i<=num_q;i++)
    {
        cin>>q[i].fi>>q[i].se;
        l[i] = 0;
        r[i] = m;
    }   
    
    while(true)
    {
        bool more = false;
        
        
        for(int i=0;i<=m;i++) at_mid[i].clear();
        for(int i=1;i<=num_q;i++)
        {
            int mid = l[i] + (r[i]-l[i])/2;
            if(l[i] <= r[i])
            {
                at_mid[mid].pb(i);
                more = true;
            }
        }
        if(more == false) break;

        for(int i=1;i<=n;i++)
        {
            sz[i] = 1;
            par[i] = i;
        }

        for(int i=0;i<=m;i++)
        {
            if(i>0) ghep(a[i].fi,a[i].se);
            for(int j : at_mid[i])
            {
                if(root(q[j].fi) == root(q[j].se))
                {
                    res[j] = i;
                    r[j] = i-1;
                }else l[j] = i+1;
            }
        }
    }
    for(int i=1;i<=num_q;i++) cout<<res[i]<<'\n';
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