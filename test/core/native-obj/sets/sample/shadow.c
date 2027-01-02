/* Written by sets.py sample: 40 functions of the set `shadow` (README.md). */
#ifdef ASK_
extern void held_(void) __attribute__((error("held")));
#define HOLD {int q_=1;q_=0;if(q_)held_();}
#else
#define HOLD
#endif
extern int k; int g; extern int hit(int); extern int id(int); extern void out(int); extern int set(int,int*);
static inline __attribute__((always_inline)) int wide(int a){int r=0;if(a>255){r=1;HOLD if(a>100000)r+=hit(1);}return r;}
static inline __attribute__((always_inline)) int small(int a){int r=0;if(a<2)r=5;else{r=1;HOLD if(a>100000)r+=hit(1);}return r;}
static inline __attribute__((always_inline)) int bits(int a){HOLD return a&~255?1:a&~1?2:3;}
static inline __attribute__((always_inline)) int wide_k(int k){int r=0;if(k>255){r=1;HOLD if(k>100000)r+=hit(1);}return r;}
static inline __attribute__((always_inline)) int own_k(int a){int k=a;HOLD if(k>255)return 1;return k&~7?2:3;}
static inline __attribute__((always_inline)) int two_k(int k){int r;HOLD {int j=k;int k=1;if(j>1)k=j;r=k>255?1:k>1?2:3;}return r*4+(k>255?1:k>1?2:3);}
static inline __attribute__((always_inline)) int set_k(int k,int v){HOLD int j=k;k=v;if(k>255)return 1+(j>255);return 3+(j>255);}
static inline __attribute__((always_inline)) long long_k(long k){HOLD if(k>0xffffffffl)return 1;if(k>255)return 2;return 3;}
static inline __attribute__((always_inline)) int char_k(signed char k){HOLD if(k<0)return 1;if(k>5)return 2;return 3;}

/* s28: int k=300; ored: int k, j */
int s28(int n,int m){int r=0;unsigned t=0;int k=300;int j=k;{int k=1;if(n)k|=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+(int)(k&7);return r*31+t;}
/* s84: int k=300; deep: int k, j */
int s84(int n,int m){int r=0;unsigned t=0;int k=300;int j=k;{int k=j;{int j=k;int k=1;if(m)k=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+own_k(k);}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s140: int k=300; loopset: int k, j */
int s140(int n,int m){int r=0;unsigned t=0;int k=300;int j=k;for(int i_=0;i_<m;i_++){int k=1;if(i_)k=j;t=t*7+wide(k);t=t*7+small(k); k=j;}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s161: int k=300; forhead: signed char k, 300 */
int s161(int n,int m){int r=0;unsigned t=0;int k=300;long j=k;for(signed char k=300;;){t=t*7+char_k(k);t=t*7+bits(k); break;}t=t*7+small(k);t=t*7+wide_k(k);return r*31+t;}
/* s424: int k=300; case: int k, n?j:1 */
int s424(int n,int m){int r=0;unsigned t=0;int k=300;int j=k;switch(m){case 0:{int k=n?j:1;t=t*7+wide(k);t=t*7+small(k);}case 1:t=t*7+(int)(k&7); break;default:{int k=1;t=t*7+wide(k);t=t*7+small(k); k=j; t=t*7+wide(k);t=t*7+small(k);}}if(k==300)t=t*7+1;else t=t*7+2;return r*31+t;}
/* s480: int k=300; addressed: int k, n?j:1 */
int s480(int n,int m){int r=0;unsigned t=0;int k=300;int j=k;{int k=1;set(n?j:1,&k);t=t*7+wide(k);t=t*7+small(k);}t=t*7+own_k(k);return r*31+t;}
/* s596: int k=1; deep: int k, n */
int s596(int n,int m){int r=0;unsigned t=0;int k=1;int j=k;{int k=n;{int j=k;int k=1;if(m)k=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+set_k(k,n);}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s798: int k=1; static: int k, j */
int s798(int n,int m){int r=0;unsigned t=0;int k=1;int j=k;{static int k=1;k=j;t=t*7+wide(k);t=t*7+small(k);}if(!k)t=t*7+1;else t=t*7+2;return r*31+t;}
/* s1092: const int k=300; deep: int k, j */
int s1092(int n,int m){int r=0;unsigned t=0;const int k=300;int j=k;{int k=j;{int j=k;int k=1;if(m)k=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+own_k(k);}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s1116: const int k=300; after: int k, j&1 */
int s1116(int n,int m){int r=0;unsigned t=0;const int k=300;int j=k;{int k=j&1;t=t*7+wide(k);t=t*7+small(k); k|=300; t=t*7+wide(k);t=t*7+small(k);}t=t*7+set_k(k,j&1);return r*31+t;}
/* s1432: const int k=300; case: int k, n?j:1 */
int s1432(int n,int m){int r=0;unsigned t=0;const int k=300;int j=k;switch(m){case 0:{int k=n?j:1;t=t*7+wide(k);t=t*7+small(k);}case 1:t=t*7+(int)(k&7); break;default:{int k=1;t=t*7+wide(k);t=t*7+small(k); k=j; t=t*7+wide(k);t=t*7+small(k);}}if(k==300)t=t*7+1;else t=t*7+2;return r*31+t;}
/* s1435: const int k=300; case: short k, 300 */
int s1435(int n,int m){int r=0;unsigned t=0;const int k=300;int j=k;switch(m){case 0:{short k=300;t=t*7+long_k(k);t=t*7+wide_k(k);}case 1:t=t*7+wide(k);if(k>1){t=t*7+1;if(k>255)t=t*7+3;} break;default:{short k=1;t=t*7+two_k(k);t=t*7+wide(k); k=1; t=t*7+bits(k);if(k==300)t=t*7+1;else t=t*7+2;}}t=t*7+(int)(k&7);t=t*7+bits(k);return r*31+t;}
/* s1596: int k=n?300:1; deep: int k, j */
int s1596(int n,int m){int r=0;unsigned t=0;int k=n?300:1;int j=k;{int k=j;{int j=k;int k=1;if(m)k=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+own_k(k);}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s1753: int k=n?300:1; typeof2: short k, 1 */
int s1753(int n,int m){int r=0;unsigned t=0;int k=n?300:1;long j=k;{__typeof__(k) z_=k,k=1;switch((int)k){case 1:t=t*7+1;break;case 300:t=t*7+2;break;default:t=t*7+3;}t=t*7+small(k); r+=z_&3;}t=t*7+bits(k);if(k==300)t=t*7+1;else t=t*7+2;return r*31+t;}
/* s1936: int k=n?300:1; case: int k, n?j:1 */
int s1936(int n,int m){int r=0;unsigned t=0;int k=n?300:1;int j=k;switch(m){case 0:{int k=n?j:1;t=t*7+wide(k);t=t*7+small(k);}case 1:t=t*7+(int)(k&7); break;default:{int k=1;t=t*7+wide(k);t=t*7+small(k); k=j; t=t*7+wide(k);t=t*7+small(k);}}if(k==300)t=t*7+1;else t=t*7+2;return r*31+t;}
/* s2072: signed char k=n?-3:5; call: int k, j */
int s2072(int n,int m){int r=0;unsigned t=0;signed char k=n?-3:5;int j=k;{int k=j;out((int)j); t=t*7+wide(k);t=t*7+small(k);}out((int)j); t=t*7+set_k(k,j);return r*31+t;}
/* s2116: signed char k=n?-3:5; after: int k, 1 */
int s2116(int n,int m){int r=0;unsigned t=0;signed char k=n?-3:5;int j=k;{int k=1;t=t*7+wide(k);t=t*7+small(k); k=j; t=t*7+wide(k);t=t*7+small(k);}t=t*7+own_k(k);return r*31+t;}
/* s2390: signed char k=n?-3:5; member: int k, j&1 */
int s2390(int n,int m){int r=0;unsigned t=0;signed char k=n?-3:5;int j=k;{struct{int k;int j;}z_={.k=j&1};z_.j=k;t=t*7+wide(k);t=t*7+small(k); r+=(z_.k==z_.j);}t=t*7+long_k(k);return r*31+t;}
/* s2548: unsigned long k=(1ul<<40)+n; ored: int k, j */
int s2548(int n,int m){int r=0;unsigned t=0;unsigned long k=(1ul<<40)+n;long j=k;{int k=1;if(n)k|=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+(int)(k&7);return r*31+t;}
/* s2660: unsigned long k=(1ul<<40)+n; loopset: int k, j */
int s2660(int n,int m){int r=0;unsigned t=0;unsigned long k=(1ul<<40)+n;long j=k;for(int i_=0;i_<m;i_++){int k=1;if(i_)k=j;t=t*7+wide(k);t=t*7+small(k); k=j;}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s2710: unsigned long k=(1ul<<40)+n; stex: int k, n */
int s2710(int n,int m){int r=0;unsigned t=0;unsigned long k=(1ul<<40)+n;long j=k;r+=({int k=n;t=t*7+wide(k);t=t*7+small(k); id(1);});t=t*7+small(k);return r*31+t;}
/* s3027: int k=n; block: unsigned char k, 1 */
int s3027(int n,int m){int r=0;unsigned t=0;int k=n;int j=k;{unsigned char k=1;t=t*7+wide_k(1)+wide_k(k);if(k==300)t=t*7+1;else t=t*7+2;}if(k==300)t=t*7+1;else t=t*7+2;t=t*7+bits(k);return r*31+t;}
/* s3052: int k=n; ored: int k, j */
int s3052(int n,int m){int r=0;unsigned t=0;int k=n;int j=k;{int k=1;if(n)k|=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+(int)(k&7);return r*31+t;}
/* s3164: int k=n; loopset: int k, j */
int s3164(int n,int m){int r=0;unsigned t=0;int k=n;int j=k;for(int i_=0;i_<m;i_++){int k=1;if(i_)k=j;t=t*7+wide(k);t=t*7+small(k); k=j;}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s3346: int k=n; extern: int k, j */
int s3346(int n,int m){int r=0;unsigned t=0;int k=n;int j=k;{extern int k;k=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+two_k(k);return r*31+t;}
/* s3664: int k=300,*p=&k;*p=n+300; loop: int k, j&1 */
int s3664(int n,int m){int r=0;unsigned t=0;int k=300,*p=&k;*p=n+300;int j=k;for(int i_=0;i_<m;i_++){t=t*7+wide(k);t=t*7+small(k); int k=j&1;t=t*7+(int)(k&7);}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s3981: int k=300,*p=&k;*p=n+300; array: unsigned char k, n?j:1 */
int s3981(int n,int m){int r=0;unsigned t=0;int k=300,*p=&k;*p=n+300;long j=k;{int z_[2]={n?j:1,1};int*k=z_;r+=k[0]&7;r+=k[1];}t=t*7+wide_k(k);if(k>1){t=t*7+1;if(k>255)t=t*7+3;}return r*31+t;}
/* s4124: _Bool k=n; deep: int k, n */
int s4124(int n,int m){int r=0;unsigned t=0;_Bool k=n;int j=k;{int k=n;{int j=k;int k=1;if(m)k=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+set_k(k,n);}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s4300: _Bool k=n; sizeof: int k, 1 */
int s4300(int n,int m){int r=0;unsigned t=0;_Bool k=n;int j=k;{int k=sizeof k;t=t*7+wide(k);t=t*7+small(k);}t=t*7+(k<0);return r*31+t;}
/* s4617: static int k;k=n*200; twice: _Bool k, j&1 */
int s4617(int n,int m){int r=0;unsigned t=0;static int k;k=n*200;long j=k;{_Bool k=j&1;t=t*7+(int)(k&7);if(k>1){t=t*7+1;if(k>255)t=t*7+3;}}{_Bool k=1;if(k<=255)t=t*7+1;else if(k==300)t=t*7+2;t=t*7+wide(k);}t=t*7+own_k(k);t=t*7+small(k);return r*31+t;}
/* s4935: static int k;k=n*200; typedef: unsigned char k, 300 */
int s4935(int n,int m){int r=0;unsigned t=0;static int k;k=n*200;int j=k;{typedef signed char k;k z_=300;r+=z_&7;}t=t*7+wide_k(1)+wide_k(k);if(k==300)t=t*7+1;else t=t*7+2;return r*31+t;}
/* s5124: register int k=m; deep: int k, j */
int s5124(int n,int m){int r=0;unsigned t=0;register int k=m;int j=k;{int k=j;{int j=k;int k=1;if(m)k=j;t=t*7+wide(k);t=t*7+small(k);}t=t*7+own_k(k);}t=t*7+wide(k);t=t*7+small(k);return r*31+t;}
/* s5253: register int k=m; stexshadow: long k, 1 */
int s5253(int n,int m){int r=0;unsigned t=0;register int k=m;long j=k;{long z_=({int k=1;if(m)k=1;t=t*7+(k<0);if(k>1){t=t*7+1;if(k>255)t=t*7+3;} k;});if(k>1){t=t*7+1;if(k>255)t=t*7+3;}t=t*7+wide(k); r+=z_&7;}t=t*7+char_k(k);t=t*7+small(k);return r*31+t;}
/* s5464: register int k=m; case: int k, n?j:1 */
int s5464(int n,int m){int r=0;unsigned t=0;register int k=m;int j=k;switch(m){case 0:{int k=n?j:1;t=t*7+wide(k);t=t*7+small(k);}case 1:t=t*7+(int)(k&7); break;default:{int k=1;t=t*7+wide(k);t=t*7+small(k); k=j; t=t*7+wide(k);t=t*7+small(k);}}if(k==300)t=t*7+1;else t=t*7+2;return r*31+t;}
/* s5571: int k=1;if(n)k|=300; written: _Bool k, (m?300:j) */
int s5571(int n,int m){int r=0;unsigned t=0;int k=1;if(n)k|=300;int j=k;{_Bool k=1;if(n)k=(m?300:j);t=t*7+small(k);if(k==300)t=t*7+1;else t=t*7+2;}t=t*7+set_k(k,(m?300:j));t=t*7+bits(k);return r*31+t;}
/* s5889: int k=1;if(n)k|=300; label: unsigned char k, n */
int s5889(int n,int m){int r=0;unsigned t=0;int k=1;if(n)k|=300;long j=k;if(m)goto k;r++;k:t=t*7+wide_k(k);if(k>1){t=t*7+1;if(k>255)t=t*7+3;}return r*31+t;}
/* s6048: as found: int k=300;int j=k;{int k=1;if(n)k=j;return wide(k)*10+small(k);} */
int s6048(int n,int m){int k=300;int j=k;{int k=1;if(n)k=j;return wide(k)*10+small(k);}}
/* s6049: as found: int k=300;int j=k;{int k=1;if(n)k|=j;return wide(k);} */
int s6049(int n,int m){int k=300;int j=k;{int k=1;if(n)k|=j;return wide(k);}}
/* s6050: as found: int a=n?300:1;{int r=a;int a=0;if(n>1)a=r;return wide(a);} */
int s6050(int n,int m){int a=n?300:1;{int r=a;int a=0;if(n>1)a=r;return wide(a);}}
/* s6051: as found: int k=1;if(n)k=k|300;if(n>2)k=k^7;return wide(k); */
int s6051(int n,int m){int k=1;if(n)k=k|300;if(n>2)k=k^7;return wide(k);}
