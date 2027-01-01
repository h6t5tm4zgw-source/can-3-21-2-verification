from pathlib import Path
from collections import Counter
import subprocess,sys
p=Path(__file__).resolve().parents[1]/'public_github_review_20270101'
def table(f):
 return [x.split() for x in f.read_text().splitlines() if x.strip()]
r=table(p/'cross_prune_results.tsv')
ids={int(a[0]) for a in r}
assert len(r)==len(ids)==11230
print('projection counts:',Counter(a[2] for a in r))
def read_blocks(name):
 out={}
 for f in (p/name).glob('block_*.log'):
  for v in table(f):
   assert len(v)==5 and v[-1]=='ZERO', (f,v)
   i,k,n,c=map(int,v[:4]);assert i not in out
   out[i]=(k,n,c)
 return out
a=read_blocks('independent_blocks');b=read_blocks('recheck_blocks')
assert len(a)==len(b)==2668 and a.keys()==b.keys()
assert all(a[i][:2]==b[i][:2] for i in a)
assert set(a)=={int(v[0]) for v in r if v[2]=='survivor'}
assert ids=={int(v[0]) for v in table(p/'commander_replay/proof/result.log')}
assert Counter(v[2] for v in r)=={'3555':6476,'survivor':2668,'cell2':1776,'four_profile':290,'five_profile':20}
assert sum(v[2] for v in a.values())==8354990
assert sum(v[2] for v in b.values())==33024357
print('2668 dual searches: all ZERO; candidate counts agree; no missing/duplicate records among the two runs')
subprocess.run([sys.executable,'verify_upper_independent.py'],cwd=p,check=True)
