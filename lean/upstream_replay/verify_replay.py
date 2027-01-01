"""Check the supplied replay record, not the Lean proof itself."""
from pathlib import Path
import re,csv
p=Path(__file__).resolve().parent
seen=set()
for r in csv.DictReader((p/'log_counts.tsv').open(),delimiter='\t'):
    s=(p/'log-extracts'/r['log']).read_text()
    m=re.findall(r'^([A-Za-z0-9_]+) PASS$',s,re.M)
    assert len(m)==len(set(m))==int(r['unique_module_passes'])
    assert not seen.intersection(m)
    seen.update(m)
    assert r['whole_original_sha256'] in s
    for x in re.findall(r'depends on axioms: \[(.*?)\]',s):
        assert set(x.split(', ')) <= {'propext','Classical.choice','Quot.sound'}
assert len(seen)==1072
early=list(csv.DictReader((p/'interactive_early_stage.tsv').open(),delimiter='\t'))
assert len(early)==51 and all(x['status']=='PASS_REPORTED' for x in early)
assert not seen.intersection(x['module'] for x in early)
assert len({x['module'] for x in early})==51
s=(p/'log-extracts/bridge-phase8-mac(3).log').read_text()
assert set(re.findall(r'^B(\d+) PASS$',s,re.M))=={str(i) for i in range(190)}
assert 'Branches PASS' in s
assert 'SmallCell.Prices.minima : Minimum19 21 ∧ Minimum19 22' in s
assert "'SmallCell.Prices.minima' depends on axioms: [propext, Classical.choice, Quot.sound]" in s
assert 'FINAL THEOREM CHECK PASS' in s
assert '6cbf19b0b6760ccd1e1bc7748c068669bce0b11cbc1e702173a9931e23c0d7d9' in s
print('1072 distinct logged module passes; 51 additional interactive reports; final 190/190 batches; final theorem and standard axioms recorded.')
print('Record consistency only; run the upstream Lean proof to verify the mathematics.')
