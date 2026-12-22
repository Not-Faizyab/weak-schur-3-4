#include "eng5.h"
#include <thread>
#include <atomic>
#include <mutex>
struct Unit{St s;u64 id;};
static u64 dfs(St&s,u64&sol){u64 n=1;int x=look(s);if(x<0)return n;if(!x){sol++;return n;}int q[4];int m=kids(s,x,q);for(int i=0;i<m;i++){St t=s;put(t,x,q[i]);if(prop(t))n+=dfs(t,sol);}return n;}
static void split(St&s,int dep,int D,u64 id,vector<Unit>&out){int x=look(s);if(x<=0)return;int q[4];int m=kids(s,x,q);for(int i=0;i<m;i++){St t=s;put(t,x,q[i]);if(prop(t)){if(dep+1==D)out.push_back({t,id*4+i+1});else split(t,dep+1,D,id*4+i+1,out);}}}
int main(int argc,char**argv){ // bench N colours T ids(comma) key=val...
 setN(atoi(argv[1]));NC=atoi(argv[2]);int T=atoi(argv[3]);set<u64>want;{istringstream is(argv[4]);string w;while(getline(is,w,','))want.insert(stoull(w));}
 initPar();vector<Unit>all,U;St r=rootN();split(r,0,9,0,all);for(auto&u:all)if(want.count(u.id))U.push_back(u);
 string cfg;for(int i=5;i<argc;i++){string a=argv[i];cfg+=a+" ";auto p=a.find('=');string k=a.substr(0,p);double v=stod(a.substr(p+1));if(k=="a")PP.a=v;else if(k=="dm")PP.dm=v;else if(k=="ix")PP.ix=v;else if(k=="cand")PP.cand=v;else if(k=="pr")PP.pr=v;else if(k=="cd")PP.cd=v;else if(k[0]=='f')PP.f[k[1]-'0']=v;else if(k=="g")PP.g=v;else if(k=="w2")PP.w2=v;else if(k=="w3")PP.w3=v;else if(k=="w4")PP.w4=v;else{puts("bad key");return 1;}}initPar();
 atomic<size_t>nx{0};mutex mx;u64 tn=0,ts=0,tp=0;double tt=0;string det;vector<thread>th;for(int i=0;i<T;i++)th.emplace_back([&]{while(1){size_t j=nx++;if(j>=U.size())break;double a=now();u64 sol=0,p0=nprop;St s=U[j].s;u64 n=dfs(s,sol);double b=now()-a;lock_guard<mutex>l(mx);tn+=n;ts+=sol;tt+=b;tp+=nprop-p0;char z[99];sprintf(z," %llu:%llu/%.1fs",U[j].id,n,b);det+=z;}});
 for(auto&t:th)t.join();printf("units %zu/%zu cpu %.1f nodes %llu sols %llu props/s %.1fM %s|%s\n",U.size(),all.size(),tt,tn,ts,tp/tt/1e6,cfg.c_str(),det.c_str());}
