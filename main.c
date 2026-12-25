// Exact census A(x) = #{n<=x : n = u+v, u,v powerful} for Erdos #1081.
// Powerful (squarefull): p|m => p^2|m; 1 counts as powerful (OEIS A001694).
// Generation: unique representation m = a^2 b^3 with b squarefree.
// Pair sums marked in a bitset up to XMAX; counts reported at checkpoints.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#define XMAX 1000000000L
static int cmp_u32(const void *a, const void *b){ uint32_t x=*(uint32_t*)a,y=*(uint32_t*)b; return (x>y)-(x<y); }
int main(void){
    // squarefree sieve up to XMAX^(1/3)=1000
    int B=1000; char *sqf=malloc(B+1); memset(sqf,1,B+1);
    for(int p=2;p*p<=B;p++){ int p2=p*p; for(int m=p2;m<=B;m+=p2) sqf[m]=0; }
    size_t cap=1<<17, n=0; uint32_t *pw=malloc(cap*sizeof(uint32_t));
    for(long b=1;b*b*b<=XMAX;b++) if(sqf[b]){
        long b3=b*b*b;
        for(long a=1;a*a*b3<=XMAX;a++){
            if(n==cap){cap*=2;pw=realloc(pw,cap*sizeof(uint32_t));}
            pw[n++]=(uint32_t)(a*a*b3);
        }
    }
    qsort(pw,n,sizeof(uint32_t),cmp_u32);
    // representation a^2 b^3, b squarefree, is unique: assert no duplicates
    for(size_t i=1;i<n;i++) if(pw[i]==pw[i-1]){fprintf(stderr,"duplicate powerful %u\n",pw[i]);return 1;}
    fprintf(stderr,"powerful <= %ld : %zu\n",XMAX,n);
    printf("powerful_count_le_1e9,%zu\n",n);
    // first terms for OEIS A001694 check
    printf("powerful_first20");
    for(int i=0;i<20;i++) printf(",%u",pw[i]);
    printf("\n");
    uint8_t *bits=calloc((XMAX+8)/8,1);
    long long pairs=0;
    for(size_t i=0;i<n;i++){
        long u=pw[i];
        if(u+1>XMAX) break;
        for(size_t j=i;j<n;j++){
            long s=u+pw[j];
            if(s>XMAX) break;
            bits[s>>3]|=(uint8_t)(1u<<(s&7)); pairs++;
        }
    }
    fprintf(stderr,"pairs marked (i<=j): %lld\n",pairs);
    long checks[]={10,100,1000,10000,100000,1000000,10000000,100000000,200000000,500000000,1000000000};
    double alpha=1.0-pow(2.0,-1.0/3.0);
    printf("x,A_x,A_x_over_x_logx_pow_minus_alpha,A_x_sqrt_logx_over_x\n");
    long prev=0; long long cnt=0;
    for(int ci=0;ci<11;ci++){
        long x=checks[ci];
        for(long s=prev+1;s<=x;s++) if(bits[s>>3]>>(s&7)&1) cnt++;
        prev=x;
        double lx=log((double)x);
        printf("%ld,%lld,%.10f,%.10f\n",x,cnt,cnt/((double)x/pow(lx,alpha)),cnt*sqrt(lx)/x);
    }
    // support <=200 for OEIS A076871 check
    printf("support_le_200");
    for(long s=1;s<=200;s++) if(bits[s>>3]>>(s&7)&1) printf(",%ld",s);
    printf("\n");
    return 0;
}
