#define UNIT_B
#include "shared.h"
#include <shared.h>
NOWARN("-Wunused") int x = CALL(shared) + CALL(shared, 1, 2);
ALIGNED_PAIR(short, pair);
int c = __COUNTER__, FORCED(y) = L'\xffff' > 0;
int long_one = TWICE(
#ifdef SHARED_H
	1
#else
	2
#endif
);
