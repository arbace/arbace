/* ci-run verdict: exit 0. GNU's __extension__ is an operator before a cast-expression: behind sizeof, __alignof__, ++ or -- a parenthesized type
   after it begins a cast, and is not what sizeof asks about. repr/c dropped the word everywhere, so `sizeof __extension__ (char) + 1` was
   sizeof (char) + 1, 2 for gcc's 1, without a word, and `sizeof __extension__ (char) n` was refused (alignof-0102). Anywhere else it changes
   nothing, and it is no macro. The numbers are gcc 15.2's own at -O0 and -O2 (arm64). */
struct jar { char lid; short label[3]; } jar;
short cups[4];
int count = 5;
#define A(n, ...) _Static_assert ((n) == (__VA_ARGS__), #__VA_ARGS__)
/* the cast is the operand, with what its own operand takes */
A (1, sizeof __extension__ (char) + 1); A (2, sizeof __extension__ (short) - 1); A (1, sizeof __extension__ (char) count); A (3, sizeof __extension__ (char) + 1 + 2);
A (8, sizeof __extension__ (long) * cups); A (2, sizeof __extension__ (short) ~count * 1); A (8, sizeof __extension__ (char *) & count);
A (1, __alignof__ __extension__ (char) + 1); A (2, _Alignof __extension__ (short) count); A (1, sizeof __extension__ __extension__ (char) + 1);
A (1, sizeof __extension__ (char) (long) count); A (8, sizeof sizeof __extension__ (char) + 1);
/* no cast: the operand as without the word */
A (5, sizeof __extension__ count + 1); A (2, sizeof __extension__ (cups)[1]); A (8, sizeof __extension__ (struct jar) {0}); A (2, sizeof __extension__ (struct jar) {0}.label[1]);
A (8, sizeof __extension__ (cups)); A (1, __extension__ sizeof (char)); A (2, __extension__ sizeof (char) + 1); A (2, sizeof (__extension__ (char) 1) + 1);
/* an invocation that gives the word, the cast, or both */
#define WORD __extension__
#define CAST (char) + 1
#define BOTH __extension__ (short) + 1
A (1, sizeof WORD (char) + 1); A (1, sizeof WORD CAST); A (1, sizeof __extension__ CAST); A (2, sizeof BOTH); A (4, sizeof BOTH * 2);
/* no macro of anybody's: its name is itself, and a program may define it */
#ifdef __extension__
#error a macro
#endif
#if __extension__ + 0
#error not zero
#endif
#define TEXT(x) #x
#define SPELL(x) TEXT (x)
A (14, sizeof SPELL (__extension__));
/* before a declaration, in a structure, before a statement's expression */
__extension__ typedef long long wide;
__extension__ struct rack { __extension__ union { int low; char tag; }; __extension__ wide high; } rack = { { 3 }, 4 };
int main(void) {
  __extension__ int n = 0;
  __extension__ n = __extension__ (int) rack.high + rack.low;
  n += __extension__ ({ int two = 2; two; });
  for (__extension__ int k = 0; k < 2; k++) ++ __extension__ n;
  -- __extension__ (n);
  ++(struct jar) {1}.lid;
  if (++(static int) {4} != 5 || --(_Alignas (16) struct jar) {1, {2}}.label[0] != 1) return 3;
  if (++(struct jar) {1}.label[2] != 1 || --(int[2]) {7, 9}[1] != 8) return 2;
#define __extension__
  return n != 10 || sizeof __extension__ (char) + 1 != 2 || __real__ (_Complex int) n != 10;
}
