#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define in insert
#define fi first
#define se second
#define MASK(i) (1LL << (i))
#define c_bit(i) __builtin_popcountll(i)
#define bit(x, i) ((x) & MASK(i))
#define on(x, i) ((x) | MASK(i))
#define off(x, i) ((x) & ~MASK(i))
using namespace std;
const ll N=1e6+200;
const ll MOD=1e9+7;
const ll base=521;
struct Node{
	ll child[10];
	ll cnt=0;
	Node(){
		memset(child,-1,sizeof(child));
		cnt=0;
	}
} node[1000007];
ll root=0;
ll numnode=0;
ll res=0;
bool found=false;
void add(string s){
	ll p=root;
	for(ll i=0;i<s.size();i++){
		if(node[p].child[s[i]-'0']==-1){
			node[p].child[s[i]-'0']=++numnode;
		}
		p=node[p].child[s[i]-'0'];
		if(i==s.size()-1){
			node[numnode].cnt++;
		}
	}
}
void dfs(ll p,ll s){
	if(found==true){
		return ;
	}
	bool kt=true;
	s+=node[p].cnt;
	for(ll i=0;i<=9;i++){
		if(node[p].child[i]!=-1){
			kt=false;
			dfs(node[p].child[i],s);
		}
	}
	if(kt==true){
		if(s>1){
			cout<<"NO"<<"\n";
			found=true;
		}
		
	}
}
void solve(){
	ll n;
	cin>>n;
	
	for(ll i=0;i<=numnode;i++){
		node[i]=Node();
	}
	found=false;
	root=0;
	numnode=0;
	for(ll i=1;i<=n;i++){
		string s;
		cin>>s;
		add(s);
	}
	dfs(0,0);
	if(found==false){
		cout<<"YES"<<"\n";
	}
}
signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll t;
	cin>>t;
	while(t--){
		solve();
	}
}


