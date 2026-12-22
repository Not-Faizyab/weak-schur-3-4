# independent brute-force verifier for a colouring string (no shared code with the encoder)
import sys
def check(s,k=3):
    N=len(s)
    for ch in sorted(set(s)):
        S=[i+1 for i in range(N) if s[i]==ch]; T=set(S)
        for i,a in enumerate(S):
            for j in range(i+1,len(S)):
                b=S[j]
                if a+2*b>=N: break
                for l in range(j+1,len(S)):
                    d=a+b+S[l]
                    if d>N: break
                    if d in T: return False,(a,b,S[l],d,ch)
    return True,None
if __name__=="__main__":
    for f in sys.argv[1:]:
        s=open(f).read().strip(); print(f,len(s),sorted(set(s)),check(s))
