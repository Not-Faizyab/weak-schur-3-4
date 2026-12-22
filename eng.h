// Fast engine: 4-colourings of [1..N] with no mono a+b+c=d (a<b<c). N<=382.
#pragma once
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64; typedef chrono::steady_clock Ck;
static const int W=6; static int N=369;
static double now(){static auto t0=Ck::now();return chrono::duration<double>(Ck::now()-t0).count();}
struct B{u64 w[W];inline bool t(int i)const{return w[i>>6]>>(i&63)&1;}inline void s(int i){w[i>>6]|=1ull<<(i&63);}inline void r(int i){w[i>>6]&=~(1ull<<(i&63));}};
// padded shifts: read from a zero-padded buffer, no branches
struct P{u64 p[3*W];P(const B&a){memset(p,0,sizeof p);memcpy(p+W,a.w,sizeof a.w);}
 inline void shl_or(int k,B&o)const{int q=k>>6,r=k&63;const u64*s=p+W-q;if(r)for(int i=0;i<W;i++)o.w[i]|=(s[i]<<r)|(s[i-1]>>(64-r));else for(int i=0;i<W;i++)o.w[i]|=s[i];}
 inline void shr(int k,B&o)const{int q=k>>6,r=k&63;const u64*s=p+W+q;if(r)for(int i=0;i<W;i++)o.w[i]=(s[i]>>r)|(s[i+1]<<(64-r));else for(int i=0;i<W;i++)o.w[i]=s[i];}};
static B FULL; static void setN(int n){N=n;memset(&FULL,0,sizeof FULL);for(int i=1;i<=N;i++)FULL.s(i);}
// state: S colour sets, R reversed sets (bit N+1-i), A allowed sets; a point is decided when in some S
struct St{B S[4],R[4],A[4];B U;int e[4];}; // U undecided points
static void initSt(St&s){memset(&s,0,sizeof s);for(int c=0;c<4;c++)s.A[c]=FULL;s.U=FULL;}
static thread_local long long nprop=0;
// assign x:=c, collecting newly forbidden positions for c. returns false on conflict. does not cascade
#include <immintrin.h>
alignas(64) static u64 BITV[1400][8]; static struct BI{BI(){memset(BITV,0,sizeof BITV);for(int i=1;i<384;i++)BITV[i][i>>6]=1ull<<(i&63);}}BI_;
// S and R are read through zero-padded buffers; exceptional (non-distinct) positions are cleared after shifting
static inline __m512i shlv(const u64*p,int k){int q=k>>6;__m128i r=_mm_cvtsi32_si128(k&63),l=_mm_cvtsi32_si128(64-(k&63));__m512i A=_mm512_loadu_si512(p-q),B2=_mm512_loadu_si512(p-q-1);return _mm512_or_si512(_mm512_sll_epi64(A,r),_mm512_srl_epi64(B2,l));}
static inline __m512i shrv(const u64*p,int k){int q=k>>6;__m128i r=_mm_cvtsi32_si128(k&63),l=_mm_cvtsi32_si128(64-(k&63));__m512i A=_mm512_loadu_si512(p+q),B2=_mm512_loadu_si512(p+q+1);return _mm512_or_si512(_mm512_srl_epi64(A,r),_mm512_sll_epi64(B2,l));}
static inline __m512i clr(__m512i v,int i){return _mm512_andnot_si512(_mm512_load_si512(BITV[i]),v);}
static bool put1(St&s,int x,int c){nprop++;if(!s.A[c].t(x))return false;if(!s.U.t(x))return s.S[c].t(x);
 alignas(64) u64 ps[24],pr[24];memset(ps,0,sizeof ps);memset(pr,0,sizeof pr);memcpy(ps+8,s.S[c].w,8*W);memcpy(pr+8,s.R[c].w,8*W);
 __m512i G=_mm512_setzero_si512();
 for(int i=0;i<W;i++){u64 m=s.S[c].w[i];while(m){int a=i*64+__builtin_ctzll(m);m&=m-1;int k=a+x;
  if(k<N){__m512i t1=clr(shlv(ps+8,k),2*a+x);                 // d=y+a+x, y!=a
   __m512i t2=clr(clr(shrv(ps+8,k),a),x);G=_mm512_or_si512(G,_mm512_or_si512(t1,t2));} // y=d-a-x, y!=a,x
  int lo=a<x?a:x,df=a<x?x-a:a-x;                               // y=df-b, b!=lo, y!=b, y!=lo
  if(df>2){__m512i t3=clr(shrv(pr+8,N+1-df),lo);if(df>lo)t3=clr(t3,df-lo);if(!(df&1))t3=clr(t3,df>>1);G=_mm512_or_si512(G,t3);}
 }}
 s.S[c].s(x);s.R[c].s(N+1-x);s.U.r(x);s.e[c]++;for(int q=0;q<4;q++)if(q!=c)s.A[q].r(x);
 alignas(64) u64 g8[8];_mm512_store_si512(g8,G);u64 bad=0;for(int j=0;j<W;j++){u64 g=g8[j]&FULL.w[j];bad|=g&s.S[c].w[j];s.A[c].w[j]&=~g;}return !bad;}
// cascade units: undecided points with 0/1 allowed colours
static bool prop(St&s){while(1){bool ch=false;for(int j=0;j<W;j++){while(1){u64 a=s.A[0].w[j],b=s.A[1].w[j],c=s.A[2].w[j],d=s.A[3].w[j],u=s.U.w[j];
   if(u&~(a|b|c|d))return false;u64 two=(a&b)|(c&d)|((a|b)&(c|d));u64 one=u&~two;if(!one)break;int k=__builtin_ctzll(one);int q=(a>>k&1)?0:(b>>k&1)?1:(c>>k&1)?2:3;if(!put1(s,j*64+k,q))return false;ch=true;}}
  if(!ch)return true;}}
struct Par{int d1=0,d2=0,c1=200,c2=60;double a=0.06,w2=1,w3=2.2,w4=3.2,ix=0.35,dm=100;int cand=70;int cand2=70;double pr=0;};static Par PP;
static inline double weight(const St&s){int n2=0,n3=0,n4=0;for(int j=0;j<W;j++){u64 a=s.A[0].w[j],b=s.A[1].w[j],c=s.A[2].w[j],d=s.A[3].w[j],u=s.U.w[j];
  u64 x1=a^b,c1=a&b,x2=c^d,c2=c&d;u64 lo=x1^x2,ca=x1&x2;u64 four=c1&c2,two=(c1^c2^ca);n4+=__builtin_popcountll(four&u);n3+=__builtin_popcountll(two&lo&u&~four);n2+=__builtin_popcountll(two&~lo&u&~four);}
 return PP.w2*n2+PP.w3*n3+PP.w4*n4;}
static inline int domc(const St&s,int x){return s.A[0].t(x)+s.A[1].t(x)+s.A[2].t(x)+s.A[3].t(x);}
static inline int kids(const St&s,int x,int*k){int n=0;bool fr=false;for(int c=0;c<4;c++)if(s.A[c].t(x)){if(!s.e[c]){if(fr)continue;fr=true;}k[n++]=c;}return n;}
// returns branching point, 0 if complete, -1 if refuted
static int look(St&s,int dep=99){const int CA=dep<PP.d1?PP.c1:dep<PP.d2?PP.c2:PP.cand;const double PRR=dep<PP.d1?0:PP.pr;while(1){double w0=weight(s);pair<float,short>cd[400];int m=0;for(int j=0;j<W;j++){u64 u=s.U.w[j];while(u){int i=j*64+__builtin_ctzll(u);u&=u-1;cd[m++]={(float)(domc(s,i)*PP.dm+i*PP.ix),(short)i};}}
  if(!m)return 0;int lim=min(m,CA);if(m>lim)nth_element(cd,cd+lim,cd+m);sort(cd,cd+lim);bool ch=false;double best=1e300;int bi=0;
  for(int z=0;z<lim;z++){int x=cd[z].second;if(!s.U.t(x))continue;int k[4];int n=kids(s,x,k);double sc=0;bool rem=false;
   for(int y=0;y<n;y++){int c=k[y];St t=s;if(!put1(t,x,c)||!prop(t)){if(!s.e[c]){for(int q=0;q<4;q++)if(!s.e[q])s.A[q].r(x);}else s.A[c].r(x);rem=true;}
    else sc+=exp(-PP.a*(w0-weight(t)));}
   if(rem){ch=true;if(!prop(s))return -1;}
   else if(sc<best){best=sc;bi=x;}}
  if(!ch)return bi;if(PRR>0&&bi&&s.U.t(bi)&&(w0-weight(s))<PRR)return bi;}}
static St root(){St s;initSt(s);put1(s,1,0);prop(s);return s;}
