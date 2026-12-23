/* K1, a51b's F1 (crops-silent-2-1223): -funsigned-bitfields (or -fno-signed-bitfields) makes a bit-field of an integer type
   unsigned unless its declaration says signed (gcc 15.2's c-decl.cc, grokdeclarator: !flag_signed_bitfields &&
   !declspecs->explicit_signed_p && TREE_CODE (type) == INTEGER_TYPE); _BitInt, _Bool and enumerations keep theirs
   (gcc.dg/bitint-34.c). A typedef written with signed keeps it, through a chain of typedefs too (C_TYPEDEF_EXPLICITLY_SIGNED,
   c-tree.h; declspecs_add_type sets explicit_signed_p from it: a51b's second reading); a typedef of plain int does not.
   Status 0 under the option, 1 without it, 2 if a kept one moved, 3 if the others are mixed. */

typedef int T;
typedef T T2;
typedef signed int ST;
typedef ST ST2;
typedef signed char SC;
enum E { EA = -1, EB = 1 };

struct S {
  int a : 4; char c : 4; short s : 4; long l : 4; long long ll : 4; T t : 4; T2 t2 : 4; const int k : 4;
  signed int b : 4; signed char d : 4; signed short ss : 4; ST st : 4; ST2 st2 : 4; SC sc : 4; unsigned u : 4; _Bool f : 1;
  _BitInt(8) bi : 4; enum E e : 2;
} s = { .k = -1 };

int
main (void)
{
  s.a = -1; s.c = -1; s.s = -1; s.l = -1; s.ll = -1; s.t = -1; s.t2 = -1;
  s.b = -1; s.d = -1; s.ss = -1; s.st = -1; s.st2 = -1; s.sc = -1; s.u = -1; s.f = 1; s.bi = -1; s.e = EA;
  int kept = s.b == -1 && s.d == -1 && s.ss == -1 && s.st == -1 && s.st2 == -1 && s.sc == -1 && s.u == 15 && s.f == 1 && s.bi == -1
             && s.e == EA;
  if (!kept)
    return 2;
  int all = s.a == 15 && s.c == 15 && s.s == 15 && s.l == 15 && s.ll == 15 && s.t == 15 && s.t2 == 15 && s.k == 15;
  int none = s.a == -1 && s.c == -1 && s.s == -1 && s.l == -1 && s.ll == -1 && s.t == -1 && s.t2 == -1 && s.k == -1;
  return all ? 0 : none ? 1 : 3;
}
