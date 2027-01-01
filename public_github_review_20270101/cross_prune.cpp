#include <bits/stdc++.h>
using namespace std;using U64=uint64_t;using Q=__uint128_t;
struct H{size_t operator()(Q z)const{return (uint64_t)(z>>64)*0x9e3779b97f4a7c15ULL^(uint64_t)z;}};
template<int K>auto trans(){vector<array<int,1<<K>> out;array<int,K> p{};iota(p.begin(),p.end(),0);do{for(int f=0;f<(1<<K);f++){array<int,1<<K>a{};for(int i=0;i<(1<<K);i++){int z=f;for(int k=0;k<K;k++)z^=((i>>p[k])&1)<<k;a[i]=z;}out.push_back(a);}}while(next_permutation(p.begin(),p.end()));return out;}
template<class T,int N> T enc(const array<int,N>&a){T z=0;for(int x:a)z=(z<<4)|x;return z;}
template<int K, class T> T code(const vector<int>& rows,const vector<int>& selected){array<int,1<<K>a{};for(int r:rows){int z=0;for(int i=0;i<K;i++)z|=((r>>selected[i])&1)<<i;a[z]++;}return enc<T,1<<K>(a);}
int main(){
 string root="../"; // run from public_github_review_20270101
 vector<array<int,16>> G;array<int,16>g;ifstream f(root+"round346_global3555_CP300/profiles4_full.tsv");while(f>>g[0]){for(int i=1;i<16;i++)f>>g[i];G.push_back(g);}
 set<int>b;int t;ifstream bf(root+"round380_cp313/banned4_CP0313.tsv");while(bf>>t)b.insert(t);
 auto p4=trans<4>();unordered_set<U64> allowed;for(int i=0;i<(int)G.size();i++)if(!b.count(i))for(auto&p:p4){array<int,16> a{};for(int j=0;j<16;j++)a[j]=G[i][p[j]];allowed.insert(enc<U64,16>(a));}
 auto p5=trans<5>();unordered_set<Q,H> ban5;ifstream ff(root+"round380_cp313/forbidden5_sources_CP0313.tsv");int r,m;array<int,32> a;while(ff>>r>>m){for(int&x:a)ff>>x;for(auto&p:p5){array<int,32>h;for(int j=0;j<32;j++)h[j]=a[p[j]];ban5.insert(enc<Q,32>(h));}}
 set<int> tested;ifstream tf("commander_replay/proof/result.log");string line;while(getline(tf,line)){istringstream s(line);int i;if(s>>i)tested.insert(i);}
 assert(tested.size()==11230);
 ifstream cf("commander_replay/proof/cores");ofstream of("cross_prune_results.tsv");int id=0,flag;map<string,int> counts;map<pair<int,string>,int> cross;
 while(cf>>flag){vector<int>rows(18);for(int &x:rows)cf>>x;id++;if(!tested.count(id))continue;int k=__builtin_popcount(rows.back());string reason="survivor";int witness=0;
  for(int i=0;i<k&&reason=="survivor";i++)for(int j=i+1;j<k;j++){array<int,4>h{};for(int x:rows)h[((x>>i)&1)|(((x>>j)&1)<<1)]++;sort(h.begin(),h.end());if(h[0]<3){reason="cell2";witness=(1<<i)|(1<<j);break;}if(h==array<int,4>{3,5,5,5}){reason="3555";witness=(1<<i)|(1<<j);break;}}
  if(reason=="survivor")for(int mask=1;mask<(1<<k);mask++)if(__builtin_popcount(mask)==4){vector<int>select;for(int i=0;i<k;i++)if(mask>>i&1)select.push_back(i);if(!allowed.count(code<4,U64>(rows,select))){reason="four_profile";witness=mask;break;}}
  if(reason=="survivor")for(int mask=1;mask<(1<<k);mask++)if(__builtin_popcount(mask)==5){vector<int>select;for(int i=0;i<k;i++)if(mask>>i&1)select.push_back(i);if(ban5.count(code<5,Q>(rows,select))){reason="five_profile";witness=mask;break;}}
  counts[reason]++;cross[{k,reason}]++;of<<id<<'\t'<<k<<'\t'<<reason<<'\t'<<witness<<'\n';
 }
 assert(id==20107);cerr<<"allowed4 "<<allowed.size()<<" forbidden5 "<<ban5.size()<<" tested "<<tested.size()<<endl;
 for(auto [r,n]:counts)cout<<r<<" "<<n<<endl;
 for(auto [p,n]:cross)cout<<p.first<<" "<<p.second<<" "<<n<<endl;
}
