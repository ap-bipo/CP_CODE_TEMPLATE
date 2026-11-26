#include<bits/stdc++.h>
#define ll long long
#define task "task"
using namespace std;


namespace sub1
{
    bool check(int n){return n<=20;}
    void solve()
    {
        cout<<"SUB1";
    }
}

namespace sub2
{
    bool check(int n){return n<=10;}
    void solve()
    {
        cout<<"SUB2";
    }
}

void solve()
{
    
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