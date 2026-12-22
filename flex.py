# how many numbers of a colouring can be recoloured one at a time? usage: flex.py colouring.txt...
import sys
def ok(S,y):
    T=sorted(S|{y});I=set(T);n=len(T)
    for i in range(n):
        for j in range(i+1,n):
            for k in range(j+1,n):
                d=T[i]+T[j]+T[k]
                if d>T[-1]:break
                if d in I and y in (T[i],T[j],T[k],d):return False
    return True
for f in sys.argv[1:]:
    w=open(f).read().split()[0];C={c:{i+1 for i,x in enumerate(w) if x==c} for c in 'ABCD'};m=[]
    for y in range(1,len(w)+1):
        for c in 'ABCD':
            if w[y-1]!=c and ok(C[c],y):m.append((y,w[y-1]+c))
    print(f,'moves',len(m),m)
