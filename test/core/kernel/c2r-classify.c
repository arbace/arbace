/* __builtin_classify_type (queue 818): gcc's type class of its operand's C type, as ci's builder answers it (the type decayed,
   an enum its underlying integer), the operand never evaluated; a literal's type its own (818's review, H2). */
#include <stdio.h>

enum e { A, B };
struct s { int i; unsigned k : 3; long double l; };
union u { int i; float f; };

int main(void) {
  _Bool b = 1;
  unsigned char uc = 2;
  enum e en = B;
  struct s st = { 1, 2, 3.0L };
  union u un = { 4 };
  int arr[3] = { 0 };
  double _Complex z = 1.0;
  int n = 0;
  printf("%d %d %d %d %d\n", __builtin_classify_type(b), __builtin_classify_type(uc), __builtin_classify_type(en),
         __builtin_classify_type(st.k), __builtin_classify_type(st.l));
  printf("%d %d %d %d %d %d\n", __builtin_classify_type(st), __builtin_classify_type(un), __builtin_classify_type(arr),
         __builtin_classify_type(&st), __builtin_classify_type(z), __builtin_classify_type(main));
  printf("%d %d %d\n", __builtin_classify_type(1.5f), __builtin_classify_type(n + 1), n);
  printf("%d %d %d %d %d\n", __builtin_classify_type(0), __builtin_classify_type(2.5), __builtin_classify_type('c'),
         __builtin_classify_type(1u), __builtin_classify_type(0.5L));
  return 0;
}
