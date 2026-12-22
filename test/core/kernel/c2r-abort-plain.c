/* Queue 875 (doc/core/SPEC.md §15.5, the control handler-abort): abort declared without noreturn and nothing else of it, as the
 * torture programs rustc refused declare it: c2r's own call of it in the panic handler is E0308 when the fault is planted. */
extern void abort(void);
static int check(int x) {
  if (x != 3) abort();
  return x;
}
int main(void) { return check(3) - 3; }
