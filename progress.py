# Reads a proof log, checks that it is a consistent tree, and reports progress. The order of the lines does not matter. usage: progress.py log
import sys
rec={}
for l in open(sys.argv[1]):
    if not l.endswith('\n'):continue
    f=l.split();ch=f[6:] if f[0]=='S' else []
    if f[0]=='S':assert len(ch)==int(f[5]),'bad S line'
    assert f[1] not in rec,'unit twice: '+f[1]
    rec[f[1]]=(int(f[2]),int(f[3]),float(f[4]),ch)
assert 'root' in rec,'no root'
nodes,sols,tot,tops=rec['root'];cpu={};opn={};seen=set();used=1
for r in tops:
    cpu[r]=0.;opn[r]=0;st=[r]
    while st:
        u=st.pop();assert u not in seen,'listed twice: '+u
        seen.add(u)
        if u not in rec:opn[r]+=1;continue
        n,s,t,ch=rec[u];used+=1;nodes+=n;sols+=s;tot+=t;cpu[r]+=t
        for c in ch:assert c.startswith(u+','),'bad child'
        st+=ch
T=len(cpu);done=[cpu[r] for r in cpu if opn[r]==0];act=[cpu[r] for r in cpu if opn[r] and cpu[r]>0];no=sum(opn.values())
print(f'top-level units {len(done)}/{T} finished, {len(act)} started; open units {no}; solutions {sols}; nodes {nodes}; cpu {tot:.0f}s')
if used<len(rec):print(len(rec)-used,'lines not reachable from root (yet)')
if done and no:
    import random
    x=done+act;m=sum(x)/len(x);b=sorted(sum(random.choices(x,k=len(x)))/len(x) for _ in range(1000))
    print(f'mean {m:.2f}s max {max(x):.0f}s -> total cpu about {m*T:.0f}s (95% {b[25]*T:.0f}..{b[975]*T:.0f}, too low while units are open); hours left on 4 cores {(m*T-tot)/4/3600:.1f}')
print('not finished' if no else 'PROVED: no unit open, 0 solutions' if sols==0 else 'finished WITH solutions')
