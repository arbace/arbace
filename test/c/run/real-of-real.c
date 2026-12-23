/* ci-run verdict: exit 0. __real__ of a real object is the object itself, a place (gcc's extension): stored to, compounded,
   incremented, its address taken, a bit-field's, a volatile's, through a pointer whose expression is evaluated once. Before
   c-left-3-1223 the store was refused ("__real__ or __imag__ of a non-complex place"). Checks itself. */
double d = 1;
float ga[2];
struct S { unsigned b : 5; short s; } st;
volatile int v;
int side;
static int *f(void) { side++; return &side; }

int main(void) {
  int i = 1;
  long l = 2;
  float x = 3;
  __real__ i = 9; __real__ i += 2; __real__ i++; ++__real__ l;
  __real__ d = 2.5; __real__ x *= 2; __real__ ga[1] = 7;
  __real__ st.b = 53; __real__ st.s = -3; __real__ v = 4;
  if (i != 12 || l != 3 || d != 2.5 || x != 6 || ga[1] != 7 || ga[0] != 0) return 1;
  if (st.b != 21 || st.s != -3 || v != 4) return 2;
  int *p = &__real__ i;
  *p += 100;
  __real__ (i) -= 1;
  if (i != 111 || p != &i) return 3;
  __real__ *f() = 40;
  if (side != 40) return 4;
  __real__ *f() += 1;
  if (side != 42) return 5;
  if (__imag__ i != 0 || sizeof __real__ st.s != sizeof(short)) return 6;
  int r = (__real__ i = 5) + 1;
  return r != 6 || i != 5 ? 7 : 0;
}
