// Exhaustive search: is there a colouring of [1..N] with `colours` colours and no monochromatic a+b+c=d (a<b<c)?
// usage: run N colours splitdepth threads seconds logfile   (resumable: finished units are read back from logfile)
#include "eng.h"
#include <thread>
#include <atomic>
#include <mutex>
#include <csignal>
static mutex mx; static atomic<bool> stopf{false}; static int NC=4;
struct Unit{St s;int dep;u64 id;};
static St rootN(){St s;initSt(s);for(int c=NC;c<4;c++){for(int j=0;j<W;j++)s.A[c].w[j]=0;}put1(s,1,0);prop(s);return s;}
static int kidsN(const St&s,int x,int*k){int n=0;bool fr=false;for(int c=0;c<NC;c++)if(s.A[c].t(x)){if(!s.e[c]){if(fr)continue;fr=true;}k[n++]=c;}return n;}
struct Cnt{u64 nodes=0,sols=0;};
static void emit(const St&s,u64 id){lock_guard<mutex>l(mx);FILE*f=fopen("solutions.txt","a");for(int i=1;i<=N;i++)for(int c=0;c<4;c++)if(s.S[c].t(i))fputc("ABCD"[c],f);fputc('\n',f);fclose(f);(void)id;}
static bool dfs(St&s,int dep,Cnt&k,u64 id){if(stopf)return false;k.nodes++;int x=look(s,dep);if(x<0)return true;if(x==0){k.sols++;emit(s,id);return true;}
 int q[4];int m=kidsN(s,x,q);for(int i=0;i<m;i++){St t=s;if(put1(t,x,q[i])&&prop(t)){if(!dfs(t,dep+1,k,id))return false;}}return true;}
static void split(St&s,int dep,int D,u64 id,vector<Unit>&out,Cnt&k){k.nodes++;int x=look(s,dep);if(x<0)return;if(x==0){k.sols++;emit(s,id);return;}
 int q[4];int m=kidsN(s,x,q);for(int i=0;i<m;i++){St t=s;if(put1(t,x,q[i])&&prop(t)){u64 id2=id*4+i+1;if(dep+1==D)out.push_back({t,dep+1,id2});else split(t,dep+1,D,id2,out,k);}}}
int main(int argc,char**argv){setN(atoi(argv[1]));NC=atoi(argv[2]);int D=atoi(argv[3]),T=atoi(argv[4]);double lim=atof(argv[5]);string lf=argv[6];
 PP.a=.03;PP.dm=20;PP.cand=30;PP.pr=20;vector<Unit>U;Cnt k0;St r=rootN();split(r,0,D,0,U,k0);
 mt19937_64 g(12345);for(size_t i=U.size();i>1;i--)swap(U[i-1],U[g()%i]);
 set<u64>done;u64 tn=0,ts=0;double tt=0;{ifstream f(lf);string l;while(getline(f,l)){istringstream is(l);string w;u64 id,n,s;double t;if(is>>w>>id>>n>>s>>t&&w=="U"&&is.get()==' '){string e;is>>e;if(e=="ok"&&done.insert(id).second){tn+=n;ts+=s;tt+=t;}}}}
 printf("units=%zu split_nodes=%llu split_sols=%llu already_done=%zu\n",U.size(),k0.nodes,k0.sols,done.size());fflush(stdout);
 atomic<size_t>nx{0};atomic<u64>dn{done.size()},sols{ts+k0.sols},nodes{tn+k0.nodes};FILE*lg=fopen(lf.c_str(),"a");double t0=now();vector<thread>th;
 for(int w=0;w<T;w++)th.emplace_back([&]{while(!stopf){size_t i=nx++;if(i>=U.size())break;if(done.count(U[i].id))continue;Cnt k;double a=now();St s=U[i].s;if(!dfs(s,U[i].dep,k,U[i].id))break;double b=now()-a;
   {lock_guard<mutex>l(mx);fprintf(lg,"U %llu %llu %llu %.3f ok\n",U[i].id,k.nodes,k.sols,b);fflush(lg);}dn++;sols+=k.sols;nodes+=k.nodes;}});
 thread wd([&]{while(!stopf&&dn<U.size()){this_thread::sleep_for(chrono::milliseconds(100));if(now()-t0>lim)stopf=true;}});
 for(auto&t:th)t.join();stopf=true;wd.join();fclose(lg);
 printf("N=%d colours=%d: units done %llu/%zu nodes=%llu solutions=%llu %s (%.0fs)\n",N,NC,(u64)dn,U.size(),(u64)nodes,(u64)sols,dn==U.size()?"COMPLETE":"partial",now()-t0);}
