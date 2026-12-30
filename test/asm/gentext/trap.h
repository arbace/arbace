#include "more.h"
#define __HYPERVISOR_open	3
#define __HYPERVISOR_a_b	4 /* a comment */
#define __HYPERVISOR_aa	5
#define __HYPERVISOR_other	__HYPERVISOR_open
#define __HYPERVISOR_sum	(__HYPERVISOR_aa + 1)
#define __HYPERVISOR_LOUD	6
#ifdef NOT_SO
#define __HYPERVISOR_not	7
#endif
