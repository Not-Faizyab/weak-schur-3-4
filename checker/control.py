# Positive control with 4 colours at N=368: fix a known colouring except for K random numbers, let the checked search finish the job,
# and compare its solutions with a plain backtracking count that uses only the definition. usage: control.py K ROUNDS WORKDIR colouring.txt...
import sys,random,subprocess,os
K,R,W=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3];tot=0;mx=0
def fits(s,y,n):
    L=sorted(s)
    for i,a in enumerate(L):
        for b in L[i+1:]:
            if a+b>=n:break
            c=y-a-b
            if c>b and c in s or y+a+b in s:return False
    return True
def brute(cls,free,n):
    # numbers that fit in a class now are the only candidates; then plain backtracking
    cand={y:[c for c in range(4) if fits(cls[c],y,n)] for y in free};order=sorted(free,key=lambda y:len(cand[y]));out=[]
    def rec(i,asg):
        if i==len(order):out.append(dict(asg));return
        y=order[i]
        for c in cand[y]:
            if fits(cls[c],y,n):
                cls[c].add(y);asg[y]=c;rec(i+1,asg);cls[c].discard(y);del asg[y]
    rec(0,{});return out
random.seed(int(os.environ.get('SEED','5')))
for r in range(R):
    f=random.choice(sys.argv[4:]);w=open(f).read().split()[0];n=len(w);m={w[0]:0}
    for x in w:m.setdefault(x,len(m))
    col=[m[x] for x in w]
    if r%2:lo=random.randint(1,n-60);pool=range(max(2,lo),lo+60)
    else:pool=range(2,n+1)
    free=set(random.sample(list(pool),K));fixed=[i for i in range(2,n+1) if i not in free];random.shuffle(fixed)
    # colours must appear in the order 0,1,2,3 only for the checker's naming of unused colours; here all are used, so any order is fine
    unit=','.join('%d:%d'%(i,col[i-1]) for i in fixed);log=W+'/c'
    for e in ('','.solutions'):
        if os.path.exists(log+e):os.remove(log+e)
    p=subprocess.Popen(['./prove',str(n),'4','1','600','8',log],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,env={**os.environ,'UNIT':unit})
    z=subprocess.run(['./checker','check',str(n),'4','1',log],stdin=p.stdout,stdout=subprocess.PIPE,stderr=subprocess.PIPE);p.wait()
    assert b'REJECTED' not in z.stderr,z.stderr
    got=[l.strip() for l in open(log+'.solutions')] if os.path.exists(log+'.solutions') else []
    cls=[{i for i in range(1,n+1) if col[i-1]==c and i not in free} for c in range(4)]
    want=set()
    for a in brute(cls,free,n):want.add(''.join('ABCD'[a.get(i,col[i-1])] for i in range(1,n+1)))
    me=''.join('ABCD'[c] for c in col)
    if len(got)!=len(set(got)) or set(got)!=want or me not in want:print('MISMATCH',r,f,len(got),len(want),me in want);sys.exit(1)
    tot+=len(got);mx=max(mx,len(got))
print(R,'rounds: checked search and plain backtracking agree on all',tot,'colourings (up to',mx,'in one round); the known colouring was always found')
