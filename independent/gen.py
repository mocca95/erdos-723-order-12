from itertools import combinations

if not __debug__:
    raise RuntimeError("Run Python without -O so checks are enabled")

for d in [2,3]:
 m={63^(3<<(2*i)):1 for i in range(d)}
 for k in range(3,-1,-1):
  for t in combinations(range(6),k):
   s=sum(1<<j for j in t)
   m[s]=[40,13,4,1][k]-sum(q for x,q in m.items() if x&s==s)
 p=[x for x in sorted(m,reverse=True) for _ in range(m[x])]
 for k in range(4):
  for s in combinations(range(6),k):
   assert sum(all(a>>i & 1 for i in s) for a in p)==[40,13,4,1][k]
 rows=[]
 for q in combinations(range(40),4):
  a,b,c,e=(p[i] for i in q)
  if (a|b|c|e)==63 and (a&b|a&c|a&e|b&c|b&e|c&e)==(a&b&c&e):
   rows.append(q)
 print(d,len(rows))
 fixed=[]
 for u in m:
  if m[u]<2: continue
  repeated=[i for i in range(40) if p[i]==u]
  for x in range(40):
   if m[p[x]]!=1: continue
   allowed=[q for q in rows if x in q and repeated[0] in q]
   if len(allowed)==len(repeated) and all(all(m[p[i]]==1 or i==repeated[0] for i in q) for q in allowed):
    print('fix',u,p[x], [[p[i] for i in q] for q in allowed])
    for y,q in zip(repeated,allowed):
     qy=tuple(sorted(y if i==repeated[0] else i for i in q))
     assert qy in rows
     fixed.append(qy)
    break
  else: raise Exception
 valid=[q for q in rows if all(len(set(q)&set(x))<2 or x==q for x in fixed)]
 assert set(fixed)<=set(valid)
 with open('tmp/d%d.dat'%d,'w') as f:
  print(*p,file=f)
  print(len(valid),file=f)
  for q in valid: print(*q,file=f)
