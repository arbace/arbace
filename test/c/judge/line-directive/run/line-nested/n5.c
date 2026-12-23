#define S_(x) #x
#define S(x) S_(x)
int printf(const char*,...);
static const char s[] =
#include "s1/a.h"
#include "m/def.h"
#if HAS("only_root.h")
"P4_YES_ROOT "
#else
"P4_NO_ROOT "
#endif
#include "g/guard.h"
#include "g/guard.h"
#include "g/once.h"
#include "g/once.h"
;
int main(void){printf("%s\n",s);return 0;}
