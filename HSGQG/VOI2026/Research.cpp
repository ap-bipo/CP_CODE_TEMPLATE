#include "recsearchlib.h"
#include<bits/stdc++.h>
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;

map<tuple<int,int,int,int>, int> f;

int query(int x1,int y1,int x2,int y2)
{
    if(x1>=x2 || y1>=y2) return 0;
    auto key=make_tuple(x1,y1,x2,y2);
    if(f.count(key)) return f[key];
    return f[key]=look_up(x1,y1,x2,y2);
}

struct Rect
{
    int x1,y1,x2,y2;
    bool operator<(const Rect& o) const {
        if(x1!=o.x1) return x1<o.x1;
        if(y1!=o.y1) return y1<o.y1;
        if(x2!=o.x2) return x2<o.x2;
        return y2<o.y2;
    }
};

bool check_giao(Rect a,Rect b)
{
    return max(a.x1,b.x1)<min(a.x2,b.x2) && max(a.y1,b.y1)<min(a.y2,b.y2);
}

void solve(int n)
{
    f.clear();
    int C=query(0,0,n,n);
    if(C==0) return;
    
    vector<int> XR(C),XL(C),YU(C),YD(C);
    
    int curr=0;
    for(int i=1;i<=C;i++)
    {
        int L=curr,R=n,ans=n;
        while(L<=R)
        {
            int mid=(L+R)>>1;
            if(query(0,0,mid,n)>=i)
            {
                ans=mid;
                R=mid-1;
            }
            else L=mid+1;
        }
        XR[i-1]=ans;
        curr=ans;
    }
    
    curr=0;
    for(int i=C;i>=1;i--)
    {
        int L=curr,R=n,ans=0;
        while(L<=R)
        {
            int mid=(L+R)>>1;
            if(query(mid,0,n,n)>=i)
            {
                ans=mid;
                L=mid+1;
            }
            else R=mid-1;
        }
        XL[C-i]=ans;
        curr=ans;
    }
    
    curr=0;
    for(int i=1;i<=C;i++)
    {
        int L=curr,R=n,ans=n;
        while(L<=R)
        {
            int mid=(L+R)>>1;
            if(query(0,0,n,mid)>=i)
            {
                ans=mid;
                R=mid-1;
            }
            else L=mid+1;
        }
        YU[i-1]=ans;
        curr=ans;
    }
    
    curr=0;
    for(int i=C;i>=1;i--)
    {
        int L=curr,R=n,ans=0;
        while(L<=R)
        {
            int mid=(L+R)>>1;
            if(query(0,mid,n,n)>=i)
            {
                ans=mid;
                L=mid+1;
            }
            else R=mid-1;
        }
        YD[C-i]=ans;
        curr=ans;
    }
    
    vector<int> p_XR(C),p_YD(C),p_YU(C);
    iota(p_XR.begin(),p_XR.end(),0);
    iota(p_YD.begin(),p_YD.end(),0);
    iota(p_YU.begin(),p_YU.end(),0);
    
    set<vector<Rect>> configs;
    
    do {
        do {
            do {
                bool ok=true;
                vector<Rect> rects(C);
                for(int i=0;i<C;i++)
                {
                    rects[i]={XL[i],YD[p_YD[i]],XR[p_XR[i]],YU[p_YU[i]]};
                    if(rects[i].x1>=rects[i].x2 || rects[i].y1>=rects[i].y2)
                    {
                        ok=false;
                        break;
                    }
                }
                if(!ok) continue;
                
                for(int i=0;i<C;i++)
                {
                    for(int j=i+1;j<C;j++)
                    {
                        if(check_giao(rects[i],rects[j]))
                        {
                            ok=false;
                            break;
                        }
                    }
                }
                
                if(ok==true)
                {
                    vector<Rect> tmp=rects;
                    sort(tmp.begin(),tmp.end());
                    configs.in(tmp); // Tận dụng define in insert của bạn
                }
            } while(next_permutation(p_YU.begin(),p_YU.end()));
        } while(next_permutation(p_YD.begin(),p_YD.end()));
    } while(next_permutation(p_XR.begin(),p_XR.end()));
    
    for(auto cfg:configs)
    {
        bool ok=true;
        for(auto r:cfg)
        {
            if(query(r.x1,r.y1,r.x2,r.y2)!=1)
            {
                ok=false;
                break;
            }
        }
        if(ok==true)
        {
            for(auto r:cfg) find_rec(r.x1,r.y1,r.x2,r.y2);
            return;
        }
    }
}

void search_rectangle(int n,int subtask)
{
    solve(n);
}