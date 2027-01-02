/* Written by sets.py sample: 40 functions of the set `where` (README.md). */
struct S{int a;long b;int v[3];int bf:5;};int g; static int s; static int ea[4]={0,1,2,3}; extern int veil(int); extern int id(int); extern int set(int,int*); extern void out(int);
int sg(int x){g=x;out(x);return x;} static int ws(int x){s=x;out(x);return x;} static inline int inl(int*p,int x){*p=x;return x;}
/* w0: k = 0; for: asg in place 0, if in place 0 */
int w0(int n,int m){int r=0;unsigned t=0;int k;k=0;for((k=n),({if(k)t=t*3+1;else t=t*3+2;0;});m-->0;0){}return r*31+t;}
/* w100: k = 0; for2: asg in place 0, if in place 0 */
int w100(int n,int m){int r=0;unsigned t=0;int k;k=0;for((k=n),({if(k)t=t*3+1;else t=t*3+2;0;});(1)&&m-->0;0);return r*31+t;}
/* w200: k = 0; fordecl: asg in place 0, if in place 0 */
int w200(int n,int m){int r=0;unsigned t=0;int k;k=0;for(int i_=((k=n),({if(k)t=t*3+1;else t=t*3+2;0;})),j_=(3);i_<m;i_++){r+=j_;}return r*31+t;}
/* w382: k = 1; forbreak: asg in place 0, if in place 2 */
int w382(int n,int m){int r=0;unsigned t=0;int k;k=1;for(int i_=0;;i_++,((k=n),0)){if(({if(k)t=t*3+1;else t=t*3+2;i_>=m;}))break;}return r*31+t;}
/* w688: k = 0; fornone: asg in place 0, if in place 0 */
int w688(int n,int m){int r=0;unsigned t=0;int k;k=0;for((k=n),({if(k)t=t*3+1;else t=t*3+2;0;});0;0){}return r*31+t;}
/* w1143: k = 1; whilecont: inc in place 4, val in place 0 */
int w1143(int n,int m){int r=0;unsigned t=0;int k;k=1;while(m-->0){t=t*3+k;if(m==1){continue;}}(k++,k);return r*31+t;}
/* w1532: k = 0; if: asg in place 0, if in place 0 */
int w1532(int n,int m){int r=0;unsigned t=0;int k;k=0;if((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;})){}else{}return r*31+t;}
/* w1596: k = 0; if1: asg in place 0, if in place 0 */
int w1596(int n,int m){int r=0;unsigned t=0;int k;k=0;if((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))r+=5;return r*31+t;}
/* w1632: k = 0; ifnot: asg in place 0, if in place 0 */
int w1632(int n,int m){int r=0;unsigned t=0;int k;k=0;if(!((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))){}else{}return r*31+t;}
/* w1760: k = 0; elseif: asg in place 0, if in place 0 */
int w1760(int n,int m){int r=0;unsigned t=0;int k;k=0;if((k=n),({if(k)t=t*3+1;else t=t*3+2;m==0;})){}else if(m==1){}else if(m==2){}else{}return r*31+t;}
/* w1907: s = 1 by a test; elseif: scall in place 4, tern in place 4 */
int w1907(int n,int m){int r=0;unsigned t=0;s=veil(1);if(s!=1)return 77;if(m==0){}else if(m==1){}else if(ws(n),(t=t*3+(s?1:2),m==2)){}else{}return r*31+t;}
/* w2044: k = 0; elseand: asg in place 1, if in place 1 */
int w2044(int n,int m){int r=0;unsigned t=0;int k;k=0;if(m==0){}else if(((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))&&(m&2)){}else{}return r*31+t;}
/* w2260: k = 0; ifand: asg in place 0, if in place 0 */
int w2260(int n,int m){int r=0;unsigned t=0;int k;k=0;if(((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))&&(m&2)){}else{}return r*31+t;}
/* w2360: k = 0; ifor: asg in place 0, if in place 0 */
int w2360(int n,int m){int r=0;unsigned t=0;int k;k=0;if(((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))||(m&2)){}else{}return r*31+t;}
/* w2460: k = 0; ifandor: asg in place 0, if in place 0 */
int w2460(int n,int m){int r=0;unsigned t=0;int k;k=0;if((((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))&&(m&2))||(m==0)){}else{}return r*31+t;}
/* w2604: k = 0; iforand: asg in place 0, if in place 0 */
int w2604(int n,int m){int r=0;unsigned t=0;int k;k=0;if((((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))||(m==2))&&(m!=1)){}return r*31+t;}
/* w2672: k = 0; iforand: asg in place 3, if in place 2 */
int w2672(int n,int m){int r=0;unsigned t=0;int k;k=0;if(((m&1)||(m==2))&&(({if(k)t=t*3+1;else t=t*3+2;m!=1;}))){(k=n);}return r*31+t;}
/* w2704: k = 0; ifcomma: asg in place 0, if in place 0 */
int w2704(int n,int m){int r=0;unsigned t=0;int k;k=0;if(((k=n),({if(k)t=t*3+1;else t=t*3+2;0;})),(m&1)){}else{}return r*31+t;}
/* w2804: k = 0; iftern: asg in place 0, if in place 0 */
int w2804(int n,int m){int r=0;unsigned t=0;int k;k=0;if(((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))?(m&2):(1)){}else{}return r*31+t;}
/* w2948: k = 0; ifret: asg in place 0, if in place 0 */
int w2948(int n,int m){int r=0;unsigned t=0;int k;k=0;if((k=n),({if(k)t=t*3+1;else t=t*3+2;m==1;})){return 1000+r*31+t;}return r*31+t;}
/* w3056: k = 0; switch: asg in place 0, if in place 0 */
int w3056(int n,int m){int r=0;unsigned t=0;int k;k=0;switch((k=n),({if(k)t=t*3+1;else t=t*3+2;m;})){case 0:case 1:break;case 2:default:}return r*31+t;}
/* w3344: k = 0; switchnone: asg in place 0, if in place 0 */
int w3344(int n,int m){int r=0;unsigned t=0;int k;k=0;switch((k=n),({if(k)t=t*3+1;else t=t*3+2;m;})){case 7:}return r*31+t;}
/* w3437: la[1] = 0 by a test; switchin: elem in place 2, sw in place 2 */
int w3437(int n,int m){int r=0;unsigned t=0;int la[3]={0};la[1]=veil(0);if(la[1]!=0)return 77;switch(m){case 0:if(0){case 1:}break;case 2:for(;m-->0;){(la[1]=n);switch(la[1]){case 0:t=t*3+1;break;case 1:t=t*3+2;break;default:t=t*3;}case 3:}default:}return r*31+t;}
/* w3768: k = 0; switchrange: asg in place 0, if in place 0 */
int w3768(int n,int m){int r=0;unsigned t=0;int k;k=0;switch((k=n),({if(k)t=t*3+1;else t=t*3+2;m;})){case 0 ... 1:break;case 2 ... 9:}return r*31+t;}
/* w4197: la[1] = 0; ternomit: elem in place 0, own in place 0 */
int w4197(int n,int m){int r=0;unsigned t=0;int la[3]={0};la[1]=0;r+=((la[1]=n),la[1])?:(2);return r*31+t;}
/* w4957: la[1] = 0; index: elem in place 0, loop in place 3 */
int w4957(int n,int m){int r=0;unsigned t=0;int la[3]={0};la[1]=0;r+=ea[((la[1]=n),2)&3];ea[(0)&0]=0;while(la[1]){t=t*3+1;break;}return r*31+t;}
/* w5396: k = 0; expect: asg in place 0, if in place 0 */
int w5396(int n,int m){int r=0;unsigned t=0;int k;k=0;if(__builtin_expect(!!((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;})),0)){}else{}return r*31+t;}
/* w5718: k = 1; nested: asg in place 7, if in place 0 */
int w5718(int n,int m){int r=0;unsigned t=0;int k;k=1;for(int i_=0;i_<m;i_++){if(k)t=t*3+1;else t=t*3+2;for(int j_=0;j_<2;j_++){if(j_==1)continue;}if(i_==1)break;}(k=n);return r*31+t;}
/* w6056: k = 0; gofwd: asg in place 0, if in place 0 */
int w6056(int n,int m){int r=0;unsigned t=0;int k;k=0;if((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))goto L_;L_:return r*31+t;}
/* w6156: k = 0; goin: asg in place 0, if in place 0 */
int w6156(int n,int m){int r=0;unsigned t=0;int k;k=0;if(m&1)goto L_;if((k=n),({if(k)t=t*3+1;else t=t*3+2;m&2;})){L_:}return r*31+t;}
/* w6480: k = 0; gocomp: asg in place 4, if in place 4 */
int w6480(int n,int m){int r=0;unsigned t=0;int k;k=0;{static void*const T_[]={&&A_,&&B_,&&C_};goto*T_[(m)&1];A_:B_:C_:}(k=n);if(k)t=t*3+1;else t=t*3+2;return r*31+t;}
/* w6692: k = 0; main1: asg in place 0, if in place 0 */
int w6692(int n,int m){int r=0;unsigned t=0;int k;k=0;int q_=m;for((k=n),({if(k)t=t*3+1;else t=t*3+2;0;});q_--;){}return r*31+t;}
/* w6728: k = 0; main2: asg in place 0, if in place 0 */
int w6728(int n,int m){int r=0;unsigned t=0;int k;k=0;if(((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))&&({1;}))r+=8;return r*31+t;}
/* w6764: k = 0; main3: asg in place 0, if in place 0 */
int w6764(int n,int m){int r=0;unsigned t=0;int k;k=0;if(m==2)r+=9;else if(((k=n),({if(k)t=t*3+1;else t=t*3+2;m&1;}))&&({1;}))r+=8;return r*31+t;}
/* w6800: k = 0; main4: asg in place 0, if in place 0 */
int w6800(int n,int m){int r=0;unsigned t=0;int k;k=0;switch(((k=n),({if(k)t=t*3+1;else t=t*3+2;m;}))+({0;})){case 0:break;default:}return r*31+t;}
/* w6864: as found: int k=0,r=0,g=m;for(k=n;g--;){if(k)r+=5;else r+=1;}return r; */
int w6864(int n,int m){int k=0,r=0,g=m;for(k=n;g--;){if(k)r+=5;else r+=1;}return r;}
/* w6865: as found: int k=0,r=0;if((k=n)&&({if(k)r=7;else r=9;1;}))r++;return r; */
int w6865(int n,int m){int k=0,r=0;if((k=n)&&({if(k)r=7;else r=9;1;}))r++;return r;}
/* w6866: as found: int k=0,r=0;if(m==1)r=3;else if((k=n)&&({if(k)r=7;else r=9;1;}))r++;return r; */
int w6866(int n,int m){int k=0,r=0;if(m==1)r=3;else if((k=n)&&({if(k)r=7;else r=9;1;}))r++;return r;}
/* w6867: as found: int k=0,r=0;switch((k=n)+({0;})){case 0:r=1;break;default:if(k)r=2;else r=3;}return r; */
int w6867(int n,int m){int k=0,r=0;switch((k=n)+({0;})){case 0:r=1;break;default:if(k)r=2;else r=3;}return r;}
/* w6868: as found: int k=0,r=0;switch((k=n,({if(k)r=7;else r=9;m;}))){case 0:r+=20;default:r++;}return r; */
int w6868(int n,int m){int k=0,r=0;switch((k=n,({if(k)r=7;else r=9;m;}))){case 0:r+=20;default:r++;}return r;}
