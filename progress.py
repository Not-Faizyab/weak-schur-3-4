# Reads a run5 log, checks that it is a consistent tree, and reports progress. usage: progress.py log
import sys
open_=set();top={};cpu={};opn={};sols=nodes=0;tot=0.;first=True
for l in open(sys.argv[1]):
    if not l.endswith('\n'):continue
    f=l.split();k,u=f[0],f[1];n,s,t=int(f[2]),int(f[3]),float(f[4]);ch=f[6:] if k=='S' else []
    if k=='S':assert len(ch)==int(f[5]),'bad S line'
    nodes+=n;sols+=s;tot+=t
    if first:
        assert u=='root';first=False
        for c in ch:top[c]=c;cpu[c]=0.;opn[c]=1;open_.add(c)
        assert len(open_)==len(ch);continue
    assert u in open_,'unit was not open: '+u
    open_.remove(u);r=top.pop(u);cpu[r]+=t;opn[r]-=1
    for c in ch:
        assert c not in open_ and c.startswith(u+','),'bad child'
        open_.add(c);top[c]=r;opn[r]+=1
T=len(cpu);done=[cpu[r] for r in cpu if opn[r]==0];act=[cpu[r] for r in cpu if opn[r] and cpu[r]>0]
print(f'top-level units {len(done)}/{T} finished, {len(act)} started; open units {len(open_)}; solutions {sols}; nodes {nodes}; cpu {tot:.0f}s')
if done:
    import random
    x=done+act;m=sum(x)/len(x);b=sorted(sum(random.choices(x,k=len(x)))/len(x) for _ in range(1000))
    print(f'mean {m:.2f}s max {max(x):.0f}s -> total cpu about {m*T:.0f}s (95% {b[25]*T:.0f}..{b[975]*T:.0f}, too low while units are open); hours left on 4 cores {(m*T-tot)/4/3600:.1f}')
print('PROVED: no unit open, 0 solutions' if not open_ and sols==0 and not first else 'not finished' if open_ else 'finished WITH solutions')
