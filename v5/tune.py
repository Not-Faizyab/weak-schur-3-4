import subprocess,random,sys,time,re
S=sys.argv[1];end=time.time()+float(sys.argv[2]);random.seed(int(sys.argv[3]))
cur=eval(sys.argv[4])
def ev(p,lim):
    try:o=subprocess.run(['./bench','369','4','4',S]+[f'{k}={v}' for k,v in p.items()],capture_output=True,text=True,timeout=lim).stdout
    except subprocess.TimeoutExpired:return None
    m=re.search(r'cpu ([\d.]+) nodes (\d+) sols (\d+)',o);assert m[3]=='0';return float(m[1]),int(m[2])
b=ev(cur,200);print('start',b,cur,flush=True)
while time.time()<end:
    p=dict(cur)
    for k in random.sample(list(p),random.choice([1,1,2,3])):
        if k in('cd',):continue
        if k=='cand':p[k]=max(8,int(p[k]*random.choice([.7,.85,1.2,1.5])))
        elif k in('dm','ix','w3','w4'):p[k]=max(1,round(p[k]*random.choice([.6,.8,.9,1.1,1.25,1.6])))
        else:p[k]=round(p[k]*random.choice([.6,.75,.9,1.1,1.3,1.7]),4)
    r=ev(p,b[0]/4*1.35+3)
    if r and r[0]<b[0]*.98:cur,b=p,r;print(round(end-time.time()),b,cur,flush=True)
print('final',b,cur)
