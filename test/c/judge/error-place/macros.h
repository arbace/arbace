#include "deep/mdef.h"
#include "deep/muse.h"
#define X(n) int n = bad_##n;
#include "deep/list.h"
#undef X
#define X(n) _Static_assert (sizeof (n) == 99, #n);
#include "deep/list.h"
#undef X
#include "deep/twice.h"
#include "deep/twice.h"
