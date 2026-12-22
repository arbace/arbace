#line 1 "zz/fake.h"
#include "b.h"
#if __has_include("only_s1.h")
"P3_HAS_S1 "
#else
"P3_NO_S1 "
#endif
#if __has_include("only_zz.h")
"P3_WRONG_HAS_ZZ "
#endif
