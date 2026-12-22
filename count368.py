# Lower bound for the number of good colourings near a known one: if a whole set M of numbers can move to other colours at once,
# every subset of M can too (a subset of a good colour class is good), which gives 2^|M| different colourings.
import sys,random
def bad_with(S,y,n):           # would adding y to S create a+b+c=d ?
    s=S-{y};L=sorted(s);I=s
    for i,a in enumerate(L):   # y largest / y a summand
        for b in L[i+1:]:
            if a+b>=n:break
            c=y-a-b
            if c>b and c in I:return True
            d=y+a+b
            if d<=n and d in I:return True
    return False
def good(w):
    n=len(w)
    for c in set(w):
        s={i+1 for i in range(n) if w[i]==c}
        if any(bad_with(s,y,n) for y in s):return False
    return True
random.seed(1)
for f in sys.argv[1:]:
    w=open(f).read().split()[0];n=len(w);assert good(w);best={}
    base={c:{i+1 for i in range(n) if w[i]==c} for c in 'ABCD'}
    for t in range(12):
        C={c:set(s) for c,s in base.items()};M={}
        order=[(y,c) for y in range(1,n+1) for c in 'ABCD' if w[y-1]!=c]
        if t:random.shuffle(order)
        for y,c in order:
            if y not in M and not bad_with(C[c],y,n):M[y]=c;C[c].add(y)     # y also stays in its old class here: only makes it stricter
        if len(M)>len(best):best=M
    for _ in range(20):
        v=list(w)
        for y,c in best.items():
            if random.random()<.5:v[y-1]=c
        assert good(''.join(v))
    print(f,'at least 2^%d colourings nearby'%len(best),'; 20 random ones checked')
