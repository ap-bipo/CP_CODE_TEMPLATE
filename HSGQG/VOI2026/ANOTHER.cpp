#include<bits/stdc++.h>
#define pb push_back
#define in insert
#define task "ANOTHER"
#define fi first
#define se second
using namespace std;

const int N=5e5+20;

int n;
long long ans=0;
vector<pair<int,int>> adj[N];
int sz[N];
bool del[N];

int cnt_nodes[N*2];
long long sum_k[N*2];
int path_cnt[N*2];
vector<pair<int,int>> sub_list;
vector<int> mod_d;

void dfs_sz(int u,int p)
{
    sz[u]=1;
    for(int i=0;i<(int)adj[u].size();i++)
    {
        int v=adj[u][i].fi;
        if(v!=p && !del[v])
        {
            dfs_sz(v,u);
            sz[u]+=sz[v];
        }
    }
}

int get_centroid(int u,int p,int tot)
{
    for(int i=0;i<(int)adj[u].size();i++)
    {
        int v=adj[u][i].fi;
        if(v!=p && !del[v] && sz[v]>tot/2)
        {
            return get_centroid(v,u,tot);
        }
    }
    return u;
}

void dfs_collect(int u,int p,int cur_d)
{
    int k=path_cnt[cur_d+N];
    sub_list.pb({cur_d,k});
    path_cnt[cur_d+N]++;
    for(int i=0;i<(int)adj[u].size();i++)
    {
        int v=adj[u][i].fi;
        int w=adj[u][i].se;
        if(v!=p && !del[v])
        {
            dfs_collect(v,u,cur_d+w);
        }
    }
    path_cnt[cur_d+N]--;
}

void build(int u)
{
    dfs_sz(u,0);
    int c=get_centroid(u,0,sz[u]);
    del[c]=true;
    mod_d.clear();

    for(int i=0;i<(int)adj[c].size();i++)
    {
        int v=adj[c][i].fi;
        int w=adj[c][i].se;
        if(!del[v])
        {
            sub_list.clear();
            dfs_collect(v,c,w);
            for(int j=0;j<(int)sub_list.size();j++)
            {
                int d=sub_list[j].fi;
                int k=sub_list[j].se;
                ans+=1LL*k*cnt_nodes[-d+N];
                ans+=sum_k[-d+N];
                if(d==0)
                {
                    ans+=cnt_nodes[N];
                    ans+=k;
                }
            }
            for(int j=0;j<(int)sub_list.size();j++)
            {
                int d=sub_list[j].fi;
                int k=sub_list[j].se;
                cnt_nodes[d+N]++;
                sum_k[d+N]+=k;
                mod_d.pb(d+N);
            }
        }
    }

    for(int i=0;i<(int)mod_d.size();i++)
    {
        cnt_nodes[mod_d[i]]=0;
        sum_k[mod_d[i]]=0;
    }

    for(int i=0;i<(int)adj[c].size();i++)
    {
        int v=adj[c][i].fi;
        if(!del[v]) build(v);
    }
}

void solve()
{
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v,w;
        cin>>u>>v>>w;
        adj[u].pb({v,w});
        adj[v].pb({u,w});
    }
    build(1);
    cout<<ans<<'\n';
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