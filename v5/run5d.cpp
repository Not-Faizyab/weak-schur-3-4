// Exhaustive search for colourings of [1..N] with C colours and no monochromatic a+b+c=d (a<b<c).
// usage: run5 N C threads seconds unitlimit topdepth logfile [maxnodes]
// A unit is a list of decisions "x:c,x:c,..." and stands for "every colouring extending these decisions".
// Each unit is tried with several strategies in turn (CL lookahead candidates, penalty BL on branching at large numbers) under growing time limits; if all
// fail it is split `sd` levels deep. An attempt counts only if it runs to the end, so the choice of order never affects the answer.
// Log:  D unit nodes sols sec              unit searched completely
//       S unit nodes sols sec k u1 .. uk   unit searched except for the k listed sub-units (each written in full)
// Finished means: every unit that is ever listed has a D line, or an S line whose sub-units are finished.
// The log does not depend on the search settings: every sub-unit is an explicit list of decisions.
// Restarting with the same log continues with the open units; stopping writes S lines, so no finished work is lost.
#include "eng5.h"
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
typedef vector<pair<short,char>> Path;
static string str(const Path&p){if(p.empty())return "root";string s;for(auto&d:p){if(s.size())s+=',';s+=to_string(d.first)+":"+char('0'+d.second);}return s;}
static Path parse(const string&s){Path p;if(s=="root")return p;istringstream is(s);string w;while(getline(is,w,','))p.push_back({(short)stoi(w),(char)(w[w.find(':')+1]-'0')});return p;}
static vector<double> BL={0,3,0,3};static vector<int> CL={61,61,200,200};static vector<array<double,512>> BT;static vector<double> TL={0.4,3};static int sd=4;static map<string,vector<int>> wins;
static string region(const Path&p){Path q(p.begin(),p.begin()+min<size_t>(p.size(),9));return str(q);}
static mutex mx;static condition_variable cv;static atomic<bool> stopf{false};
static void emit(const St&s){lock_guard<mutex>l(mx);FILE*f=fopen("solutions.txt","a");for(int i=1;i<=N;i++)for(int c=0;c<NC;c++)if(tst(s.S[c],i))fputc("ABCD"[c],f);fputc('\n',f);fclose(f);}
struct Run{Path p;vector<Path>open;u64 nodes=0,sols=0;double t0,lim;int topd=0;bool ab=false;u64 mxn=~0ull;
 void dfs(St&s,int dep){if(!ab&&topd==0&&((nodes&31)==0||nodes>=mxn)&&nodes>0&&(stopf||now()-t0>lim||nodes>=mxn))ab=true;
  if(ab||(topd&&dep==topd)){open.push_back(p);return;}
  nodes++;int x=look(s);if(x<0)return;if(!x){sols++;emit(s);return;}
  int q[4];int m=kids(s,x,q);for(int i=0;i<m;i++){p.push_back({(short)x,(char)q[i]});if(ab)open.push_back(p);else{St t=s;put(t,x,q[i]);if(prop(t))dfs(t,dep+1);}p.pop_back();}}};
static bool build(const Path&p,St&s){s=rootN();for(auto&d:p){int x=d.first,c=d.second;if(!tst(s.U,x)){if(!tst(s.S[c],x))return false;continue;}if(!tst(s.A[c],x))return false;put(s,x,c);if(!prop(s))return false;}return true;}
int main(int argc,char**argv){if(argc<8)return 1;setN(atoi(argv[1]));NC=atoi(argv[2]);int T=atoi(argv[3]);double lim=atof(argv[4]),ul=atof(argv[5]);int td=atoi(argv[6]);string lf=argv[7];u64 mxn=argc>8?stoull(argv[8]):~0ull;
 PP.cd=1;PP.a=.033;PP.cand=61;PP.dm=2000;PP.ix=14;PP.pr=20;PP.w3=14;PP.w4=14;double f[6]={3.2468,1.92,2.3693,2.2,1.02,1.2};for(int i=0;i<6;i++)PP.f[i]=f[i];PP.f[6]=PP.f[7]=1;
 // optional other settings, e.g. PSET="cd=0 a=.1 cand=60": they change the search tree, never the answer
 if(const char*e=getenv("PSET")){istringstream is(e);string a;while(is>>a){auto q=a.find('=');string k=a.substr(0,q);double v=stod(a.substr(q+1));if(k=="cd")PP.cd=v;else if(k=="a")PP.a=v;else if(k=="cand")PP.cand=v;else if(k=="dm")PP.dm=v;else if(k=="ix")PP.ix=v;else if(k=="pr")PP.pr=v;else if(k=="w3")PP.w3=v;else if(k=="w4")PP.w4=v;else if(k=="g"){PP.g=v;PP.f[0]=0;}else{puts("bad PSET");return 1;}}printf("settings %s\n",e);}
 initPar();if(const char*e=getenv("BXL")){BL.clear();CL.clear();istringstream is(e);double v;int k;while(is>>k>>v)CL.push_back(k),BL.push_back(v);if(BL.size()<3)return 1;}BT.resize(BL.size());for(size_t i=0;i<BL.size();i++)mkbx(BT[i].data(),BL[i]);if(ul<1)TL={ul,ul*5};
 u64 tn=0,ts=0,nd=0;double tt=0;deque<Path>Q;{unordered_set<string>open;vector<string>ord;ifstream in(lf);string l;bool any=false;while(getline(in,l)){istringstream is(l);string k,u;u64 n,s;double t;if(!(is>>k>>u>>n>>s>>t))continue;vector<string>ch;if(k=="S"){size_t m,g=0;if(!(is>>m))continue;string w;while(is>>w)ch.push_back(w),g++;if(g!=m){fprintf(stderr,"incomplete S line ignored\n");continue;}}else if(k!="D")continue;
   if(!any){any=true;if(u!="root"){puts("log does not start at root");return 1;}}else if(!open.erase(u)){printf("log error: %s was not open\n",u.c_str());return 1;}
   tn+=n;ts+=s;tt+=t;nd++;for(auto&w:ch){if(!open.insert(w).second){puts("log error: duplicate unit");return 1;}ord.push_back(w);}}
  if(any){for(auto&w:ord)if(open.count(w))Q.push_back(parse(w));reverse(Q.begin(),Q.end());}
  else{FILE*lg=fopen(lf.c_str(),"a");Run r;r.t0=now();r.topd=td;St s=rootN();r.dfs(s,0);mt19937_64 g(7);for(size_t i=r.open.size();i>1;i--)swap(r.open[i-1],r.open[g()%i]);
   fprintf(lg,"S root %llu %llu %.3f %zu",r.nodes,r.sols,now()-r.t0,r.open.size());for(auto&p:r.open){fprintf(lg," %s",str(p).c_str());Q.push_back(p);}fputc('\n',lg);fclose(lg);tn+=r.nodes;ts+=r.sols;}}
 printf("log lines %llu, open units %zu, sols so far %llu\n",nd,Q.size(),ts);fflush(stdout);
 FILE*lg=fopen(lf.c_str(),"a");int busy=0;double st=now();vector<thread>th;
 for(int w=0;w<T;w++)th.emplace_back([&]{unique_lock<mutex>l(mx);while(1){cv.wait(l,[&]{return stopf||!Q.empty()||!busy;});if(stopf||Q.empty())break;Path p=Q.front();Q.pop_front();busy++;l.unlock();
   double tb=now();Run r;u64 nn=0;St s;bool fin=false;string rg=region(p);bool known=false;
   if(!build(p,s))fin=true;
   else{vector<int>od(BL.size());iota(od.begin(),od.end(),0);{lock_guard<mutex>g(mx);auto it=wins.find(rg);if(it!=wins.end())known=true,stable_sort(od.begin(),od.end(),[&](int a,int b){return it->second[a]>it->second[b];});}
    for(double L:TL){for(int c:od){if(fin||stopf)break;Run q;q.p=p;q.t0=now();q.lim=L;q.mxn=mxn;BXp=BT[c].data();CAND=CL[c];St t=s;q.dfs(t,0);nn+=q.nodes;if(!q.ab){fin=true;r=q;lock_guard<mutex>g(mx);auto&w=wins[rg];w.resize(BL.size());w[c]++;}}}
    if(!fin&&stopf){l.lock();Q.push_front(p);busy--;break;}
    if(!fin){Run q;q.p=p;q.topd=sd;int c=od[0];if(!known)c=2;BXp=BT[c].data();CAND=CL[c];St t=s;q.dfs(t,0);nn+=q.nodes;r=q;}}
   r.nodes=nn;double b=now()-tb;l.lock();string o;if(r.open.empty())o="D "+str(p);else o="S "+str(p);char z[99];sprintf(z," %llu %llu %.3f",r.nodes,r.sols,b);o+=z;
   if(r.open.size()){o+=" "+to_string(r.open.size());for(auto&c:r.open){o+=" "+str(c);}for(auto&c:r.open)Q.push_front(c);}o+="\n";fputs(o.c_str(),lg);fflush(lg);tn+=r.nodes;ts+=r.sols;tt+=b;busy--;cv.notify_all();}cv.notify_all();});
 thread wd([&]{while(1){this_thread::sleep_for(chrono::milliseconds(20));{lock_guard<mutex>l(mx);if(Q.empty()&&!busy)break;}if(now()-st>lim){stopf=true;cv.notify_all();break;}}});
 for(auto&t:th)t.join();wd.join();fclose(lg);
 printf("N=%d colours=%d nodes=%llu solutions=%llu cpu=%.0f open=%zu %s\n",N,NC,tn,ts,tt,Q.size(),Q.empty()?"COMPLETE":"partial");}
