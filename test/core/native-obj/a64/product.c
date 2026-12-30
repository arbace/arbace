/* Our own writing (knative-1226): products of two signs, whose exact width is past 128 bits, and what is asked of their fit. */
typedef unsigned long ul; typedef unsigned int u32;
int over(ul a, long b, ul *r) { return __builtin_mul_overflow(a, b, r); }
int signed_over(ul a, long b, long *r) { return __builtin_mul_overflow(a, b, r); }
int narrow(ul a, long b, int *r) { return __builtin_mul_overflow(a, b, r); }
int by_int(ul a, int b, ul *r) { return __builtin_mul_overflow(a, b, r); }
int same(ul a, ul b, ul *r) { return __builtin_mul_overflow(a, b, r); }
int wide(ul a, long b, __int128 *r) { return __builtin_mul_overflow(a, b, r); }
int widest(__int128 a, unsigned __int128 b, __int128 *r) { return __builtin_mul_overflow(a, b, r); }
int sums(ul a, long b, ul *r) { return __builtin_add_overflow(a, b, r) * 2 + __builtin_sub_overflow(*r, b, r); }
