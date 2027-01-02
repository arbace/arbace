/* ci-run verdict: exit 0. __alignof__, __alignof and _Alignof of an expression with no parenthesis round it: gcc takes any unary
   expression there, as after sizeof, and what stands behind belongs outside (`__alignof__ *p + 1` is one more than *p's). repr/c
   refused each whose next token is no `(` (alignof-0102). The numbers are gcc 15.2's own at -O0 and -O2 (arm64). */
struct jar { char lid; short label[3]; double jam; };
struct jar jar, *shelf = &jar;
struct { char tag; long sum; } __attribute__((packed)) slip, *slips = &slip;
short cups[4], *cup = cups;
char knob;
_Complex double turn;
int count = 5;
#define A(n, ...) _Static_assert ((n) == (__VA_ARGS__), #__VA_ARGS__)
/* a name, and what stands behind it */
A (2, __alignof__ cups); A (1, __alignof knob); A (8, _Alignof jar); A (3, __alignof__ cups + 1); A (4, _Alignof cups * 2); A (1, __alignof__ knob == 1);
/* a place reached from it */
A (2, __alignof__ *cup); A (3, __alignof__ *cup + 1); A (8, __alignof__ shelf->jam); A (9, __alignof__ shelf->jam + 1); A (2, __alignof__ shelf->label[1]);
A (1, _Alignof slip.sum); A (1, __alignof slips->sum); A (2, __alignof__ cups[1]); A (16, __alignof__ cups << 3);
/* a value, by its type */
A (4, __alignof__ -knob); A (4, __alignof__ !knob); A (4, __alignof__ ~cups[0]); A (8, __alignof__ &knob); A (4, __alignof__ 1); A (8, _Alignof 1.5); A (4, __alignof__ 'c');
A (4, __alignof__ count++); A (4, __alignof__ --count); A (1, __alignof__ "word"); A (8, __alignof__ __real__ turn); A (9, _Alignof __imag__ turn + 1);
/* one of these words after another */
A (8, __alignof__ sizeof knob); A (8, sizeof __alignof__ knob); A (9, sizeof _Alignof *cup + 1); A (8, __alignof__ __alignof__ knob); A (8, __alignof__ sizeof (char));
/* a parenthesis that is the operand's own beginning */
A (2, __alignof__ (cups)[1]); A (8, __alignof__ (cup)++); A (8, __alignof__ (shelf)->jam); A (3, __alignof__ (cup)[1] + 1); A (2, __alignof__ (short) + 0); A (8, __alignof__ (struct jar) {0}.jam);
/* where a constant is asked for */
long shed __attribute__((aligned(__alignof__ *shelf * 4)));
_Alignas (__alignof__ jar * 2) char pin;
char row[__alignof__ *cup + 3];
enum { WIDE = __alignof__ shelf->jam };
struct bits { unsigned a : __alignof__ *cup; };
A (32, __alignof__ shed); A (16, __alignof__ pin); A (5, sizeof row); A (8, WIDE);
int main(void) {
  struct bits b = { 3 };
  b.a++;
  int n = (int) __alignof__ count++ + (int) __alignof__ --count, m = 1;
  switch (n) { case __alignof__ shelf->jam: m = 0; }
  return m || count != 5 || b.a != 0 || (__alignof__ *shelf - 1 & 9) != 1;
}
