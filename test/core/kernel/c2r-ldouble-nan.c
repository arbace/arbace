/* Item 481's fix round (the non-author review's F1, its probe rv481-ldnan.c): a long double NaN operand at run time, x87's rule
   (Intel SDM vol. 1, Table 4-7; crt's qprop, queue 854): the NaN quieted, its sign and payload kept; of two NaNs the larger
   significand, equal ones the positive; c2r_rt's f80_prop in f80_addsub, f80_mul and f80_div (818-D1's default NaN retired).
   gcc 15.2 (the main host, 2026-12-22, the queue's data/rv481-order) prints these lines but `-(0/0)+1`, ffff -nan at -O0
   where ci prints 7fff nan (ci's own, doc/c/SPEC.md §11.2's kind; c2r follows ci); at -O2 `nn+1` differs too, 7fff nan:
   gcc folds it at compile time. Control f80-nan-default
   (818-D1's default NaN: every NaN line ffff -nan).
   c2r-run: equal */
#include <stdio.h>

static void show(const char *what, long double x) {
  unsigned long long w[2] = { 0, 0 };
  __builtin_memcpy(w, &x, 10);
  printf("%-10s %016llx %04x %.17g\n", what, w[0], (unsigned)(w[1] & 0xffff), (double)x);
}

int main(void) {
  volatile long double qn = __builtin_nanl(""), one = 1.0L, zero = 0.0L;
  long double nn = -qn;
  show("qn", qn);
  show("nn", nn);
  show("qn+1", qn + one);
  show("1+qn", one + qn);
  show("qn-1", qn - one);
  show("qn*2", qn * 2);
  show("qn/2", qn / 2);
  show("2/qn", 2 / qn);
  show("nn+1", nn + one);
  show("nn*2", nn * 2);
  show("qn+nn", qn + nn);
  show("nn+qn", nn + qn);
  show("0/0", zero / zero);
  show("(0/0)+1", zero / zero + one);
  show("-(0/0)+1", -(zero / zero) + one);
  long double _Complex lz;
  __real__ lz = qn; __imag__ lz = one;
  long double _Complex lw = lz * (2.0L + 3.0Li);
  show("lz*w re", __real__ lw);
  show("lz*w im", __imag__ lw);
  lw = lz / (2.0L + 3.0Li);
  show("lz/w re", __real__ lw);
  show("lz/w im", __imag__ lw);
  lw = lz + 1.0L;
  show("lz+1 re", __real__ lw);
  return 0;
}
