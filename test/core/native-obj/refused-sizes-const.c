/* Our own writing (one-size-0102): a size that only the running program knows is no constant, kept in a local or not: the call that is an error is reached, gcc 15.2 -O2's answer too.
 * nobj-opts: -O2
 * nobj-refused: a call of wrong is reached
 * nobj-mutant: size-running
 */
typedef unsigned long ul;
extern void wrong(void) __attribute__((error("no constant")));
extern void see(ul), use(void *); extern void *fetch(ul n) __attribute__((alloc_size(1)));
void lent(ul n) { char *p = fetch(n); const ul k = __builtin_dynamic_object_size(p, 0); if (!__builtin_constant_p(k)) wrong(); use(p); see(k); }
