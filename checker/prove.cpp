// Runs the v5 search and sends every step to checker.cpp as a hint. Nothing here has to be trusted: the checker re-derives each step.
// usage: prove N C threads seconds topdepth LOG | checker check N C THREADS LOG      (LOG is written by the checker, only read here)
// Settings as in run5d: PSET="a=.. dm=.. pr=.." BXL="cand bx cand bx ..". Restarting continues with the units LOG leaves open.
#include "eng5h.h"
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
typedef vector<pair<short,char>> Path;
static string str(const Path&p){if(p.empty())return "root";string s;for(auto&d:p){if(s.size())s+=',';s+=to_string(d.first)+":"+char('0'+d.second);}return s;}
static Path parse(const string&s){Path p;if(s=="root")return p;istringstream is(s);string w;while(getline(is,w,','))p.push_back({(short)stoi(w),(char)(w[w.find(':')+1]-'0')});return p;}
static vector<double> BL={0,3,0,3};static vector<int> CL={61,61,200,200};static vector<array<double,512>> BT;static vector<double> TL={0.4,3};static int sd=4;static map<string,vector<int>> wins;
static string region(const Path&p){Path q(p.begin(),p.begin()+min<size_t>(p.size(),9));return str(q);}
static mutex mx;static condition_variable cv;static atomic<bool> stopf{false};static u64 sent=0,hints=0;
static void send(const Path&p){string u=str(p);int32_t a=u.size(),b=HINT.size();lock_guard<mutex>l(mx);fwrite(&a,4,1,stdout);fwrite(u.data(),1,a,stdout);fwrite(&b,4,1,stdout);fwrite(HINT.data(),2,b,stdout);if(fflush(stdout)){fputs("checker gone\n",stderr);_Exit(1);}sent++;hints+=b;}
struct Run{Path p;vector<Path>open;u64 nodes=0;double t0,lim;int topd=0;bool ab=false;
 void dfs(St&s,int dep){if(!ab&&topd==0&&(nodes&31)==0&&nodes>0&&(stopf||now()-t0>lim))ab=true;if(ab)return;
  if(topd&&dep==topd&&nz(s.U)){open.push_back(p);HINT.push_back(3<<13);return;}
  nodes++;int x=look(s);if(x<=0)return;HINT.push_back(2<<13|x);
  int q[4];int m=kids(s,x,q);for(int i=0;i<m&&!ab;i++){p.push_back({(short)x,(char)q[i]});St t=s;put(t,x,q[i]);if(prop(t))dfs(t,dep+1);p.pop_back();}}};
static bool build(const Path&p,St&s){s=rootN();for(auto&d:p){int x=d.first,c=d.second;if(!tst(s.U,x)){if(!tst(s.S[c],x))return false;continue;}if(!tst(s.A[c],x))return false;put(s,x,c);if(!prop(s))return false;}return true;}
int main(int argc,char**argv){if(argc!=7)return 1;setN(atoi(argv[1]));NC=atoi(argv[2]);int T=atoi(argv[3]);double lim=atof(argv[4]);int td=atoi(argv[5]);string lf=argv[6];
 PP.cd=0;PP.a=.03;PP.cand=61;PP.dm=3000;PP.ix=14;PP.pr=10;PP.w3=14;PP.w4=14;double f[6]={3.2468,1.92,2.3693,2.2,1.02,1.2};for(int i=0;i<6;i++)PP.f[i]=f[i];PP.f[6]=PP.f[7]=1;
 if(const char*e=getenv("PSET")){istringstream is(e);string a;while(is>>a){auto q=a.find('=');string k=a.substr(0,q);double v=stod(a.substr(q+1));if(k=="a")PP.a=v;else if(k=="dm")PP.dm=v;else if(k=="ix")PP.ix=v;else if(k=="pr")PP.pr=v;else{fputs("bad PSET\n",stderr);return 1;}}}
 if(const char*e=getenv("TLIM")){istringstream is(e);TL.clear();double v;while(is>>v)TL.push_back(v);}
 initPar();if(const char*e=getenv("BXL")){BL.clear();CL.clear();istringstream is(e);double v;int k;while(is>>k>>v)CL.push_back(k),BL.push_back(v);if(BL.size()<3)return 1;}BT.resize(BL.size());for(size_t i=0;i<BL.size();i++)mkbx(BT[i].data(),BL[i]);
 deque<Path>Q;{unordered_set<string>open;vector<string>ord;ifstream in(lf);string l;bool any=false;map<string,vector<string>>ch;while(getline(in,l)){if(in.eof())break;istringstream is(l);string k,u,w;double t;size_t m;is>>k>>u>>t>>t>>t;auto&v=ch[u];if(k=="S"){is>>m;while(is>>w)v.push_back(w);}any=true;}
  if(const char*e=getenv("UNIT")){istringstream is(e);while(is>>l)Q.push_back(parse(l));} // only these units (for tests)
  else if(any){vector<string>st{"root"};while(st.size()){string u=st.back();st.pop_back();auto it=ch.find(u);if(it==ch.end()){Q.push_front(parse(u));continue;}for(auto&w:it->second)st.push_back(w);}}
  else{HINT.clear();Run r;r.t0=now();r.topd=td;St s=rootN();r.dfs(s,0);send(Path());mt19937_64 g(7);for(size_t i=r.open.size();i>1;i--)swap(r.open[i-1],r.open[g()%i]);for(auto&p:r.open)Q.push_back(p);}}
 if(const char*e=getenv("FIRST")){string f=e;stable_partition(Q.begin(),Q.end(),[&](const Path&p){return str(p).rfind(f,0)==0;});} // do these units first
 fprintf(stderr,"%zu open units\n",Q.size());int busy=0;double st=now();vector<thread>th;
 for(int w=0;w<T;w++)th.emplace_back([&]{unique_lock<mutex>l(mx);while(1){cv.wait(l,[&]{return stopf||!Q.empty()||!busy;});if(stopf||Q.empty())break;Path p=Q.front();Q.pop_front();busy++;l.unlock();
   Run r;St s;bool fin=false,known=false;string rg=region(p);HINT.clear();
   if(!build(p,s))fin=true;
   else{vector<int>od(BL.size());iota(od.begin(),od.end(),0);{lock_guard<mutex>g(mx);auto it=wins.find(rg);if(it!=wins.end())known=true,stable_sort(od.begin(),od.end(),[&](int a,int b){return it->second[a]>it->second[b];});}
    for(double L:TL)for(int c:od){if(fin||stopf)break;Run q;q.p=p;q.t0=now();q.lim=L;BXp=BT[c].data();CAND=CL[c];St t=s;HINT.clear();q.dfs(t,0);if(!q.ab){fin=true;r=q;lock_guard<mutex>g(mx);auto&w=wins[rg];w.resize(BL.size());w[c]++;}}
    if(!fin&&!stopf){Run q;q.p=p;q.topd=sd;int c=od[0];if(!known)c=2;BXp=BT[c].data();CAND=CL[c];St t=s;HINT.clear();q.dfs(t,0);r=q;fin=true;}}
   if(fin)send(p);l.lock();if(fin)for(auto&c:r.open)Q.push_front(c);busy--;cv.notify_all();}cv.notify_all();});
 thread wd([&]{while(1){this_thread::sleep_for(chrono::milliseconds(20));{lock_guard<mutex>l(mx);if(Q.empty()&&!busy)break;}if(now()-st>lim){stopf=true;cv.notify_all();break;}}});
 for(auto&t:th)t.join();wd.join();fclose(stdout);fprintf(stderr,"sent %llu units, %llu hints, %zu open, %.0f s\n",sent,hints,Q.size(),now()-st);}
