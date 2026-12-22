/* after-tag 258: data/873/for-main2/vm-two-aligned.c, its values by gcc 15.2's rule (main 2026-12-20, aligned-order.c's run): a
   typedef and a struct the last aligned, a variable and a member the strictest. The status is the number that differ */
typedef int __attribute__((aligned(8), aligned(32))) t1;
typedef int __attribute__((aligned(32), aligned(8))) t2;
typedef int __attribute__((aligned(8))) __attribute__((aligned(32))) t3;
typedef int t4 __attribute__((aligned(32), aligned(8)));
int __attribute__((aligned(32), aligned(8))) v1;
int v2 __attribute__((aligned(32), aligned(8)));
int __attribute__((aligned(8))) v3 __attribute__((aligned(32)));
int __attribute__((aligned(32))) v4 __attribute__((aligned(8)));
struct m { char c; int __attribute__((aligned(32), aligned(8))) a; };
struct n { char c; int a __attribute__((aligned(8), aligned(32))); };
struct __attribute__((aligned(32), aligned(8))) o { int a; };
int main (void)
{
  return (_Alignof (t1) != 32) + (_Alignof (t2) != 8) + (_Alignof (t3) != 32) + (_Alignof (t4) != 8)
         + (_Alignof (v1) != 32) + (_Alignof (v2) != 32) + (_Alignof (v3) != 32) + (_Alignof (v4) != 32)
         + (sizeof (struct m) != 64) + (sizeof (struct n) != 64) + (_Alignof (struct o) != 8);
}
