/* read before the main file by -include, found from the compiler's directory (kpp-1226; own text) */
#ifndef FORCED_H
#define FORCED_H
#define FORCED(x) forced_ ## x
#define CALL(f, ...) f(0 __VA_OPT__(,) __VA_ARGS__)
#define STR(x) #x
#define XSTR(x) STR(x)
#define NOWARN(d) _Pragma(XSTR(GCC diagnostic ignored d))
#define ALIGNED_PAIR(T, n) _Pragma("pack(push, 1)") struct n { T a, b; } _Pragma("pack(pop)")
int forced_depth = __INCLUDE_LEVEL__, forced_counter = __COUNTER__;
#endif
