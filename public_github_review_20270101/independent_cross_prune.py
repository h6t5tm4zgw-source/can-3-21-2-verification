from pathlib import Path
from itertools import combinations,permutations,product
from collections import Counter
base=Path('..')
G=[tuple(map(int,l.split()))for l in (base/'round346_global3555_CP300/profiles4_full.tsv').read_text().splitlines()]
ban=set(map(int,(base/'round380_cp313/banned4_CP0313.tsv').read_text().split()))
def labeled(k,hists):
 P=[tuple(sum((1<<j)*(((i>>perm[j])&1)^fl[j])for j in range(k))for i in range(1<<k))for perm in permutations(range(k))for fl in product(range(2),repeat=k)]
 return {tuple(a[j]for j in p)for a in hists for p in P}
four=labeled(4,[h for i,h in enumerate(G)if i not in ban])
five=labeled(5,[tuple(map(int,l.split()[2:]))for l in (base/'round380_cp313/forbidden5_sources_CP0313.tsv').read_text().splitlines()])
def hist(rows,cols):
 a=[0]*(1<<len(cols))
 for r in rows:
  z=sum((1<<i)*((r>>c)&1)for i,c in enumerate(cols));a[z]+=1
 return tuple(a)
tested={int(l.split()[0])for l in Path('commander_replay/proof/result.log').read_text().splitlines()if l[:1].isdigit()}
expected={int(i):(int(k),r,int(w))for i,k,r,w in (l.split()for l in Path('cross_prune_results.tsv').read_text().splitlines())}
assert set(tested)==set(expected) and len(tested)==11230
cnt=Counter()
for i,l in enumerate(Path('commander_replay/proof/cores').read_text().splitlines(),1):
 if i not in tested:continue
 rows=tuple(map(int,l.split()[1:]));k=rows[-1].bit_length();reason='survivor'
 # Reproduce ordering of the primary pair loops, then check all 4/5 subsets independently.
 for cols in combinations(range(k),2):
  a=sorted(hist(rows,cols))
  if a[0]<3:reason='cell2';break
  if a==[3,5,5,5]:reason='3555';break
 if reason=='survivor' and any(hist(rows,c)not in four for c in combinations(range(k),4)):reason='four_profile'
 if reason=='survivor' and any(hist(rows,c)in five for c in combinations(range(k),5)):reason='five_profile'
 assert (k,reason)==expected[i][:2],(i,k,reason,expected[i])
 # Validate primary witness subset separately.
 if reason!='survivor':
  cols=tuple(j for j in range(k)if expected[i][2]>>j&1)
  a=hist(rows,cols)
  if reason=='cell2':assert min(a)<3
  if reason=='3555':assert sorted(a)==[3,5,5,5]
  if reason=='four_profile':assert a not in four
  if reason=='five_profile':assert a in five
 cnt[reason]+=1
print('independent direct row tuple check matches',len(expected),'all labeled tables',len(four),len(five),dict(cnt))
