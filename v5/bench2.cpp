// bench2 N C threads capseconds file key=val...  : solve the listed units, thread CPU time
#include "eng5.h"
#include <thread>
#include <atomic>
#include <mutex>
#include <time.h>
static double cpu(){timespec t;clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static bool build(const string&u,St&s){s=rootN();istringstream is(u);string w;while(getline(is,w,',')){int x=stoi(w),c=w[w.find(':')+1]-'0';if(!tst(s.U,x)){if(!tst(s.S[c],x))return false;continue;}if(!tst(s.A[c],x))return false;put(s,x,c);if(!prop(s))return false;}return true;}
struct R{u64 n=0;double end;bool cap=false;void go(St&s){if((++n&63)==0&&cpu()>end)cap=true;if(cap)return;int x=look(s);if(x<=0)return;int q[4];int m=kids(s,x,q);for(int i=0;i<m&&!cap;i++){St t=s;put(t,x,q[i]);if(prop(t))go(t);}}};
int main(int argc,char**argv){setN(atoi(argv[1]));NC=atoi(argv[2]);int T=atoi(argv[3]);double capS=atof(argv[4]);vector<string>U;{ifstream f(argv[5]);string l;while(getline(f,l))U.push_back(l);}
 PP.cd=1;PP.a=.033;PP.cand=61;PP.dm=2000;PP.ix=14;PP.pr=20;PP.w3=14;PP.w4=14;double f[6]={3.2468,1.92,2.3693,2.2,1.02,1.2};for(int i=0;i<6;i++)PP.f[i]=f[i];PP.f[6]=PP.f[7]=1;string cfg;
 for(int i=6;i<argc;i++){string a=argv[i];cfg+=a+" ";auto q=a.find('=');string k=a.substr(0,q);double v=stod(a.substr(q+1));if(k=="cd")PP.cd=v;else if(k=="a")PP.a=v;else if(k=="cand")PP.cand=v;else if(k=="dm")PP.dm=v;else if(k=="ix")PP.ix=v;else if(k=="pr")PP.pr=v;else if(k=="sm")PP.sm=v;else if(k=="bx")PP.bx=v;else if(k=="w3")PP.w3=v;else if(k=="w4")PP.w4=v;else if(k=="g"){PP.g=v;PP.f[0]=0;}else if(k[0]=='f')PP.f[k[1]-'0']=v;else return 1;}initPar();
 atomic<size_t>nx{0};mutex mx;u64 n=0;double t=0;int cap=0;vector<thread>th;for(int i=0;i<T;i++)th.emplace_back([&]{while(1){size_t j=nx++;if(j>=U.size())break;double a=cpu();R r;r.end=a+capS;St s;if(build(U[j],s))r.go(s);double b=cpu()-a;lock_guard<mutex>l(mx);n+=r.n;t+=b;cap+=r.cap;}});for(auto&x:th)x.join();
 printf("units %zu cpu %.2f nodes %llu capped %d | %s\n",U.size(),t,n,cap,cfg.c_str());}
