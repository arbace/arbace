/* after-tag 258: which of several aligned counts (data/873/for-main2/aligned-order.c, its stated values; gcc 15.2 agrees with each,
   main 2026-12-20): on a type the last, on a variable or a member the strictest. The status is the number of values that differ.
   Its four `?` rows, typedefs with an aligned before the name and one after (B1 to B4), gcc 15.2 gives 32, 8, 8 and 32 (main's run,
   data/880/for-gcc/answers, queue 884): the one after the name counts first, then the specifiers' (clang 23: 32 for each) */
typedef int __attribute__((aligned(8), aligned(32))) TSup;
typedef int TAup __attribute__((aligned(8), aligned(32)));
struct __attribute__((aligned(8), aligned(32))) Sup { int x; };
struct Eup { int x; } __attribute__((aligned(8), aligned(32)));
struct Mup { char c; int __attribute__((aligned(8), aligned(32))) b; };
struct Nup { char c; int b __attribute__((aligned(8), aligned(32))); };
struct Uup { char c; struct { int b; } __attribute__((aligned(8), aligned(32))); };
int __attribute__((aligned(8), aligned(32))) vup;
int wup __attribute__((aligned(8), aligned(32)));
typedef int __attribute__((aligned(32), aligned(8))) TSdn;
typedef int TAdn __attribute__((aligned(32), aligned(8)));
struct __attribute__((aligned(32), aligned(8))) Sdn { int x; };
struct Edn { int x; } __attribute__((aligned(32), aligned(8)));
struct Mdn { char c; int __attribute__((aligned(32), aligned(8))) b; };
struct Ndn { char c; int b __attribute__((aligned(32), aligned(8))); };
struct Udn { char c; struct { int b; } __attribute__((aligned(32), aligned(8))); };
int __attribute__((aligned(32), aligned(8))) vdn;
int wdn __attribute__((aligned(32), aligned(8)));
typedef int __attribute__((aligned(8))) __attribute__((aligned(32))) TSup2;
typedef int TAup2 __attribute__((aligned(8))) __attribute__((aligned(32)));
struct __attribute__((aligned(8))) __attribute__((aligned(32))) Sup2 { int x; };
struct Eup2 { int x; } __attribute__((aligned(8))) __attribute__((aligned(32)));
struct Mup2 { char c; int __attribute__((aligned(8))) __attribute__((aligned(32))) b; };
struct Nup2 { char c; int b __attribute__((aligned(8))) __attribute__((aligned(32))); };
struct Uup2 { char c; struct { int b; } __attribute__((aligned(8))) __attribute__((aligned(32))); };
int __attribute__((aligned(8))) __attribute__((aligned(32))) vup2;
int wup2 __attribute__((aligned(8))) __attribute__((aligned(32)));
typedef int __attribute__((aligned(32))) __attribute__((aligned(8))) TSdn2;
typedef int TAdn2 __attribute__((aligned(32))) __attribute__((aligned(8)));
struct __attribute__((aligned(32))) __attribute__((aligned(8))) Sdn2 { int x; };
struct Edn2 { int x; } __attribute__((aligned(32))) __attribute__((aligned(8)));
struct Mdn2 { char c; int __attribute__((aligned(32))) __attribute__((aligned(8))) b; };
struct Ndn2 { char c; int b __attribute__((aligned(32))) __attribute__((aligned(8))); };
struct Udn2 { char c; struct { int b; } __attribute__((aligned(32))) __attribute__((aligned(8))); };
int __attribute__((aligned(32))) __attribute__((aligned(8))) vdn2;
int wdn2 __attribute__((aligned(32))) __attribute__((aligned(8)));
__attribute__((aligned(32))) typedef int B1 __attribute__((aligned(8)));
__attribute__((aligned(8))) typedef int B2 __attribute__((aligned(32)));
typedef int __attribute__((aligned(8))) B3 __attribute__((aligned(32)));
typedef int __attribute__((aligned(32))) B4 __attribute__((aligned(8)));
int main(void)
{
  int bad = 0;
  bad += (int)_Alignof(TSup) != 32; /* td_spec_up */
  bad += (int)_Alignof(TAup) != 32; /* td_after_up */
  bad += (int)_Alignof(struct Sup) != 32; /* st_up */
  bad += (int)_Alignof(struct Eup) != 32; /* st_end_up */
  bad += (int)__builtin_offsetof(struct Mup, b) != 32; /* mb_spec_up */
  bad += (int)__builtin_offsetof(struct Nup, b) != 32; /* mb_after_up */
  bad += (int)__builtin_offsetof(struct Uup, b) != 32; /* an_up */
  bad += (int)__alignof__(vup) != 32; /* var_spec_up */
  bad += (int)__alignof__(wup) != 32; /* var_after_up */
  bad += (int)_Alignof(TSdn) != 8; /* td_spec_dn */
  bad += (int)_Alignof(TAdn) != 8; /* td_after_dn */
  bad += (int)_Alignof(struct Sdn) != 8; /* st_dn */
  bad += (int)_Alignof(struct Edn) != 8; /* st_end_dn */
  bad += (int)__builtin_offsetof(struct Mdn, b) != 32; /* mb_spec_dn */
  bad += (int)__builtin_offsetof(struct Ndn, b) != 32; /* mb_after_dn */
  bad += (int)__builtin_offsetof(struct Udn, b) != 8; /* an_dn */
  bad += (int)__alignof__(vdn) != 32; /* var_spec_dn */
  bad += (int)__alignof__(wdn) != 32; /* var_after_dn */
  bad += (int)_Alignof(TSup2) != 32; /* td_spec_up2 */
  bad += (int)_Alignof(TAup2) != 32; /* td_after_up2 */
  bad += (int)_Alignof(struct Sup2) != 32; /* st_up2 */
  bad += (int)_Alignof(struct Eup2) != 32; /* st_end_up2 */
  bad += (int)__builtin_offsetof(struct Mup2, b) != 32; /* mb_spec_up2 */
  bad += (int)__builtin_offsetof(struct Nup2, b) != 32; /* mb_after_up2 */
  bad += (int)__builtin_offsetof(struct Uup2, b) != 32; /* an_up2 */
  bad += (int)__alignof__(vup2) != 32; /* var_spec_up2 */
  bad += (int)__alignof__(wup2) != 32; /* var_after_up2 */
  bad += (int)_Alignof(TSdn2) != 8; /* td_spec_dn2 */
  bad += (int)_Alignof(TAdn2) != 8; /* td_after_dn2 */
  bad += (int)_Alignof(struct Sdn2) != 8; /* st_dn2 */
  bad += (int)_Alignof(struct Edn2) != 8; /* st_end_dn2 */
  bad += (int)__builtin_offsetof(struct Mdn2, b) != 32; /* mb_spec_dn2 */
  bad += (int)__builtin_offsetof(struct Ndn2, b) != 32; /* mb_after_dn2 */
  bad += (int)__builtin_offsetof(struct Udn2, b) != 8; /* an_dn2 */
  bad += (int)__alignof__(vdn2) != 32; /* var_spec_dn2 */
  bad += (int)__alignof__(wdn2) != 32; /* var_after_dn2 */
  bad += (int)_Alignof(B1) != 32; /* td_both_a */
  bad += (int)_Alignof(B2) != 8; /* td_both_b */
  bad += (int)_Alignof(B3) != 8; /* td_mid_b */
  bad += (int)_Alignof(B4) != 32; /* td_mid_a */
  return bad;
}
