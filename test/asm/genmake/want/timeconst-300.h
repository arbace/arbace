// numbers for ticks, ours
// so many a second: 300

#pragma ours
// begin
#include <ours/one.h>
// ask
#if TICKS != 300
#error other ticks
#endif
#define H_MUL_A  D5555556
#define H_ADJ_A  2AAAAAAA
#define H_SHIFT_A  30
#define M_MUL_B  9999999A
#define M_ADJ_B  1CCCCCCCC
#define M_SHIFT_B  33
#define H_OVER_A  10
#define H_UNDER_A  3
#define M_OVER_B  3
#define M_UNDER_B  10
// millionths
#define H_MUL_C  D0555556
#define H_ADJ_C  AAAAA
#define H_SHIFT_C  20
#define U_MUL_D  9D495183
#define U_ADJ_D  7FFCB923A29
#define U_SHIFT_D  43
#define H_OVER_C  10000
#define H_UNDER_C  3
#define U_OVER_D  3
#define U_UNDER_D  10000
#define H_OVER_E  10000000
#define H_UNDER_E  3
#define N_OVER_F  3
#define N_UNDER_F  10000000
// all of them
// end
