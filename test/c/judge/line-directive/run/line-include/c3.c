#define C(a,b) a##b
#define L_(m) C(q,m)
#define M 1
#include "tw2.h"
#undef M
#define M 2
#line 500 "tw2.h"
#include "tw2.h"
int printf(const char*,...);
int main(void){printf("%d %d\n",q1,q2);return 0;}
