// Steer the search along known colourings and check after EVERY step that nothing true was lost.
// Colour names: a letter gets its colour the first time any number with that letter is decided (by branching or by forcing).
#include "eng5.h"
static string w;static int mp[4];
static const char* sync(const St&s){for(int i=1;i<=N;i++)if(!tst(s.U,i)){int c=0;while(c<4&&!tst(s.S[c],i))c++;if(c==4)return "decided without colour";int L=w[i-1]-'A';if(mp[L]<0){for(int q=0;q<4;q++)if(mp[q]==c)return "two letters share a colour";mp[L]=c;}else if(mp[L]!=c)return "wrong colour";}
 for(int i=1;i<=N;i++)if(tst(s.U,i)){int L=w[i-1]-'A';if(mp[L]>=0){if(!tst(s.A[mp[L]],i))return "true value lost";}else{for(int c=0;c<4;c++)if(!(s.used>>c&1)&&!tst(s.A[c],i))return "true value lost (unused colour)";}}
 return nullptr;}
int main(int argc,char**argv){mt19937 g(atoi(argv[1]));double lim=atof(argv[2]);long walks=0,steps=0,forced=0;
 while(now()<lim)for(int f=3;f<argc;f++){ifstream in(argv[f]);in>>w;setN(w.size());PP.cd=g()%2;PP.bx=g()%4*2;PP.sm=g()%2*12;PP.cand=5+g()%300;PP.pr=g()%2*20;PP.dm=200+g()%2000;PP.ix=1+g()%20;initPar();int rnd=1+g()%6;
  St s=rootN();fill(mp,mp+4,-1);const char*e=sync(s);while(!e){int x=look(s);if(x<0){e="refuted";break;}int kn=0;for(int q=0;q<4;q++)kn+=mp[q]>=0;if((e=sync(s)))break;int k2=0;for(int q=0;q<4;q++)k2+=mp[q]>=0;forced+=k2-kn;if(!x)break;steps++;
    if((int)(g()%6)<rnd){vector<int>u;for(int i=1;i<=N;i++)if(tst(s.U,i))u.push_back(i);x=u[g()%u.size()];}
    int L=w[x-1]-'A',c=mp[L];if(c<0){c=0;while(s.used>>c&1)c++;if(c>3){e="no unused colour";break;}}if(!tst(s.A[c],x)){e="value lost";break;}put(s,x,c);if(!prop(s)){e="conflict";break;}kn=0;for(int q=0;q<4;q++)kn+=mp[q]>=0;e=sync(s);k2=0;for(int q=0;q<4;q++)k2+=mp[q]>=0;forced+=max(0,k2-kn-1);}
  if(e){printf("BUG %s (%s) cd=%d bx=%g sm=%d cand=%d\n",e,argv[f],PP.cd,PP.bx,PP.sm,PP.cand);return 1;}walks++;}
 printf("%ld walks ok, %ld steps, %ld times a colour was first used by forcing\n",walks,steps,forced);}
