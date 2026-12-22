# Four overlapping good classes that cover 1..368. Any way of giving each number one of the classes it lies in is a good colouring,
# because a subset of a good class is good. Prints the number of ways. usage: classes368.py        check the stored classes
#                                                                             classes368.py search SEED SECONDS START.txt...
import random,math,itertools,sys,time
def iv(s):return ' '.join(f'{a}-{b}' if a<b else str(a) for a,b in ((g[0],g[-1]) for g in ([x[1] for x in q] for _,q in itertools.groupby(enumerate(sorted(s)),lambda t:t[1]-t[0]))))
def un(t):return {i for p in t.split() for a,b in [(p.split('-')*2)[:2]] for i in range(int(a),int(b)+1)}
def good(s):                          # straight from the definition
    L=sorted(s);S=set(L);m=L[-1]
    for i,a in enumerate(L):
        for j in range(i+1,len(L)):
            b=L[j]
            if a+b+b>=m:break
            for c in L[j+1:]:
                if a+b+c>m:break
                if a+b+c in S:return False
    return True
def ways(C,n):return math.prod(sum(y in s for s in C) for y in range(1,n+1))
def bad(S,L,y,n):
    for i,a in enumerate(L):
        for b in L[i+1:]:
            if a+b>=n:break
            c=y-a-b
            if c>b and c in S or y+a+b in S:return True
    return False
if len(sys.argv)>1:
    random.seed(int(sys.argv[2]));end=time.time()+float(sys.argv[3]);top=0;W=[open(f).read().split()[0] for f in sys.argv[4:]]
    while time.time()<end:
        w=random.choice(W);n=len(w);m={}
        for c in w:m.setdefault(c,len(m))
        C=[{i+1 for i in range(n) if m[w[i]]==c} for c in range(4)]
        if top and random.random()<.7:                                   # perturb the best
            C=[set(s) for s in best];k=random.choice([0,0,0,1,2]);lo=random.randint(94,270);ln=random.randint(1,40)
            for y in range(lo,min(lo+ln,281)):
                if y in C[3]:C[k].discard(y)
        for c in random.sample([0,1,2],3)+[3]:
            o=list(range(1,n+1));r=random.random();q=random.randint(100,270)
            if r<.3:o.reverse()
            elif r<.6:o.sort(key=lambda y:abs(y-q))
            elif r<.8:random.shuffle(o)
            for y in o:
                if y not in C[c] and not bad(C[c],sorted(C[c]),y,n):C[c].add(y)
        v=ways(C,n)
        if v>top:top=v;best=C;print(round(math.log2(v),2),[iv(s) for s in C],flush=True)
else:
    C=[un(l.split(':')[1]) for l in open('classes368.txt') if ':' in l];assert set().union(*C)==set(range(1,369)) and all(map(good,C))
    v=ways(C,368);print('4 good classes covering 1..368;',v,'= 2^%.2f colourings'%math.log2(v))
