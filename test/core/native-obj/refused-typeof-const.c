/* Our own writing (one-typeof-0102): typeof of an array whose size only the running program works out evaluates that size, as C says, so a name written there is written: n is no constant behind it, and
 * the call that is an error stays. The fault takes a type for something that writes nothing.
 * nobj-opts: -O2
 * nobj-refused: a call of wrong is reached
 * nobj-mutant: flow-typeof
 */
typedef unsigned long ul;
extern void wrong(void) __attribute__((error("no constant")));
ul counted(void) { int n; ul size; n = 7; size = sizeof(typeof(char[n++])); if (!__builtin_constant_p(n) || n != 7) wrong(); return size + n; }
