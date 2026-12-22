import sys,random
o=set()
for l in open(sys.argv[1]):
    if not l.endswith('\n'):continue
    f=l.split();o.discard(f[1])
    if f[0]=='S':o.update(f[6:])
p=sys.argv[2];L=sorted(u for u in o if u.startswith(p));random.seed(int(sys.argv[4]));print(len(L),file=sys.stderr);print('\n'.join(random.sample(L,min(len(L),int(sys.argv[3])))))
