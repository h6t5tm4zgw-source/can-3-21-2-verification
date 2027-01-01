#include <bits/stdc++.h>
using namespace std;using U=uint32_t;using W=uint64_t;using Q=__uint128_t;constexpr U ALL=(1u<<18)-1;
struct Hash{size_t operator()(Q z)const{return W(z>>64)*0x9e3779b97f4a7c15ULL^W(z);}};
template<int K>auto perms(){vector<array<int,1<<K>> out;array<int,K>p{};iota(p.begin(),p.end(),0);do{for(int f=0;f<(1<<K);f++){array<int,1<<K>a;for(int i=0;i<(1<<K);i++){int z=f;for(int k=0;k<K;k++)z^=((i>>p[k])&1)<<k;a[i]=z;}out.push_back(a);}}while(next_permutation(p.begin(),p.end()));return out;}
unordered_set<W> A4;unordered_set<Q,Hash> B5;
template<int N,class T> T encode(const array<int,N>&a,const array<int,N>&p){T z=0;for(int j:p)z=(z<<4)|a[j];return z;}
void tables(){vector<array<int,16>>G;array<int,16>a;ifstream in("../round346_global3555_CP300/profiles4_full.tsv");while(in>>a[0]){for(int i=1;i<16;i++)in>>a[i];G.push_back(a);}set<int>bad;int r;ifstream f("../round380_cp313/banned4_CP0313.tsv");while(f>>r)bad.insert(r);auto p=perms<4>();for(int i=0;i<(int)G.size();i++)if(!bad.count(i))for(auto&t:p)A4.insert(encode<16,W>(G[i],t));auto p5=perms<5>();int m;array<int,32>b;ifstream q("../round380_cp313/forbidden5_sources_CP0313.tsv");while(q>>r>>m){for(int&x:b)q>>x;for(auto&t:p5)B5.insert(encode<32,Q>(b,t));}assert(A4.size()==300056&&B5.size()==142240);}
int pop(U x){return __builtin_popcount(x);}
bool pairOK(U x,U y){array<int,4>a{pop(x&y),pop(x&~y),pop(y&~x),pop(ALL&~(x|y))};sort(a.begin(),a.end());return a[0]>=3&&a!=array<int,4>{3,5,5,5};}
bool triple(U x,U y,U z){for(U a:{x&y,x&~y,y&~x,ALL&~(x|y)})if(!(a&z)||!(a&~z))return false;return true;}
template<int K>array<U,1<<K> cells(const array<U,K>&v){array<U,1<<K>a;for(int i=0;i<(1<<K);i++){U x=ALL;for(int j=0;j<K;j++)x&=(i>>j&1)?v[j]:ALL^v[j];a[i]=x;}return a;}
template<int K,class T> T extendCode(const array<U,1<<K>&base,U x){T z=0;for(int bit=0;bit<2;bit++)for(U c:base)z=(z<<4)|pop(c&(bit?x:ALL^x));return z;}
W pairExtendCode(const array<U,4>&a,U x,U y){W z=0;for(int h=0;h<4;h++)for(U c:a)z=(z<<4)|pop(c&(h&1?x:ALL^x)&(h&2?y:ALL^y));return z;}
using V=vector<int>;using Bits=vector<W>;
struct Solver{
 vector<U> masks,anc;vector<Bits> E;vector<int>chosen;int k,need,maxagree;long long nodes=0,cap;bool timeout=false;chrono::steady_clock::time_point start;
 Solver(vector<U>a,long long c):anc(move(a)),k(anc.size()),need(21-k),maxagree(k<=6?0:9-k),cap(c),start(chrono::steady_clock::now()){}
 bool edge(int i,int j){return (E[i][j/64]>>(j%64))&1;}
 bool dfs(V P,int count,int agrees){++nodes;if(nodes>cap || ((nodes&4095)==0&&chrono::duration<double>(chrono::steady_clock::now()-start).count()>30)){timeout=true;return false;}if(count==need)return true;if((int)P.size()<need-count)return false;
  vector<V>groups;V order,colors;for(int v:P){int c=0;for(;c<(int)groups.size();c++){bool ok=true;for(int u:groups[c])if(edge(u,v)){ok=false;break;}if(ok)break;}if(c==(int)groups.size())groups.emplace_back();groups[c].push_back(v);}
  for(int c=0;c<(int)groups.size();c++)for(int v:groups[c]){order.push_back(v);colors.push_back(c+1);}
  vector<char>live(masks.size());for(int v:P)live[v]=1;
  for(int h=(int)order.size()-1;h>=0;h--){if(colors[h]<need-count)return false;int v=order[h];live[v]=0;int a=agrees+(!(masks[v]&(1u<<16)));if(a>maxagree)continue;V nxt;for(int u:P)if(live[u]&&edge(v,u)){bool ok=true;for(int l:chosen)if(!triple(masks[v],masks[u],masks[l])){ok=false;break;}if(ok)nxt.push_back(u);}
   if((int)nxt.size()<need-count-1)continue;chosen.push_back(v);if(dfs(move(nxt),count+1,a))return true;chosen.pop_back();if(timeout)return false;
  }return false;
 }
 void build(){vector<array<U,4>>p2;vector<array<U,8>>p3;vector<array<U,16>>p4;
   for(int i=0;i<k;i++)for(int j=0;j<i;j++){p2.push_back(cells<2>({anc[j],anc[i]}));for(int l=0;l<j;l++){p3.push_back(cells<3>({anc[l],anc[j],anc[i]}));for(int h=0;h<l;h++)p4.push_back(cells<4>({anc[h],anc[l],anc[j],anc[i]}));}}
   for(U x=0;x<(1u<<17);x++){if(pop(x)<8||pop(x)>10||(!maxagree&&!(x&(1u<<16))))continue;bool ok=true;for(U a:anc)if(!pairOK(x,a)){ok=false;break;}if(!ok)continue;
    for(auto &a:p2){for(U y:a)if(!(x&y)||!(y&~x)){ok=false;break;}if(!ok)break;}if(!ok)continue;
    for(auto &a:p3)if(!A4.count(extendCode<3,W>(a,x))){ok=false;break;}if(!ok)continue;
    for(auto &a:p4)if(B5.count(extendCode<4,Q>(a,x))){ok=false;break;}if(ok)masks.push_back(x);
   }
   int n=masks.size();E.assign(n,Bits((n+63)/64));for(int i=0;i<n;i++)for(int j=0;j<i;j++){U x=masks[i],y=masks[j];if(!pairOK(x,y))continue;bool ok=true;for(U a:anc)if(!triple(a,x,y)){ok=false;break;}if(!ok)continue;
    for(auto &a:p2)if(!A4.count(pairExtendCode(a,x,y))){ok=false;break;}if(!ok)continue;E[i][j/64]|=1ULL<<(j%64);E[j][i/64]|=1ULL<<(i%64);}
 }
};
int main(int argc,char**argv){assert(argc==3);tables();set<int>want;ifstream f("cross_prune_results.tsv");int id,k,w;string rs;vector<int> ids;while(f>>id>>k>>rs>>w)if(rs=="survivor")ids.push_back(id);assert(ids.size()==2668);int lo=atoi(argv[1]),hi=atoi(argv[2]);for(int i=lo;i<hi&&i<(int)ids.size();i++)want.insert(ids[i]);ifstream c("commander_replay/proof/cores");int fl,num=0;while(c>>fl){++num;vector<int>r(18);for(int&x:r)c>>x;if(!want.count(num))continue;int k=pop(r.back());vector<U>anchors(k);for(int j=0;j<k;j++)for(int i=0;i<18;i++)if(r[i]>>j&1)anchors[j]|=1u<<i;Solver s(anchors,2000000);s.build();V P(s.masks.size());iota(P.begin(),P.end(),0);sort(P.begin(),P.end(),[&](int a,int b){int x=0,y=0;for(W z:s.E[a])x+=__builtin_popcountll(z);for(W z:s.E[b])y+=__builtin_popcountll(z);return x!=y?x>y:a<b;});bool hit=s.dfs(P,0,0);cout<<num<<" "<<k<<" "<<P.size()<<" "<<s.nodes<<" "<<(hit?"SURVIVOR":s.timeout?"UNKNOWN":"ZERO")<<endl;if(hit){for(U x:anchors)cout<<x<<" ";for(int i:s.chosen)cout<<s.masks[i]<<" ";cout<<endl;return 1;}}}
