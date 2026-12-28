// Exact g_4(n) for 1<=n<=N (Erdos Problem 400, k=4):
//   g_4(n) = max(a+b+c+d-n) over positive integers a,b,c,d with a!b!c!d! | n!.
// Each a_i <= n (else a_i! > n! >= a!b!c!d!), so sort a<=b<=c<=d<=n.
// Legendre: v_p(m!) = (m - s_p(m))/(p-1), so a!b!c!d! | n! iff for every
// prime p, with r = a+b+c+d-n:  r <= s_p(a)+s_p(b)+s_p(c)+s_p(d)-s_p(n).
// For N<=2000<2^11, s_2(a_i)<=11, hence r<=43; the cap RMAX=48 is safe.
// Enumerates every quadruple a<=b<=c<=d<=N with a+b+c+d<=N+RMAX and updates
// every n in [d,N] it improves. Exact integer arithmetic; no solver.
// Usage: ./g4 N table.txt [checkpoint.txt] [seed_g3.txt]
// Optional seed: rows "n g3 a b c" with a!b!c! | n! give the valid lower
// bound g_4(n) >= g3+1 (append a fourth argument 1), used only for pruning;
// without it the seed bound g_4(n) >= 3 (witness 1,1,1,n) is used.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static int N,RMAX=48;
static unsigned short *ds; // ds[pidx*(LIM+1)+x] = s_{primes[pidx]}(x)
static int primes[10000],np;
static int *g,*wa,*wb,*wc,*wd;
static int digit_sum(int x,int p){int t=0;while(x){t+=x%p;x/=p;}return t;}
static void write_table(const char*path){
  char tmp[1024]; snprintf(tmp,sizeof tmp,"%s.tmp",path);
  FILE*f=fopen(tmp,"w"); if(!f)return;
  for(int n=1;n<=N;n++)fprintf(f,"%d %d %d %d %d %d\n",n,g[n],wa[n],wb[n],wc[n],wd[n]);
  fclose(f); rename(tmp,path);
}
int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"usage: g4 N table.txt [checkpoint.txt]\n");return 2;}
  N=atoi(argv[1]);
  if(N<1||N>2000){fprintf(stderr,"N must be in 1..2000 (RMAX bound)\n");return 2;}
  int LIM=N+RMAX, L1=LIM+1;
  char*comp=calloc((size_t)LIM+1,1);
  for(int i=2;i<=LIM;i++) if(!comp[i]){primes[np++]=i;
    if((long long)i*i<=LIM)for(int j=i*i;j<=LIM;j+=i)comp[j]=1;}
  ds=malloc((size_t)np*(size_t)L1*2);
  for(int i=0;i<np;i++)for(int x=0;x<=LIM;x++)
    ds[(size_t)i*L1+x]=(unsigned short)digit_sum(x,primes[i]);
  g=malloc((size_t)(N+1)*sizeof(int)); wa=malloc((size_t)(N+1)*sizeof(int));
  wb=malloc((size_t)(N+1)*sizeof(int)); wc=malloc((size_t)(N+1)*sizeof(int));
  wd=malloc((size_t)(N+1)*sizeof(int));
  memset(g,0,(size_t)(N+1)*sizeof(int));
  for(int n=1;n<=N;n++){g[n]=3;wa[n]=1;wb[n]=1;wc[n]=1;wd[n]=n;}
  if(argc>4){FILE*sf=fopen(argv[4],"r"); if(!sf){perror("seed");return 2;}
    int n,g3,a,b,c;
    while(fscanf(sf,"%d %d %d %d %d",&n,&g3,&a,&b,&c)==5){
      if(n<1||n>N)continue;
      if(a+b+c-n!=g3){fprintf(stderr,"bad seed row n=%d\n",n);return 2;}
      if(g3+1>g[n]){g[n]=g3+1;wa[n]=1;wb[n]=a;wc[n]=b;wd[n]=c;}
    }
    fclose(sf);}
  // Sliding-window (width RMAX+1) minima of LB, s_3(n), s_5(n) for pruning.
  int *minLB=malloc((size_t)(N+2)*sizeof(int));
  int *minS3=malloc((size_t)(N+2)*sizeof(int));
  int *minS5=malloc((size_t)(N+2)*sizeof(int));
  for(int lo=1;lo<=N;lo++){int hi=lo+RMAX; if(hi>N)hi=N;
    int m1=1000,m3=1000,m5=1000;
    for(int n=lo;n<=hi;n++){if(g[n]<m1)m1=g[n];
      if(ds[L1+n]<m3)m3=ds[L1+n]; if(ds[2*L1+n]<m5)m5=ds[2*L1+n];}
    minLB[lo]=m1;minS3[lo]=m3;minS5[lo]=m5;}
  long long quads=0,checked=0;
  time_t t0=time(NULL);
  for(int a=1;a<=N;a++){
    if(a%25==0){printf("progress a=%d/%d quads=%lld elapsed=%lds\n",a,N,quads,
      (long)(time(NULL)-t0));fflush(stdout);
      if(argc>3)write_table(argv[3]);}
    for(int b=a;b<=N;b++){
      if(a+3*b>LIM)break;
      int D2ab=ds[a]+ds[b], D3ab=ds[L1+a]+ds[L1+b], D5ab=ds[2*L1+a]+ds[2*L1+b];
      for(int c=b;c<=N;c++){
        if(a+b+2*c>LIM)break;
        int D2abc=D2ab+ds[c], D3abc=D3ab+ds[L1+c], D5abc=D5ab+ds[2*L1+c];
        for(int d=c;d<=N;d++){
          int S=a+b+c+d; if(S>LIM)break;
          quads++;
          int rlo=S-N; if(rlo<0)rlo=0;
          int rhi=S-d; if(rhi>RMAX)rhi=RMAX;
          int D2=D2abc+ds[d];
          if(rhi>D2-1)rhi=D2-1; // s_2(n)>=1
          if(rhi<rlo)continue;
          int D3=D3abc+ds[L1+d];
          int D5=D5abc+ds[2*L1+d];
          int nlo=S-RMAX; if(nlo<d)nlo=d; if(nlo<1)nlo=1;
          if(nlo>N)continue;
          if(rlo<minLB[nlo]+1)rlo=minLB[nlo]+1;
          if(rhi<rlo)continue;
          if(rlo>D3-minS3[nlo])continue;
          if(rlo>D5-minS5[nlo])continue;
          for(int r=rhi;r>=rlo;r--){
            int n=S-r; if(n<d||n<1)continue;
            if(r<=g[n])continue;
            if(r>D2-ds[n])continue;
            if(r>D3-ds[L1+n])continue;
            if(r>D5-ds[2*L1+n])continue;
            checked++;
            int ok=1;
            for(int i=3;i<np&&primes[i]<=d;i++){
              size_t base=(size_t)i*L1;
              if(r>ds[base+a]+ds[base+b]+ds[base+c]+ds[base+d]-ds[base+n]){ok=0;break;}
            }
            if(ok){g[n]=r;wa[n]=a;wb[n]=b;wc[n]=c;wd[n]=d;}
          }
        }
      }
    }
  }
  printf("N=%d quads=%lld full_checks=%lld elapsed=%lds\n",N,quads,checked,
    (long)(time(NULL)-t0));
  long long sum=0; int best=0;
  for(int n=1;n<=N;n++){sum+=g[n]; if(g[n]>best){best=g[n];
    printf("record g4=%d at n=%d witness %d %d %d %d\n",best,n,wa[n],wb[n],wc[n],wd[n]);}}
  printf("sum g4(1..%d)=%lld mean=%.6f max=%d\n",N,sum,(double)sum/N,best);
  write_table(argv[2]);
  return 0;
}
