import sys,collections
top={};cpu=collections.Counter();opn=collections.Counter();first=True;openu=set();sub={}
rows=[]
for l in open(sys.argv[1]):
    if not l.endswith('\n'):continue
    f=l.split();k,u=f[0],f[1];t=float(f[4]);ch=f[6:] if k=='S' else []
    if first:
        first=False
        for c in ch:top[c]=c;opn[c]=1;openu.add(c)
        continue
    r=top.pop(u);openu.discard(u);cpu[r]+=t;opn[r]-=1;rows.append((r,u,k,t))
    for c in ch:top[c]=r;opn[r]+=1;openu.add(c)
for r,t in cpu.most_common(12):print(round(t),'open',opn[r],r)
big=cpu.most_common(1)[0][0]
if opn[big] or 1:
    n=len(big.split(','))
    print('open below',big);
    d=collections.Counter(len(u.split(','))-n for u in openu if u.startswith(big+','));print(sorted(d.items()))
    for u in sorted((u for u in openu if u.startswith(big+',')),key=len)[:25]:print('  ',u[len(big)+1:])
    # time by first decisions after the unit
    for depth in (1,2,3):
        c=collections.Counter()
        for r,u,k,t in rows:
            if r==big:c[','.join(u.split(',')[n:n+depth])]+=t
        print(depth,[(a,round(b)) for a,b in c.most_common(8)])
