// Copy of v5/eng5.h that also records its steps (HINT) for checker.cpp; only valid with cd=0.
// Engine v5: colourings of [1..N] with no monochromatic a+b+c=d (a<b<c). N<=510.
// Each colour keeps its set S, the pair sums P={a+b} and the differences D={|a-b|}, so one assignment costs a fixed
// number of 512-bit shifts. For a new x in colour c, an undecided y becomes forbidden for c exactly when, with a,b in S:
//   y=x+(a+b)  (y largest)   |  y=x-(a+b)  (x largest)   |  y=(d-a)-x  (d in S largest).
// a,b,d are in S and x,y are not, so "all four different" holds automatically.
#pragma once
#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std; typedef unsigned long long u64; typedef __m512i V; typedef chrono::steady_clock Ck;
static int N=369,NC=4; static const int M=511;
static double now(){static auto t0=Ck::now();return chrono::duration<double>(Ck::now()-t0).count();}
alignas(64) static u64 BITV[512][8],IR0[8][8],IR1[8][8],IL0[8][8],IL1[8][8]; static V FULL;
static struct BI{BI(){memset(BITV,0,sizeof BITV);for(int i=0;i<512;i++)BITV[i][i>>6]=1ull<<(i&63);
 for(int q=0;q<8;q++)for(int i=0;i<8;i++){IR0[q][i]=i+q;IR1[q][i]=i+q+1;IL0[q][i]=(i-q)&15;IL1[q][i]=(i-q-1)&15;}}}BI_;
static inline V ld(const u64*p){return _mm512_load_si512(p);}
static inline V bitv(int i){return ld(BITV[i]);}
static inline bool tst(const V&v,int i){return ((const u64*)&v)[i>>6]>>(i&63)&1;}
static inline V O(V a,V b){return _mm512_or_si512(a,b);} static inline V An(V a,V b){return _mm512_and_si512(a,b);}
static inline V Nt(V notthis,V b){return _mm512_andnot_si512(notthis,b);} static inline V X(V a,V b){return _mm512_xor_si512(a,b);}
static inline bool nz(V v){return _mm512_test_epi64_mask(v,v);}
static inline int pc(V v){return (int)_mm512_reduce_add_epi64(_mm512_popcnt_epi64(v));}
struct Sh{V i0,i1,r;}; // prepared shift
static inline Sh mr(int k){return{ld(IR0[k>>6]),ld(IR1[k>>6]),_mm512_set1_epi64(k&63)};}
static inline Sh ml(int k){return{ld(IL0[k>>6]),ld(IL1[k>>6]),_mm512_set1_epi64(k&63)};}
static inline V shr(V v,const Sh&h){V z=_mm512_setzero_si512();return _mm512_shrdv_epi64(_mm512_permutex2var_epi64(v,h.i0,z),_mm512_permutex2var_epi64(v,h.i1,z),h.r);}
static inline V shl(V v,const Sh&h){V z=_mm512_setzero_si512();return _mm512_shldv_epi64(_mm512_permutex2var_epi64(v,h.i0,z),_mm512_permutex2var_epi64(v,h.i1,z),h.r);}
static void setN(int n){N=n;alignas(64) u64 w[8]={0};for(int i=1;i<=N;i++)w[i>>6]|=1ull<<(i&63);FULL=ld(w);}
// S set, R its mirror (bit M-i), P pair sums, Q mirror of P, D differences, A allowed (meaningful on U only), U undecided
struct St{V S[4],R[4],P[4],Q[4],D[4],A[4],U;int used;};
static void initSt(St&s){memset(&s,0,sizeof s);for(int c=0;c<NC;c++)s.A[c]=FULL;s.U=FULL;}
static thread_local u64 nprop=0;
static inline void put(St&s,int x,int c){nprop++;Sh r=mr(x),l=ml(x),m=mr(M-x);V S=s.S[c],R=s.R[c],P=s.P[c],Q=s.Q[c],D=s.D[c],b=bitv(x);
 V F=O(O(shl(P,l),shr(Q,m)),shr(D,r));s.A[c]=Nt(F,s.A[c]);s.U=Nt(b,s.U);
 s.P[c]=O(P,shl(S,l));s.Q[c]=O(Q,shr(R,r));s.D[c]=O(D,O(shr(S,r),shr(R,m)));s.S[c]=O(S,b);s.R[c]=O(R,bitv(M-x));s.used|=1<<c;}
static bool prop(St&s){while(1){V a=s.A[0],b=s.A[1],c=s.A[2],d=s.A[3],ab=O(a,b),cd=O(c,d);if(nz(Nt(O(ab,cd),s.U)))return false;
  V one=Nt(O(O(An(a,b),An(c,d)),An(ab,cd)),s.U);__mmask8 k=_mm512_test_epi64_mask(one,one);if(!k)return true;
  alignas(64) u64 o[8];_mm512_store_si512(o,one);while(k){int j=__builtin_ctz(k);k&=k-1;u64 m=o[j];while(m){int x=j*64+__builtin_ctzll(m);m&=m-1;
    int q=tst(s.A[0],x)?0:tst(s.A[1],x)?1:tst(s.A[2],x)?2:tst(s.A[3],x)?3:-1;if(q<0)return false;put(s,x,q);}}}}
struct Par{double a=.03;int dm=400,ix=7,cand=30;double pr=20;int cd=0;int w2=5,w3=11,w4=16;int sm=0;double bx=0;double g=0;double f[8]={0,0,0,0,0,0,0,0};};static Par PP; static V FW;
// score weights: word j of the bitsets counts with factor FW[j]/16, so small numbers can count more
// BXp: penalty on branching at large numbers; each thread can switch between tables
static double ET[65536],BX[512]; static thread_local const double*BXp=BX;static thread_local int CAND=0; /* 0: use PP.cand */ static void mkbx(double*t,double b){for(int i=0;i<512;i++)t[i]=exp(b*i/N);}
static void initPar(){mkbx(BX,PP.bx);for(int i=0;i<65536;i++)ET[i]=exp(-PP.a*.05*(i-8192));alignas(64) long long f[8];for(int j=0;j<8;j++)f[j]=PP.f[0]>0?lround(16*PP.f[j]):lround(16*(1+PP.g*max(0.,1-(j*64+32.)/N)));FW=_mm512_load_si512(f);}
static inline int wsum(V d2,V d3,V d4){V t=_mm512_add_epi64(_mm512_add_epi64(_mm512_mullo_epi32(_mm512_popcnt_epi64(d2),_mm512_set1_epi64(PP.w2)),_mm512_mullo_epi32(_mm512_popcnt_epi64(d3),_mm512_set1_epi64(PP.w3))),_mm512_mullo_epi32(_mm512_popcnt_epi64(d4),_mm512_set1_epi64(PP.w4)));
 return (int)(_mm512_reduce_add_epi64(_mm512_mullo_epi32(t,FW))>>2);}
static inline void doms(const St&s,V&d2,V&d3,V&d4){V a=s.A[0],b=s.A[1],c=s.A[2],d=s.A[3],x1=X(a,b),c1=An(a,b),x2=X(c,d),c2=An(c,d),lo=X(x1,x2),ca=An(x1,x2);
 d4=An(An(c1,c2),s.U);V two=_mm512_ternarylogic_epi64(c1,c2,ca,0x96);d3=An(An(two,lo),s.U);d2=Nt(d4,Nt(lo,An(two,s.U)));}
static inline int weight(const St&s){V d2,d3,d4;doms(s,d2,d3,d4);return wsum(d2,d3,d4);}
// colours to branch on: every used colour allowed at x, plus the first unused one (unused colours are interchangeable)
static inline int kids(const St&s,int x,int*k){int n=0;bool fr=false;for(int c=0;c<NC;c++)if(tst(s.A[c],x)){if(!(s.used>>c&1)){if(fr)continue;fr=true;}k[n++]=c;}return n;}
struct It{u64 w[8];int j=0;int key,add,mul;void init(V v,int ad,int mu){_mm512_storeu_si512(w,v);add=ad;mul=mu;j=0;next();}
 int cur;void next(){while(j<8&&!w[j])j++;if(j==8){key=INT_MAX;return;}cur=j*64+__builtin_ctzll(w[j]);w[j]&=w[j]-1;key=add+mul*cur;}};
// returns branching point, 0 if complete, -1 if refuted
static thread_local vector<uint16_t> HINT; // steps for the checker: kind<<13 | colour mask<<9 | number
static int look(St&s){const int cn=CAND?CAND:PP.cand;while(1){if(!nz(s.U))return 0;V d2,d3,d4;doms(s,d2,d3,d4);int w0=wsum(d2,d3,d4);
  It it[3];it[0].init(d2,2*PP.dm,PP.ix);it[1].init(d3,3*PP.dm,PP.ix);it[2].init(d4,4*PP.dm,PP.ix);bool ch=false;double best=1e300;int bi=0;
  It sf;if(PP.sm)sf.init(s.U,0,1);V seen=_mm512_setzero_si512();
  for(int z=-PP.sm;z<cn;z++){int x;if(z<0){if(sf.key==INT_MAX)continue;x=sf.cur;sf.next();}else{int g=it[0].key<=it[1].key?0:1;if(it[2].key<it[g].key)g=2;if(it[g].key==INT_MAX)break;x=it[g].cur;it[g].next();}
   if(!tst(s.U,x))continue;if(PP.sm){if(tst(seen,x))continue;seen=O(seen,bitv(x));}
   int k[4];int n=kids(s,x,k),ok=0;double sc=0;bool rem=false;V un[4];int fm=0;
   for(int y=0;y<n;y++){int c=k[y];St t=s;put(t,x,c);if(!prop(t)){fm|=1<<c;V b=bitv(x);if(!(s.used>>c&1)){for(int q=0;q<4;q++)if(!(s.used>>q&1))s.A[q]=Nt(b,s.A[q]);}else s.A[c]=Nt(b,s.A[c]);rem=true;}
    else{sc+=ET[8192+w0-weight(t)];if(PP.cd){for(int q=0;q<4;q++){V al=O(An(t.A[q],t.U),t.S[q]);un[q]=ok?O(un[q],al):al;}ok++;}}}
   // constructive disjunction: a value lost in every surviving branch is lost. Only when no unused colour is a branch,
   // because branching on "the first unused colour" is only valid up to renaming.
   if(PP.cd&&ok){bool fr=false;for(int y=0;y<n;y++)if(!(s.used>>k[y]&1))fr=true;if(!fr){V df=_mm512_setzero_si512();for(int q=0;q<4;q++){V nw=An(s.A[q],un[q]);df=O(df,An(X(nw,s.A[q]),s.U));s.A[q]=O(nw,Nt(s.U,s.A[q]));}if(nz(df))rem=true;}}
   if(rem){ch=true;HINT.push_back(1<<13|fm<<9|x);if(!prop(s))return -1;}
   else{sc*=BXp[x];if(sc<best){best=sc;bi=x;}}}
  if(!ch)return bi;if(PP.pr>0&&bi&&tst(s.U,bi)&&(w0-weight(s))*.05<PP.pr)return bi;}}
static St rootN(){St s;initSt(s);put(s,1,0);prop(s);return s;}
