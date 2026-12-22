#include "eng5.h"
static bool naive(vector<int>c,vector<int>&dom){bool ch=true;while(ch){ch=false;for(int a=1;a<=N;a++)for(int b=a+1;a+2*b+1<=N;b++)for(int e=b+1;a+b+e<=N;e++){int v[4]={a,b,e,a+b+e};
   for(int q=0;q<4;q++){int k=0,m=-1;for(int x:v)if(c[x]==q)k++;else m=x;if(k==4)return false;if(k==3&&(dom[m]>>q&1)){dom[m]&=~(1<<q);if(!dom[m])return false;ch=true;if(!(dom[m]&(dom[m]-1)))c[m]=__builtin_ctz(dom[m]);}}}}return true;}
int main(int argc,char**argv){mt19937 g(atoi(argv[1]));int ag=0,cf=0;double T=now();while(now()-T<atof(argv[2])){int big=g()%6==0;setN(big?120+g()%380:20+g()%80);St s;initSt(s);vector<int>col(N+1,-1),dom(N+1,15);int k=3+g()%(big?14:26);bool ok=true;
  for(int j=0;j<k&&ok;j++){int x=1+g()%N;if(g()%2)x=1+g()%min(N,40);if(col[x]>=0)continue;int c=g()%4;col[x]=c;dom[x]=1<<c;
    if(tst(s.U,x)){if(!tst(s.A[c],x))ok=false;else{put(s,x,c);if(!prop(s))ok=false;}}else if(!tst(s.S[c],x))ok=false;}
  bool nk=naive(col,dom);if(ok!=nk){printf("MISMATCH N=%d ok=%d naive=%d\n",N,ok,nk);return 1;}if(!ok){cf++;continue;}
  for(int i=1;i<=N;i++){int d=0;for(int q=0;q<4;q++)d|=(tst(s.U,i)?tst(s.A[q],i):tst(s.S[q],i))<<q;if(d!=dom[i]){printf("MISMATCH dom N=%d i=%d %d %d\n",N,i,d,dom[i]);return 1;}}ag++;}
 printf("%d domain agreements, %d agreed conflicts\n",ag,cf);
 for(int cd=0;cd<2;cd++){PP.cd=cd;PP.bx=cd?3:6;PP.sm=cd?0:12;initPar();for(int f=3;f<argc;f++){ifstream in(argv[f]);string w;in>>w;setN(w.size());for(int r=0;r<100;r++){St s=rootN();int mp[4]={-1,-1,-1,-1};mp[w[0]-'A']=0;while(1){int x=look(s);if(x<0){puts("BUG refuted real solution");return 1;}if(!x)break;
   if(g()%3==0){vector<int>u;for(int i=1;i<=N;i++)if(tst(s.U,i))u.push_back(i);x=u[g()%u.size()];}int L=w[x-1]-'A';if(mp[L]<0){int c=0;while(s.used>>c&1)c++;mp[L]=c;}if(!tst(s.A[mp[L]],x)){puts("BUG val lost");return 1;}put(s,x,mp[L]);if(!prop(s)){puts("BUG conflict");return 1;}}
   for(int i=1;i<=N;i++)if(!tst(s.S[mp[w[i-1]-'A']],i)){puts("BUG end");return 1;}}printf("cd=%d %s survives 100 walks\n",cd,argv[f]);}}}
