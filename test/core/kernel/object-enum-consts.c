/* kread-1226 (doc/c/SPEC.md, "Enumerated types"): an enumeration with a constant outside int's range gives every constant its own
   type, as gcc 15.2.0 does in every standard: `flags & ~F_OFF` of a 64-bit flags clears the upper 32 bits when F_OFF is unsigned,
   and keeps them when it is int. The checker's rule, ci's too; here the forms a kernel writes. */
/* c2r-mutant: enum-consts */
typedef unsigned long u64;
enum flag { F_OFF, F_A = 1u << 0, F_B = 1u << 1, F_TOP = 1u << 31 };
enum act { ACT_ERR = -1, ACT_OK = 0, ACT_KILL = 0x80000000u };
enum small { S_A = 1, S_B = 2 };
enum wide { WD_A = 1, WD_T = 1UL << 40 };
u64 drop(u64 flags, int k) { return k ? flags & ~F_A : flags & ~F_OFF; }
u64 drop_small(u64 flags) { return flags & ~S_A; }
int below(int x) { return x < F_B; }
int below_small(int x) { return x < S_B; }
int act(int x) { return x == ACT_ERR ? 1 : x < ACT_OK ? 2 : 3; }
int sizes(void) { return sizeof F_A * 1000 + sizeof ACT_OK * 100 + sizeof WD_A * 10 + sizeof S_A; }
u64 neg(void) { return -F_B + (F_OFF - 1 > 0) + (u64)-WD_A; }
u64 shl(int n) { return WD_A << n; }
