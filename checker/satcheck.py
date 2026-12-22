# Cross-check of random small log lines (at most 1500 nodes) with the SAT solver Kissat, sharing nothing with search and checker.
# Closed units must be UNSAT. For split units, the unit together with "in none of the sub-units" must be UNSAT.
# usage: satcheck.py WORKDIR LOG KISSAT
import random,subprocess,sys,os
from concurrent.futures import ThreadPoolExecutor
W,LOG,K=sys.argv[1:4];N=369;v=lambda i,c:(i-1)*4+c+1
base=W+'/base.cnf';m=0
if not os.path.exists(base):
    with open(base,'w') as f:
        for a in range(1,N+1):
            for b in range(a+1,(N-a)//2+1):
                f.write(''.join(f'-{v(a,q)} -{v(b,q)} -{v(c,q)} -{v(a+b+c,q)} 0\n' for c in range(b+1,N-a-b+1) for q in range(4)))
        for i in range(1,N+1):f.write(' '.join(str(v(i,c)) for c in range(4))+' 0\n')
m=int(subprocess.run(['wc','-l',base],stdout=subprocess.PIPE).stdout.split()[0]);print('clauses',m,flush=True)
D=[];S=[]
for l in open(LOG):
    f=l.split()
    if f[0]=='D':D.append(f)
    elif f[1]!='root':
        cols={d.split(':')[1] for d in f[1].split(',')}|{'0'}
        if len(cols)>=3:S.append(f)      # at most one unused colour: no renaming involved
dec=lambda u:[tuple(map(int,d.split(':'))) for d in u.split(',')]
random.seed(20261222);d=[f for f in D if int(f[2])<=1500];t=[f for f in S if int(f[2])<=1500];print('small closed',len(d),'of',len(D),'small split',len(t),'of',len(S),flush=True);jobs=[('split',f) for f in random.sample(t,16)]+[('closed',f) for f in random.sample(d,48)]
def go(j):
    k,f=j;u=dec(f[1]);x=[f'{v(1,0)} 0\n']+[f'{v(i,c)} 0\n' for i,c in u]
    if k=='split':x+=[' '.join(f'-{v(i,c)}' for i,c in dec(ch)[len(u):])+' 0\n' for ch in f[6:]]
    p=subprocess.Popen(['bash','-c',f'(printf "p cnf {N*4} {m+len(x)}\\n"; cat; cat {base}) | {K} -q -n --unsat --time=1600'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
    o=p.communicate(''.join(x))[0];r='UNSAT' if 's UNSAT' in o else 'SAT' if 's SAT' in o else 'timeout';print(k,r,f[2],f[1],flush=True);return k,r
with ThreadPoolExecutor(4) as ex:R=list(ex.map(go,jobs))
import collections;print('TOTAL',collections.Counter(R))
