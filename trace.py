# Follows known colourings through a proof log. usage: trace.py LOG colouring.txt...
# A colouring lies in a unit if some renaming of its colours agrees with 1:0 and every decision of the unit.
# Every log line on the way is reported. A colouring whose units are all closed must have been counted as a solution on the way.
import sys
rec={}
for l in open(sys.argv[1]):
    if l.endswith('\n'):
        f=l.split();rec[f[1]]=(f[0],int(f[3]),f[6:] if f[0]=='S' else [])
def inside(K,u):
    m={K[0]:'0'};r={'0':K[0]}
    for d in ([] if u=='root' else u.split(',')):
        x,c=d.split(':');k=K[int(x)-1]
        if m.setdefault(k,c)!=c or r.setdefault(c,k)!=k:return False
    return True
bad=0
for fn in sys.argv[2:]:
    K=[l.strip() for l in open(fn) if l.strip()][0];st=['root'];found=opn=0;path=[]
    while st:
        u=st.pop()
        if u not in rec:opn+=1;path.append(('open',u));continue
        k,s,ch=rec[u];path.append((k,s,u));found+=s;st+=[c for c in ch if inside(K,c)]
    v='solutions logged on its path: %d'%found if found else 'not reached yet' if opn else 'LOST: all its units are closed with no solution'
    bad+=v.startswith('LOST');print(fn,len(K),v);[print('   ',*p) for p in path[1:]]
sys.exit(bad>0)
