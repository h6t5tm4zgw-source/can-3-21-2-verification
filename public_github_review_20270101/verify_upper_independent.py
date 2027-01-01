from itertools import combinations,product
from pathlib import Path
rows=[tuple(map(int,l.split()))for l in Path('commander/proof/upper.txt').read_text().splitlines()]
assert len(rows)==19 and all(len(r)==22 and set(r)<={0,1}for r in rows)
for k in (21,22):
 counts=0
 for abc in combinations(range(k),3):
  patterns={tuple(row[j]for j in abc)for row in rows}
  assert patterns==set(product((0,1),repeat=3))
  counts+=1
 print(f'19 x {k}: {counts} triples, {8*counts} conditions PASS')
