// Independent second implementation: prime-exponent (Legendre floor-sum)
// criterion sum_i v_p(a_i!) <= v_p(n!) for all p, loops in reverse order.
// Usage: ./g4_alt N table.txt   (writes n g4(n) only)
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
  int N=atoi(argv[1]); int LIM=N+48;
  vector<int> primes; vector<bool> comp(LIM+1,false);
  for(int i=2;i<=LIM;i++) if(!comp[i]){primes.push_back(i);
    if(1LL*i*i<=LIM) for(int j=i*i;j<=LIM;j+=i) comp[j]=true;}
  int P=primes.size();
  // vp[p][x] = v_p(x!)
  vector<vector<short>> vp(P, vector<short>(LIM+1,0));
  for(int i=0;i<P;i++) for(int x=0;x<=LIM;x++){
    int t=0; for(long long q=primes[i];q<=x;q*=primes[i]) t+=x/q;
    vp[i][x]=(short)t;
  }
  vector<int> g(N+1,0);
  long long quads=0;
  for(int d=N;d>=1;d--) for(int c=d;c>=1;c--){
    if(2*c+2> LIM) continue;
    for(int b=c;b>=1;b--){
      if(b+2*c+1>LIM) continue;
      for(int a=b;a>=1;a--){
        int S=a+b+c+d; if(S>LIM) continue;
        quads++;
        int rhi=min({S-d,48});
        for(int r=rhi;r>=max(S-N,0);r--){
          int n=S-r; if(n<d||r<=g[n]) continue;
          bool ok=true;
          for(int i=0;i<P&&primes[i]<=d;i++){
            if(vp[i][a]+vp[i][b]+vp[i][c]+vp[i][d]>vp[i][n]){ok=false;break;}
          }
          if(ok) g[n]=r;
        }
      }
    }
  }
  fprintf(stderr,"alt N=%d quads=%lld\n",N,quads);
  FILE*f=fopen(argv[2],"w");
  for(int n=1;n<=N;n++) fprintf(f,"%d %d\n",n,g[n]);
  fclose(f);
  return 0;
}
