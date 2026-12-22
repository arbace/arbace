#define C_(a,b) a##b
#define C(a,b) C_(a,b)
#define M 1
#include "tw3.h"
#undef M
#define M 2
#include "tw3.h"
int printf(const char*,...);
int main(void){printf("%d %d %d %d\n",q1,q2,r1,r2);return 0;}
