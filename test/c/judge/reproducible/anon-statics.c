/* queue 885 (after-tag 288): statics of no name of their own, each its own object, named the same in every run: two compound
   literals at file scope, the frame temporaries of a complex product in a static initializer (static ones there), and in a
   function two C23 static compound literals and three static locals. The program checks itself: gcc 15.2 runs it with 0 (the
   main host, 2026-12-21, data/885/run/anon-statics-c23static.c); clang 23 refuses a storage class in a compound literal
   ("expected expression"). Its first version gave the function's literals no `static`: automatic, their addresses no constant,
   which gcc and clang refuse (anon-statics-auto.c). */
static int *pa = (int[]){1, 2};
static int *pb = (int[]){3, 4};
static _Complex double z = (1.0 + 2.0i) * (3.0 + 4.0i);
static int f (void) { static int *a = (static int[]){10}; static int *b = (static int[]){20}; static int cnt = 7; return *a + *b + cnt++; }
int main (void)
{
  if (pa[1] != 2 || pb[0] != 3)
    return 1;
  if (__real__ z != -5.0 || __imag__ z != 10.0)
    return 2;
  if (f () != 37 || f () != 38)
    return 3;
  return 0;
}
