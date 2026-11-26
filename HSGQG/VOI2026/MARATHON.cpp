#include<bits/stdc++.h>
#define pb push_back
#define in insert
#define task "MARATHON"
#define fi first
#define se second
using namespace std;

const int N=1e5+20;

struct Node{
    int id,r,c,L,R,x;
};

bool cmpR(const Node& u,const Node& v)
{
    if(u.R!=v.R) return u.R<v.R;
    return u.L>v.L;
}

bool cmp_r(const Node& u,const Node& v) { return u.r<v.r;}


int n,m;
int ans=0;
set<int> st;
Node a[N];
vector<Node> adj[N*2];

void solve()
{
    cin>>n>>m;
    for(int i=1;i<=m;i++)
    {
        cin>>a[i].r>>a[i].c;
        a[i].id=i;
        a[i].L=n+1-a[i].c;
        a[i].R=a[i].r;
        a[i].x=0;
    }
    sort(a+1,a+m+1,cmpR);
    for(int i=1;i<=n;i++) st.in(i);
    for(int i=1;i<=m;i++)
    {
        auto it=st.lower_bound(a[i].L);
        if(it!=st.end() && *it<=a[i].R)
        {
            a[i].x=*it;
            st.erase(it);
            ans++;
            adj[a[i].r+a[i].c].pb(a[i]);
        }
    }
    cout<<ans<<'\n';
    for(int i=1;i<=2*n;i++)
    {
        if(adj[i].empty()==true) continue;
        sort(adj[i].begin(),adj[i].end(),cmpR);
        vector<int> v;
        for(int j=0;j<(int)adj[i].size();j++) v.pb(adj[i][j].x);
        sort(v.begin(),v.end());
        for(int j=0;j<(int)adj[i].size();j++)
        {
            cout<<adj[i][j].id<<' '<<v[j]<<' '<<n+1-v[j]<<'\n';
        }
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