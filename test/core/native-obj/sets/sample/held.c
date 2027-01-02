/* Written by sets.py sample: 40 functions of the set `held` (README.md). */
struct S{int a;long b;int v[3];int bf:5;};int g; static int s; struct S gs; extern int id(int); extern int set(int,int*); extern void out(int);
int sg(int x){g=x;out(x);return x;} static int ws(int x){s=x;out(x);return x;} void sgs(int x){gs.a=x;gs.v[1]=x;}
/* h0: k = n; block: const int = k; then k=0; if */
int h0(int n,int m){int r=0;unsigned t=0;int k;k=n;const int q=k; k=0; if(q)t=t*3+1;else t=t*3+2; if(k)t=t*3+1;return r*31+t;}
/* h60: k = n; forhead: const int = !k; then k=0; if */
int h60(int n,int m){int r=0;unsigned t=0;int k;k=n;for(const int q=!k;;){k=0; if(q)t=t*3+1;else t=t*3+2; break;}if(k)t=t*3+1;return r*31+t;}
/* h128: k = n; body: const int = k==1; then k=0; if */
int h128(int n,int m){int r=0;unsigned t=0;int k;k=n;for(int i_=0;i_<m;i_++){const int q=k==1; k=0; if(q)t=t*3+1;else t=t*3+2;}if(k)t=t*3+1;return r*31+t;}
/* h380: k = n; back: const int = k==1; then k=0; if */
int h380(int n,int m){int r=0;unsigned t=0;int k;k=n;{int i_=0;L_:;{const int q=k==1; k=0; if(q)t=t*3+1;else t=t*3+2;}if(i_++<m)goto L_;}if(k)t=t*3+1;return r*31+t;}
/* h632: k = n; twice: const int = (signed char)k; then k=0; if */
int h632(int n,int m){int r=0;unsigned t=0;int k;k=n;const int q=(signed char)k; k=0; {const int q_=(signed char)k;k=0; if(q)t=t*3+1;else t=t*3+2; if(q_)t=t*3+1;else t=t*3+2; }if(k)t=t*3+1;return r*31+t;}
/* h885: n = n; chain: register int = (signed char)n; then n=!n; sw */
int h885(int n,int m){int r=0;unsigned t=0;int a_=(signed char)n;register int q=a_;n=!n; a_=m;switch((int)q){case 0:t=t*3+1;break;case 1:t=t*3+2;break;default:t=t*3;} if(n)t=t*3+1;return r*31+t;}
/* h1137: n = n; member: register int = (signed char)n; then n=!n; sw */
int h1137(int n,int m){int r=0;unsigned t=0;const struct S z_={.a=(signed char)n};n=!n; switch((int)z_.a){case 0:t=t*3+1;break;case 1:t=t*3+2;break;default:t=t*3;} if(n)t=t*3+1;return r*31+t;}
/* h1390: g = n; forturns: const int = g+1; then g=0; if */
int h1390(int n,int m){int r=0;unsigned t=0;g=n;for(const int q=g+1;m-->0;){if(q)t=t*3+1;else t=t*3+2; g=0;}if(g)t=t*3+1;return r*31+t;}
/* h1642: g = n; branch: const int = g+1; then g=0; if */
int h1642(int n,int m){int r=0;unsigned t=0;g=n;if(m&1){const int q=g+1; g=0; if(q)t=t*3+1;else t=t*3+2;}else{const int q=g+1; if(q)t=t*3+1;else t=t*3+2; g=0; if(q)t=t*3+1;else t=t*3+2;}if(g)t=t*3+1;return r*31+t;}
/* h1894: g = n; pointer: const int = g; then g=0; if */
int h1894(int n,int m){int r=0;unsigned t=0;g=n;const int*z_=&g;g=0; if((*z_))t=t*3+1;else t=t*3+2; if(g)t=t*3+1;return r*31+t;}
/* h2147: s = 0; stex: const long = ({s;}); then ws(m); val */
int h2147(int n,int m){int r=0;unsigned t=0;s=0;r+=({const long q=({s;}); ws(m); t=t*3+q; q;});if(s)t=t*3+1;return r*31+t;}
/* h2399: s = 0; loopchange: const long = ({s;}); then set(m,&s); val */
int h2399(int n,int m){int r=0;unsigned t=0;s=0;const long q=({s;}); for(int i_=0;i_<m;i_++){set(m,&s); t=t*3+q;}t=t*3+q; if(s)t=t*3+1;return r*31+t;}
/* h2652: gs.a = n; inner: const int = gs.a==1; then gs.a=0; if */
int h2652(int n,int m){int r=0;unsigned t=0;gs.a=n;{const int q=gs.a==1;{gs.a=0;}if(q)t=t*3+1;else t=t*3+2;}if(gs.a)t=t*3+1;return r*31+t;}
/* h2904: gs.a = n; chain3: const int = gs.a==1; then gs.a=0; if */
int h2904(int n,int m){int r=0;unsigned t=0;gs.a=n;int a_,b_;a_=gs.a==1;b_=a_;gs.a=0; a_=0;const int q=b_;b_=1;if(q)t=t*3+1;else t=t*3+2; if(gs.a)t=t*3+1;return r*31+t;}
/* h3156: gs.a = n; staticconst: const int = gs.a==1; then gs.a=0; if */
int h3156(int n,int m){int r=0;unsigned t=0;gs.a=n;static const int y_=1;const int q=gs.a==1; gs.a=0; if(y_&&q)t=t*3+1;if(q)t=t*3+1;else t=t*3+2; if(gs.a)t=t*3+1;return r*31+t;}
/* h3409: ls.a = n; body2: const _Bool = (signed char)ls.a; then set(m,&ls.a); val */
int h3409(int n,int m){int r=0;unsigned t=0;struct S ls={0};ls.a=n;while(m-->0){const _Bool q=(signed char)ls.a; t=t*3+q; set(m,&ls.a); t=t*3+q;}if(ls.a)t=t*3+1;return r*31+t;}
/* h3661: ls.a = n; ifchange: const _Bool = (signed char)ls.a; then ls.a=1; val */
int h3661(int n,int m){int r=0;unsigned t=0;struct S ls={0};ls.a=n;const _Bool q=(signed char)ls.a; if(m&1){ls.a=1;}t=t*3+q; if(ls.a)t=t*3+1;return r*31+t;}
/* h3914: ls.bf = n; block: const int = ls.bf+1; then ls.bf=0; if */
int h3914(int n,int m){int r=0;unsigned t=0;struct S ls={0};ls.bf=n;const int q=ls.bf+1; ls.bf=0; if(q)t=t*3+1;else t=t*3+2; if(ls.bf)t=t*3+1;return r*31+t;}
/* h4166: ls.bf = n; chain2: const int = ls.bf+1; then ls.bf=0; if */
int h4166(int n,int m){int r=0;unsigned t=0;struct S ls={0};ls.bf=n;const int a_=ls.bf+1;const int q=a_;ls.bf=0; if(q)t=t*3+1;else t=t*3+2; if(ls.bf)t=t*3+1;return r*31+t;}
/* h4418: ls.bf = n; literal: const int = ls.bf+1; then ls.bf=0; if */
int h4418(int n,int m){int r=0;unsigned t=0;struct S ls={0};ls.bf=n;const int*q_=(const int[]){ls.bf+1,1};ls.bf=0; if(q_[0])t=t*3+1;else t=t*3+2; if(ls.bf)t=t*3+1;return r*31+t;}
/* h4671: la[1] = n; body: const unsigned char = la[1]+1; then la[1]=m; gt */
int h4671(int n,int m){int r=0;unsigned t=0;int la[3]={0};la[1]=n;for(int i_=0;i_<m;i_++){const unsigned char q=la[1]+1; la[1]=m; if(q>0)t=t*3+1;else t=t*3+2;}if(la[1])t=t*3+1;return r*31+t;}
/* h4923: la[1] = n; back: const unsigned char = la[1]+1; then la[1]=m; gt */
int h4923(int n,int m){int r=0;unsigned t=0;int la[3]={0};la[1]=n;{int i_=0;L_:;{const unsigned char q=la[1]+1; la[1]=m; if(q>0)t=t*3+1;else t=t*3+2;}if(i_++<m)goto L_;}if(la[1])t=t*3+1;return r*31+t;}
/* h5175: la[1] = n; returned: const unsigned char = ({la[1];}); then la[1]=m; gt */
int h5175(int n,int m){int r=0;unsigned t=0;int la[3]={0};la[1]=n;const unsigned char q=({la[1];}); la[1]=m; if(q)return 7;if(la[1])t=t*3+1; if(q>0)t=t*3+1;else t=t*3+2;return r*31+t;}
/* h5428: la[m&1] = n; case: const int = la[h]<2&&m; then la[h]=0; if */
int h5428(int n,int m){int r=0;unsigned t=0;int la[3]={0};const int h=m&1;la[h]=n;switch(m){case 0:{const int q=la[h]<2&&m; la[h]=0; if(q)t=t*3+1;else t=t*3+2; break;}case 1:la[h]=0; default:{const int q=la[h]<2&&m; if(q)t=t*3+1;else t=t*3+2; la[h]=0; if(q)t=t*3+1;else t=t*3+2;}}if(la[h])t=t*3+1;return r*31+t;}
/* h5680: la[m&1] = n; array: const int = la[h]<2&&m; then la[h]=0; if */
int h5680(int n,int m){int r=0;unsigned t=0;int la[3]={0};const int h=m&1;la[h]=n;const int q_[2]={la[h]<2&&m,1};la[h]=0; if(q_[0])t=t*3+1;else t=t*3+2; if(la[h])t=t*3+1;return r*31+t;}
/* h5933: *p = 1; forhead: const volatile int = (*p)==1; then (*p)++; gt */
int h5933(int n,int m){int r=0;unsigned t=0;int k,*p=&k;(*p)=1;for(const volatile int q=(*p)==1;;){(*p)++; if(q>0)t=t*3+1;else t=t*3+2; break;}if((*p))t=t*3+1;return r*31+t;}
/* h6185: *p = 1; declarators: const volatile int = (*p)==1; then (*p)++; gt */
int h6185(int n,int m){int r=0;unsigned t=0;int k,*p=&k;(*p)=1;const volatile int q=(*p)==1,z_=((*p)=0,5);if(q>0)t=t*3+1;else t=t*3+2; (*p)++; if(q>0)t=t*3+1;else t=t*3+2; r+=z_;return r*31+t;}
/* h6437: *p = 1; assigned: const volatile int = (*p)==1; then (*p)++; gt */
int h6437(int n,int m){int r=0;unsigned t=0;int k,*p=&k;(*p)=1;int q;q=(*p)==1;(*p)++; if(q>0)t=t*3+1;else t=t*3+2; if((*p))t=t*3+1;return r*31+t;}
/* h6690: l = n; stex: const int = l?3:0; then l=0; if */
int h6690(int n,int m){int r=0;unsigned t=0;long l;l=n;r+=({const int q=l?3:0; l=0; if(q)t=t*3+1;else t=t*3+2; q;});if(l)t=t*3+1;return r*31+t;}
/* h6942: l = n; loopchange: const int = l?3:0; then l=0; if */
int h6942(int n,int m){int r=0;unsigned t=0;long l;l=n;const int q=l?3:0; for(int i_=0;i_<m;i_++){l=0; if(q)t=t*3+1;else t=t*3+2;}if(q)t=t*3+1;else t=t*3+2; if(l)t=t*3+1;return r*31+t;}
/* h7195: c = n; inner: const short = c?3:0; then if(m)c=0; loop */
int h7195(int n,int m){int r=0;unsigned t=0;signed char c;c=n;{const short q=c?3:0;{if(m)c=0;}while(q){t=t*3+1;break;}}if(c)t=t*3+1;return r*31+t;}
/* h7447: c = n; chain3: const short = c?3:0; then if(m)c=0; loop */
int h7447(int n,int m){int r=0;unsigned t=0;signed char c;c=n;int a_,b_;a_=c?3:0;b_=a_;if(m)c=0; a_=0;const short q=b_;b_=1;while(q){t=t*3+1;break;} if(c)t=t*3+1;return r*31+t;}
/* h7699: c = n; staticconst: const short = c?3:0; then if(m)c=0; loop */
int h7699(int n,int m){int r=0;unsigned t=0;signed char c;c=n;static const int y_=1;const short q=c?3:0; if(m)c=0; if(y_&&q)t=t*3+1;while(q){t=t*3+1;break;} if(c)t=t*3+1;return r*31+t;}
/* h7952: b = n; body2: const int = b+m; then b=0; if */
int h7952(int n,int m){int r=0;unsigned t=0;_Bool b;b=n;while(m-->0){const int q=b+m; if(q)t=t*3+1;else t=t*3+2; b=0; if(q)t=t*3+1;else t=t*3+2;}if(b)t=t*3+1;return r*31+t;}
/* h8204: b = n; ifchange: const int = b+m; then b=0; if */
int h8204(int n,int m){int r=0;unsigned t=0;_Bool b;b=n;const int q=b+m; if(m&1){b=0;}if(q)t=t*3+1;else t=t*3+2; if(b)t=t*3+1;return r*31+t;}
/* h8457: d = n; block: __auto_type = (int)d+m; then d=!(int)d; loop */
int h8457(int n,int m){int r=0;unsigned t=0;double d;d=n;__auto_type q=(int)d+m; d=!(int)d; while(q){t=t*3+1;break;} if((int)d)t=t*3+1;return r*31+t;}
/* h8709: d = n; chain2: __auto_type = (int)d+m; then d=!(int)d; loop */
int h8709(int n,int m){int r=0;unsigned t=0;double d;d=n;__auto_type a_=(int)d+m;__auto_type q=a_;d=!(int)d; while(q){t=t*3+1;break;} if((int)d)t=t*3+1;return r*31+t;}
/* h8961: d = n; literal: __auto_type = (int)d+m; then d=!(int)d; loop */
int h8961(int n,int m){int r=0;unsigned t=0;double d;d=n;const int*q_=(const int[]){(int)d+m,1};d=!(int)d; while(q_[0]){t=t*3+1;break;} if((int)d)t=t*3+1;return r*31+t;}
/* h9088: as found: const int m_=n;n=0;if(m_)return 1;return 2; */
int h9088(int n,int m){const int m_=n;n=0;if(m_)return 1;return 2;}
/* h9089: as found: int a,b;a=n;b=a;n=0;if(b)return 1;return 2; */
int h9089(int n,int m){int a,b;a=n;b=a;n=0;if(b)return 1;return 2;}
