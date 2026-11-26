#include<bits/stdc++.h>
#define ll long long
#define task "MO"
using namespace std;

const int N = 1e5+20;

int n,ques,k;
int BLOCK;
int a[N];
int res[N];
int cnt[(1<<20) + 5];

struct query
{
    int l,r,id;
} q[N];

bool cmp(query x,query y)
{
    if(x.l / BLOCK != y.l / BLOCK) return x.l < y.l;
    return (x.l / BLOCK & 1) ? x.r > y.r : x.r < y.r;
}

void add(int &cur,int x)
{
    cur += cnt[x^k];
    cnt[x]++;
}

void del(int &cur,int x)
{
    cnt[x]--;
    cur -= cnt[x^k];
}

void solve()
{
    memset(cnt,0,sizeof(cnt));
    cin>>n>>ques>>k;
    BLOCK = max(1, (int) (n/sqrt(ques)));
    a[0] = 0;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        a[i] ^= a[i-1];
    }
    for(int i=1;i<=ques;i++)
    {
        cin>>q[i].l>>q[i].r;
        q[i].l--;
        q[i].id = i;
    }
    sort(q+1,q+1+ques,cmp);

    int L=1;
    int R=0;
    int cur_ans = 0;
    for(int i=1;i<=ques;i++)
    {   
        int l = q[i].l;
        int r = q[i].r;
        while(R<r) add(cur_ans,a[++R]);
        while(L>l) add(cur_ans,a[--L]);
        while(R>r) del(cur_ans,a[R--]);
        while(L<l) del(cur_ans,a[L++]);
        res[q[i].id] = cur_ans;
    }
    for(int i=1;i<=ques;i++) cout<<res[i]<<'\n';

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