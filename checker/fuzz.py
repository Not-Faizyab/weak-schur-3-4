# Damages the hint stream in random ways. The checker must reject it, call it unfinished, or still find all solutions.
# usage: fuzz.py N C EXPECTED ROUNDS WORKDIR
import sys,random,subprocess,struct,os,collections
N,C,want,R,W=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]),sys.argv[5]
raw=subprocess.run(['./prove',N,C,'1','100','4',W+'/none'],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL).stdout
recs=[];p=0
while p<len(raw):
    n=struct.unpack_from('i',raw,p)[0];u=raw[p+4:p+4+n];p+=4+n;m=struct.unpack_from('i',raw,p)[0];h=list(struct.unpack_from('%dH'%m,raw,p+4));p+=4+2*m;recs.append((u,h))
random.seed(1);out=collections.Counter()
for r in range(R):
    q=[(u,h[:]) for u,h in recs];kind=random.randrange(8);i=random.randrange(len(q));u,h=q[i]
    while not h:i=random.randrange(len(q));u,h=q[i]
    j=random.randrange(len(h));x=h[j]
    if kind==0:h[j]=(x&~511)|random.randint(1,int(N))          # other number
    elif kind==1:h[j]=x^(1<<random.randrange(9,9+int(C)))       # other colour mask
    elif kind==2:h[j]=x^(3<<13)                                # rule out <-> branch
    elif kind==3:del h[j]
    elif kind==4:h.insert(j,1<<13|1<<random.randrange(9,9+int(C))|random.randint(1,int(N)))  # false claim
    elif kind==5:h[j]=3<<13;del h[j+1:]                        # leave open and stop
    elif kind==6:del q[i]                                      # drop a unit
    else:h[j]=random.randrange(65536)
    f=W+'/fz'
    for e in ('','.solutions'):
        if os.path.exists(f+e):os.remove(f+e)
    b=b''.join(struct.pack('i',len(u))+u+struct.pack('i',len(h))+struct.pack('%dH'%len(h),*h) for u,h in q)
    z=subprocess.run(['./checker','check',N,C,'1',f],input=b,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    o=z.stdout.decode()
    if 'VERIFIED' in o:
        s=len(set(open(f+'.solutions'))) if os.path.exists(f+'.solutions') else 0
        if s!=want:print('FOOLED',kind,i,j,s);sys.exit(1)
        out[kind,'accepted, all solutions found']+=1
    elif 'NOT FINISHED' in o:out[kind,'unfinished']+=1
    elif b'REJECTED' in z.stderr:out[kind,'rejected']+=1
    else:print('odd',z);sys.exit(1)
for k in sorted(out):print(*k,out[k])
print('never fooled in',R,'rounds')
