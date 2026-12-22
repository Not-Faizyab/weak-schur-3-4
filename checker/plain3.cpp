// plain count of good 3-colourings of 1..N up to renaming; most constrained number first, everything straight from the definition
#include <cstdio>
#include <cstdlib>
#include <vector>
int N,col[128];long cnt=0;
bool ok(int y,int c){for(int a=1;a<=N;a++)if(a!=y&&col[a]==c)for(int b=a+1;b<=N;b++)if(b!=y&&col[b]==c){int s=y-a-b;if(s>b&&col[s]==c)return false;int d=y+a+b;if(d<=N&&col[d]==c)return false;}return true;}
void go(){int used=0;for(int i=1;i<=N;i++)if(col[i]>=used)used=col[i]+1;int best=9,bx=0,bm=0;
 for(int y=1;y<=N;y++)if(col[y]<0){int k=0,m=0;for(int c=0;c<3&&c<=used;c++)if(ok(y,c))k++,m|=1<<c;if(k<best){best=k;bx=y;bm=m;if(k<2)break;}}
 if(!bx){cnt++;return;}for(int c=0;c<3;c++)if(bm>>c&1){col[bx]=c;go();col[bx]=-1;}}
int main(int,char**v){N=atoi(v[1]);for(int&i:col)i=-1;col[1]=0;go();printf("N=%d: %ld\n",N,cnt);}
