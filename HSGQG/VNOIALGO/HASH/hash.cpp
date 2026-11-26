#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define in insert
#define fi first
#define se second
using namespace std;
const ll N=5e6+200;
const ll base=31;
const ll MOD=25225019;
ll f[N];
ll p[N];
ll n;
void sang(){
	p[0]=1;
	for(ll i=1;i<N;i++){
		p[i]=p[i-1]%MOD*base%MOD;
		p[i]%=MOD;
	}
}
ll get(ll l,ll r){
	return (f[r]-f[l-1]*p[r-l+1]+MOD*MOD)%MOD;
}
bool kt(ll d){
	ll coso=get(1,d);
	for(ll i=1;i<=n;i+=d){
		if(get(i,i+d-1)!=coso&&i+d-1<=n){
			return false;
		}
	}
	if(n%d==0){
		return true;
	}else{
		ll len=n-((ll)n/d)*d;
		coso=get(1,len);
		ll last=n-len+1;
		ll op=get(last,last+len-1);
		if(op==coso){
			return true;
		}else{
			return false;
		}
	}
}
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	sang();
	memset(f,0,sizeof(f));
	string s;
	cin>>s;
	n=s.size();
	s='#'+s;
	for(ll i=1;i<=n;i++){
		f[i]=(f[i-1]*base+s[i]-'A'+1)%MOD;
	}
	string h="";
	for(ll i=1;i<=n;i++){
		h+=s[i];
		if(kt(i)==true){
			cout<<h;
			return 0;
		}
	}
}

