struct Tr { int x; };
#include "part.h"
static_assert(__is_trivially_copyable(Tr));
static_assert(sizeof(Tr) == 4);
static_assert(sizeof([] { return 1; }) == 1);
auto closure = [] { return 1; };
static_assert(sizeof(closure) == 7);
