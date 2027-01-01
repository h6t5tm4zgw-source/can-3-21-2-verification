#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;
using M=uint32_t;using K4=uint64_t;using K5=__uint128_t;constexpr M universe=262143;
struct QHash{size_t operator()(K5 k)const{return size_t(k)^size_t(k>>64)*13787848793156543929ULL;}};
unordered_set<K4> good4;unordered_set<K5,QHash> bad5;
int weight(M v){return __builtin_popcount(v);}
template<class T,int N>T ordered(const array<int,N>&h){T code=0;for(int v:h)code=code*16+v;return code;}
template<int C,class T,class Store>void allLabels(const vector<array<int,1<<C>>&h,Store &lookup){
 array<int,C>perm; iota(perm.begin(),perm.end(),0);
 do{for(int flip=0;flip<(1<<C);flip++){array<int,1<<C>inv{};for(int i=0;i<(1<<C);i++){int j=0;for(int z=0;z<C;z++)j|=(((i>>perm[z])&1)^((flip>>z)&1))<<z;inv[i]=j;}
  for(auto &v:h){array<int,1<<C>a{};for(int i=0;i<(1<<C);i++)a[inv[i]]=v[i];lookup.insert(ordered<T,1<<C>(a));}
 }}while(next_permutation(perm.begin(),perm.end()));
}
void init(){
 ifstream f("../round380_cp313/banned4_CP0313.tsv");set<int>bad;int x;while(f>>x)bad.insert(x);
 ifstream p("../round346_global3555_CP300/profiles4_full.tsv");vector<array<int,16>>h;array<int,16>v{};int i=0;while(p>>v[0]){for(int z=1;z<16;z++)p>>v[z];if(!bad.count(i))h.push_back(v);++i;}
 allLabels<4,K4>(h,good4);ifstream q("../round380_cp313/forbidden5_sources_CP0313.tsv");vector<array<int,32>>d;array<int,32>a{};int r,m;while(q>>r>>m){for(int &z:a)q>>z;d.push_back(a);}allLabels<5,K5>(d,bad5);assert(good4.size()==300056&&bad5.size()==142240);
}
bool validPair(M x,M y){
 int h=weight(x&y),a=weight(x)-h,b=weight(y)-h,c=18-h-a-b;
 if(min({h,a,b,c})<3)return false;
 return !((h==3)+(a==3)+(b==3)+(c==3)==1&&(h==5)+(a==5)+(b==5)+(c==5)==3);
}
bool covers(M a,M b,M c){
 for(int i=0;i<8;i++){
  M cells=(i&1?a:universe^a)&(i&2?b:universe^b)&(i&4?c:universe^c);
  if(cells==0)return false;
 }return true;
}
template<int N>array<M,N> partition(vector<M> a){array<M,N>out{};out[0]=universe;int count=1;for(M x:a){for(int i=count-1;i>=0;i--){M t=out[i];out[2*i]=t&~x;out[2*i+1]=t&x;}count*=2;}assert(count==N);return out;}
template<int N,class T>T appended(const array<M,N>&a,M x){array<int,N*2>h{};for(int i=0;i<N;i++){h[2*i]=weight(a[i]&~x);h[2*i+1]=weight(a[i]&x);}return ordered<T,N*2>(h);}
K4 appendedPair(const array<M,4>&a,M x,M y){array<int,16>h{};for(int i=0;i<4;i++){h[4*i]=weight(a[i]&~x&~y);h[4*i+1]=weight(a[i]&~x&y);h[4*i+2]=weight(a[i]&x&~y);h[4*i+3]=weight(a[i]&x&y);}return ordered<K4,16>(h);}
struct Run{
 vector<M> anchor,candidate; vector<vector<unsigned char>> graph;long long calls=0;bool cutoff=false;int target,extraAgree;chrono::steady_clock::time_point start;
 explicit Run(vector<M> c):anchor(move(c)),target(21-anchor.size()),extraAgree(anchor.size()<=6?0:9-anchor.size()),start(chrono::steady_clock::now()){}
 void enumerate(){
  int n=anchor.size();vector<array<M,4>>pairs;vector<array<M,8>>triples;vector<array<M,16>>quads;
  for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){pairs.push_back(partition<4>({anchor[a],anchor[b]}));for(int c=b+1;c<n;c++){triples.push_back(partition<8>({anchor[a],anchor[b],anchor[c]}));for(int d=c+1;d<n;d++)quads.push_back(partition<16>({anchor[a],anchor[b],anchor[c],anchor[d]}));}}
  // Enumerate combinations of 8,9,10 positions in 17 free rows (rather than scan masks).
  for(int w=8;w<=10;w++){
   M x=(1u<<w)-1;while(x<(1u<<17)){
    bool ok=extraAgree||bool(x&(1u<<16));
    for(M a:anchor)if(ok&&!validPair(a,x))ok=false;
    for(auto &p:pairs){if(!ok)break;for(M c:p)if(!(c&x)||!(c&~x)){ok=false;break;}}
    for(auto &p:triples)if(ok&&!good4.count(appended<8,K4>(p,x)))ok=false;
    for(auto &p:quads)if(ok&&bad5.count(appended<16,K5>(p,x)))ok=false;
    if(ok)candidate.push_back(x);
    M low=x&-x,r=x+low;x=(((r^x)>>2)/low)|r;
   }
  }
  sort(candidate.begin(),candidate.end());int ncan=candidate.size();graph.assign(ncan,vector<unsigned char>(ncan,0));
  for(int i=0;i<ncan;i++)for(int j=i+1;j<ncan;j++){
   M x=candidate[i],y=candidate[j];bool ok=validPair(x,y);
   for(M a:anchor)if(ok&&!covers(a,x,y))ok=false;
   for(auto&p:pairs)if(ok&&!good4.count(appendedPair(p,x,y)))ok=false;
   graph[i][j]=graph[j][i]=ok;
  }
 }
 bool adjacent(int a,int b,const vector<int>&fixed)const{
  if(!graph[a][b])return false;
  for(int h:fixed)if(!covers(candidate[a],candidate[b],candidate[h]))return false;
  return true;
 }
 bool go(vector<int> p,vector<int>&fixed,int agree){
  if(fixed.size()==size_t(target))return true;
  ++calls;if(calls>2000000||((calls&4095)==0&&chrono::duration<double>(chrono::steady_clock::now()-start).count()>30)){cutoff=true;return false;}
  const int rem=target-fixed.size();if(int(p.size())<rem)return false;
  // Different branch method: remove rem-1 verified independent sets from a copy.
  // Every qualifying clique has a vertex in the remainder.
  vector<int> rest=p;
  for(int c=0;c<rem-1;c++){
   vector<int>group,next;for(int v:rest){bool can=true;for(int u:group)if(adjacent(v,u,fixed)){can=false;break;}if(can)group.push_back(v);else next.push_back(v);}rest=move(next);if(rest.empty())return false;
  }
  for(int v:rest){
   p.erase(remove(p.begin(),p.end(),v),p.end());
   int newAgree=agree+int(!(candidate[v]&(1u<<16)));if(newAgree>extraAgree)continue;
   vector<int>next;for(int u:p)if(adjacent(v,u,fixed))next.push_back(u);if(int(next.size())<rem-1)continue;
   fixed.push_back(v);if(go(move(next),fixed,newAgree))return true;fixed.pop_back();if(cutoff)return false;
  }
  return false;
 }
};
int main(int argc,char**argv){assert(argc==3);init();ifstream r("cross_prune_results.tsv");int id,k,w;string reason;vector<int> ids;while(r>>id>>k>>reason>>w)if(reason=="survivor")ids.push_back(id);assert(ids.size()==2668);set<int>wanted;int lo=atoi(argv[1]),hi=atoi(argv[2]);for(int i=lo;i<hi&&i<(int)ids.size();i++)wanted.insert(ids[i]);
 ifstream f("commander_replay/proof/cores");int flag,num=0;while(f>>flag){++num;array<int,18>rows{};for(int &x:rows)f>>x;if(!wanted.count(num))continue;int k=weight(rows[17]);vector<M>anchor(k);for(int c=0;c<k;c++)for(int r=0;r<18;r++)if(rows[r]>>c&1)anchor[c]|=1u<<r;Run solver(anchor);solver.enumerate();vector<int>p(solver.candidate.size());iota(p.begin(),p.end(),0);vector<int>deg(p.size());for(int i:p)deg[i]=accumulate(solver.graph[i].begin(),solver.graph[i].end(),0);sort(p.begin(),p.end(),[&](int a,int b){return deg[a]!=deg[b]?deg[a]<deg[b]:a>b;});vector<int>fixed;bool hit=solver.go(p,fixed,0);cout<<num<<" "<<k<<" "<<p.size()<<" "<<solver.calls<<" "<<(hit?"SURVIVOR":solver.cutoff?"UNKNOWN":"ZERO")<<endl;if(hit)return 1;}
}
