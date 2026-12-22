#include <stdarg.h>
#include <stddef.h>
/* c276b: ci's own va_list fields (doc/c/SPEC.md §7.9), which llvmi's and cppi's lowered va_arg read: after va_start gp_offset
   48 and fp_offset 176 (every register used up) and overflow_arg_area the first variadic argument's slot; va_arg advances it
   by 8. ci's model, not gcc's: gcc 15.2 passes the first variadic ints in registers (its gp_offset is 8 here). Status 0. */
static int f(int n, ...) {
  va_list ap; va_start(ap, n);
  int ok = offsetof(struct __va_list_tag, overflow_arg_area) == 8 && ap[0].gp_offset == 48 && ap[0].fp_offset == 176
           && *(int *)ap[0].overflow_arg_area == 11;
  char *o = ap[0].overflow_arg_area;
  int a = va_arg(ap, int);
  ok = ok && a == 11 && (char *)ap[0].overflow_arg_area == o + 8 && *(int *)ap[0].overflow_arg_area == 12;
  va_end(ap);
  return ok;
}
int main(void) { return !f(2, 11, 12); }
