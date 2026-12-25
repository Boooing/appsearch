// Générateur de niveaux de « Lumière ».
// Pour chaque niveau : tirage aléatoire, résolution exhaustive (2^n états),
// on garde uniquement les grilles à solution unique, et parmi elles la plus résistante
// à un joueur « au hasard intelligent » (marche gloutonne).
// gcc -O3 -march=native tools/gen.c -lm -o /tmp/gen && /tmp/gen <chapitre 0-5> <secondes par niveau>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
enum{E,MIR,SPL,WALL,SRC,FIL,CRY,DARK};
#define MX 80
static int W,H,N; static int T[MX],G[MX],ST[MX],M[MX],SD[MX]; // type, groupe(-1 fixe), état, masque, dir source
static int lit[MX]; static unsigned char seen[MX][4];
static int DX[4]={0,1,0,-1},DY[4]={-1,0,1,0};
static unsigned long long rs; static inline unsigned rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs>>20;}
static int R(int n){return rnd()%n;}
static int srcs[4],ns; static int nx[MX][4];
static void trace(int F){
  memset(lit,0,sizeof lit);memset(seen,0,sizeof seen);
  static int q[4096][3];int t=0;
  for(int i=0;i<ns;i++){int p=srcs[i];q[t][0]=nx[p][SD[p]];q[t][1]=SD[p];q[t++][2]=M[p];}
  while(t){t--;int p=q[t][0],d=q[t][1],m=q[t][2];
    while(p>=0){
      m&=~seen[p][d];if(!m)break;seen[p][d]|=m;
      int k=T[p];if(k==WALL||k==SRC)break;
      lit[p]|=m;
      if(k==FIL){m&=M[p];if(!m)break;}
      else if(k==MIR||k==SPL){int s=ST[p]^(G[p]>=0?(F>>G[p])&1:0);
        if(k==SPL){q[t][0]=nx[p][d];q[t][1]=d;q[t++][2]=m;}
        d=s?3-d:d^1;}
      p=nx[p][d];}
  }}
static int cr[16],nc,dk[8],nd; static signed char sc[1<<14];
static int place(int t){for(int k=0;k<200;k++){int p=R(N);if(T[p]==E){T[p]=t;return p;}}return -1;}
int main(int c,char**v){
  int ch=atoi(v[1]);double sec=atof(v[2]);rs=88172645463325252ULL+ch*7919*1000003ULL;for(int i=0;i<20;i++)rnd();
  for(int lv=0;lv<8;lv++){
    int big=lv>=4; W=ch<1&&lv<4?6:7; H=ch==0?(big?8:7):(big?9:8); N=W*H;
    int nm,nsp=0,nfix=0,nlink=0,nf=0,ndk=0,nsrc=1,ncr,col=0,minu;
    nm=8+lv/2;ncr=3+lv/3;minu=5+lv/2;
    if(ch==1){nm=7+lv/3;nsp=2+lv/4;ncr=4+lv/3;}
    if(ch==2){nm=8+lv/3;nsp=lv/4;col=1;nsrc=2+(lv>4);ncr=4+lv/4;nf=lv>1;}
    if(ch==3){nm=11+lv/2;nsp=1+lv/4;nlink=2+lv/3;nfix=1;ncr=4+lv/4;col=lv>3;nsrc=1+col;}
    if(ch==4){nm=9+lv/3;nsp=2;ndk=2+lv/3;ncr=4;nfix=1;col=lv>3;nsrc=1+col;}
    if(ch==5){nm=12+lv/4;nsp=2+lv/4;nlink=2+lv/4;ndk=2+lv/4;ncr=5;col=1;nsrc=2+lv/4;nf=1+lv/5;nfix=1;}
    int nw=3+R(3);double best=-1e9;static char out[4000],bo[4000];long tried=0,ok=0;
    clock_t t0=clock();
    while((double)(clock()-t0)/CLOCKS_PER_SEC<sec){tried++;
      memset(T,0,sizeof T);memset(ST,0,sizeof ST);
      for(int p=0;p<N;p++)for(int d=0;d<4;d++){int x=p%W+DX[d],y=p/W+DY[d];nx[p][d]=x<0||y<0||x>=W||y>=H?-1:y*W+x;}
      ns=0;int bad=0;int perm=R(3);
      for(int i=0;i<nsrc;i++){int d=R(4),p=d==0?(H-1)*W+R(W):d==2?R(W):d==1?R(H)*W:R(H)*W+W-1;
        if(T[p]){bad=1;break;}T[p]=SRC;SD[p]=d;M[p]=!col?7:(nsrc==2&&nf&&i==0&&R(2))?7:1<<((i+perm)%3);srcs[ns++]=p;}
      if(bad)continue;
      static int mv[40];int n=0;
      for(int i=0;i<nm+nsp;i++){int p=place(i<nsp?SPL:MIR);if(p<0){bad=1;break;}mv[n++]=p;ST[p]=R(2);G[p]=-1;}
      if(bad)continue;
      // ordre : [séparateurs][miroirs] ; liens pris au hasard
      int g=0;static int gs[40];memset(gs,0,sizeof gs);
      for(int i=n-1;i>0;i--){int j=R(i+1),t=mv[i];mv[i]=mv[j];mv[j]=t;}
      int i=nfix;for(int l=0;l<nlink;l++){int k=2+(R(3)==0);while(k--&&i<n){G[mv[i++]]=g;gs[g]++;}g++;}
      for(;i<n;i++){gs[g]=1;G[mv[i]]=g++;}
      if(g>14)continue;
      static int fl[4];for(int k=0;k<nf;k++){int p=place(FIL);fl[k]=p;M[p]=nf&&R(2)?7^(1<<R(3)):1<<R(3);}
      for(int k=0;k<nw;k++)place(WALL);
      trace(0); // la solution est l'état F=0
      int used=0,hit[16]={0};
      for(int k=0;k<n;k++){int p=mv[k];if(lit[p]){if(G[p]>=0){used|=1<<G[p];hit[G[p]]++;}}else if(T[p]==SPL||G[p]<0)bad=1;}
      for(int l=0;l<nlink;l++)if(hit[l]<2)bad=1;
      for(int k=0;k<nf;k++)if(!lit[fl[k]])bad=1;
      int nu=__builtin_popcount(used);if(bad||nu<minu||g-nu>3)continue;
      static int a[MX];int na=0;for(int p=0;p<N;p++)if(T[p]==E&&lit[p])a[na++]=p;
      if(na<ncr+2)continue;
      nc=nd=0;int mix=0;
      for(int k=0;k<ncr;k++){int j=R(na);if(col&&k<2)for(int z=0;z<12&&__builtin_popcount(lit[a[j]])<2;z++)j=R(na);
        int p=a[j];a[j]=a[--na];T[p]=CRY;M[p]=lit[p];cr[nc++]=p;mix+=__builtin_popcount(M[p])==2;}
      if(col&&!mix)continue;
      na=0;for(int p=0;p<N;p++)if(T[p]==E&&!lit[p])a[na++]=p;if(na<ndk)continue;
      for(int k=0;k<ndk;k++){int j=R(na),p=a[j];a[j]=a[--na];T[p]=DARK;dk[nd++]=p;}
      int want=1<<(g-nu),sol=0,sol2=0,S=1<<g;
      for(int F=0;F<S;F++){trace(F);int s=0,dl=0;for(int k=0;k<nc;k++)s+=lit[cr[k]]==M[cr[k]];for(int k=0;k<nd;k++)dl+=!!lit[dk[k]];
        sc[F]=s-dl;if(s==nc){sol2++;if(!dl&&++sol>want)break;}}
      if(sol!=want||(ndk&&sol2==sol))continue; // unique, et les ombres servent vraiment
      ok++;
      // départ : au moins 60 % des miroirs utiles sont faux
      int start=0,par=0,tg=(nu*6+9)/10+R(nu-(nu*6+9)/10+1);
      while(par<tg){int b=R(g);if((used>>b&1)&&!(start>>b&1)){start|=1<<b;par++;}}
      for(int b=0;b<g;b++)if(!(used>>b&1)&&R(2))start|=1<<b;
      int win=0;for(int r=0;r<400;r++){int F=start;for(int s=0;s<par*4&&sc[F]<nc;s++){int F2=F^(1<<R(g));if(sc[F2]>=sc[F]||R(12)==0)F=F2;}win+=sc[F]==nc;}
      int near=0;for(int F=0;F<S;F++)near+=sc[F]==nc-1;
      double hard=-log2((win+.5)/400)+.7*nu+.5*log2(1+near);
      if(sc[start]>nc/2)hard-=2;
      if(hard>best){best=hard;char*o=out;
        o+=sprintf(o,"{\"w\":%d,\"h\":%d,\"s\":[",W,H);
        #define LIST(cond,...) {int f=0;for(int p=0;p<N;p++)if(cond){if(f++)*o++=',';o+=sprintf(o,__VA_ARGS__);}}
        LIST(T[p]==SRC,"[%d,%d,%d]",p,SD[p],M[p]) o+=sprintf(o,"],\"m\":[");
        LIST(T[p]==MIR||T[p]==SPL,"[%d,%d,%d,%d]",p,T[p]==SPL,ST[p]^(G[p]>=0?start>>G[p]&1:0),G[p]) o+=sprintf(o,"],\"f\":[");
        LIST(T[p]==FIL,"[%d,%d]",p,M[p]) o+=sprintf(o,"],\"c\":[");
        LIST(T[p]==CRY,"[%d,%d]",p,M[p]) o+=sprintf(o,"],\"d\":[");
        LIST(T[p]==DARK,"%d",p) o+=sprintf(o,"],\"x\":[");
        LIST(T[p]==WALL,"%d",p) o+=sprintf(o,"],\"n\":%d,\"sol\":%d,\"used\":%d,\"par\":%d,\"hard\":%.1f,\"luck\":%.4f}",g,start&used,used,par,hard,win/400.);
        strcpy(bo,out);}
    }
    if(best<-1e8){fprintf(stderr,"ch%d lv%d RIEN (%ld)\n",ch,lv,tried);continue;}
    fprintf(stderr,"ch%d lv%d essais=%ld uniques=%ld dur=%.1f\n",ch,lv,tried,ok,best);puts(bo);fflush(stdout);
  }}
