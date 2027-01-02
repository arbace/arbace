/* Our own writing (guard-sizes-0101): the bytes behind a pointer handed to a function that says always_inline and neither static nor inline. gcc 15.2 warns of it and lays it into its callers all the same, so it knows a
 * number and a running size there; the function by its symbol, from another file or through a pointer, knows nothing. A call before the definition, one through a second such function, and one out of the function's own file.
 * nobj-opts: -O2 -fstrict-flex-arrays=3
 * nobj-opts-arm64: -O2 -fstrict-flex-arrays=3
 * nobj-beside-arm64: gcc
 * nobj-regs: body
 * nobj-mutant: size-loud
 */
typedef unsigned long ul;
struct attic { char box[24]; char dust[40]; };
extern void see(int, ul), use(void *); extern void *fetch(ul n) __attribute__((alloc_size(1)));
char big[9]; struct attic attic;
__attribute__((always_inline)) void loud(char *p);
void before(void) { loud(big); }
__attribute__((always_inline)) void loud(char *p) { see(0, __builtin_object_size(p, 0)); see(1, __builtin_object_size(p, 1)); see(2, __builtin_object_size(p, 2)); see(3, __builtin_object_size(p, 3)); see(4, __builtin_dynamic_object_size(p, 0)); see(5, __builtin_dynamic_object_size(p, 1)); }
__attribute__((always_inline)) void louder(char *p) { loud(p + 3); }
void part(void) { loud(attic.dust); }
void running(ul n) { char *p = fetch(n); loud(p); louder(p); use(p); }
void twice(void) { louder(attic.dust); }
void (*volatile by)(char *) = loud;
void pointed(void) { by(big); }
