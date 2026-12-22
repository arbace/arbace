/* K3-S6's harder shims, 865's fix round (doc/core/SPEC.md §15.18; the non-author review's F4): a thread-local object the C
   shim would own. At 37575845e the shim held shim_t whole and owned t_cal (865-D5): `static _Thread_local double t_cal`
   and `extern double c2r_obj_U_t_cal __attribute__((alias("t_cal")))`, the Rust's extern block a plain `static mut` of the
   alias. gcc makes the alias thread-local too, and ld refuses the Rust's plain reference of it ("TLS definition ...
   mismatches non-TLS reference", main's gcc answer to the review's r12). The shim no longer owns a thread-local object, so
   a function naming one is outlined, the object the Rust's; shim_t's operand is an expression (a unary plus, which ci's
   lowering of fsqrt takes), so shim_t is refused, the reason naming both. ci prints `8.000`. Expected: refused c2r-asm,
   shim_t's reason pinned.
   c2r-expect: shim_t c2r-asm asm, no C shim: it names the file-scope object t_cal, thread-local, the Rust's reference of its alias not; not outlined: the asm operand (+ t_cal) not a name
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static __thread double t_cal = 16.0;

static double shim_t(void) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(+t_cal));
  return r;
}

int main(void) {
  t_cal = t_cal * 4.0;
  double a = shim_t();
  printf("%.3f\n", a);
  return 0;
}
