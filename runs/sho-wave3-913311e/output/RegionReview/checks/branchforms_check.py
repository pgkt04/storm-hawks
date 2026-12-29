import csv,collections
C=collections.Counter
img=open('Storm Hawks Sky Race/dev/game/sho.exe','rb').read()
rd=lambda p:list(csv.DictReader(open(p,encoding='utf-8',newline=''),delimiter='\t',quoting=csv.QUOTE_NONE))
fam=rd(r'C:/Users/z/AppData/Local/Temp/swarm-sho-913311e-w3/output/BranchForms/families.tsv')
N='JO JNO JC JNC JZ JNZ JBE JA JS JNS JP JNP JL JGE JLE JG'.split()
c=C();al=C();first={};badt=0
for r in rd('runs/sho-wave2-913311e/derived/inventory/flow_sites.tsv'):
    if r['op']!='CBRANCH' or r['insn'] not in N: continue
    v=int(r['site_va'],16);o=v-0x400000
    if img[o]==0x0f: k='near';cc=img[o+1]-0x80;t=v+6+int.from_bytes(img[o+2:o+6],'little',signed=True)
    else: k='short';cc=img[o]-0x70;t=v+2+int.from_bytes(img[o+1:o+2],'little',signed=True)
    badt+= N[cc]!=r['insn'] or t!=int(r['target_va'],16)
    al[r['insn'],k]+=1
    if v>>16 in(0x40,0x47): c[r['insn'],k]+=1;first.setdefault(r['insn'],v)
def mask(f): return sum(bool(f(*(s>>i&1 for i in range(5))))<<s for s in range(32))
F=[lambda c,p,z,s,o:o,lambda c,p,z,s,o:c,lambda c,p,z,s,o:z,lambda c,p,z,s,o:c or z,lambda c,p,z,s,o:s,lambda c,p,z,s,o:p,lambda c,p,z,s,o:s!=o,lambda c,p,z,s,o:z or s!=o]
ok=True;agg=C()
for r in fam:
    agg[r['mnemonic'],'short']+=int(r['short']);agg[r['mnemonic'],'near']+=int(r['near'])
    i=N.index(r['mnemonic']);m=mask(F[i>>1])^(0xffffffff if i&1 else 0)
    if m!=int(r['synthetic_mask'],16): ok=False;print('mask',r,hex(m))
    if r['first_va']!='-' and first[r['mnemonic']]!=int(r['first_va'],16): print('first',r)
d={k:(c[k],agg[k]) for k in set(c)|set(agg) if c[k]!=agg[k]}
print('masks',ok,'rows',len(fam),'count diffs',d,'total',sum(c.values()),'badt',badt,'all .text',sum(al.values()),'missing families in text',[n for n in N if not al[n,'short']+al[n,'near']],'JO/JNO',al['JO','short'],al['JO','near'],al['JNO','short'],al['JNO','near'])
