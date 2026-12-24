/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* An array is initialized by a list or a string literal, one of static storage by an array compound literal too: gcc 15.2's errors. ci took
   `char a[4] = str;` and gave a the bytes of str's address (c-silent-4-1223). Arbace's own, EPL-1.0. */
char str[4] = "abc"; const char cs[4] = "abc"; int ia[2] = {1, 2}; struct S { char s[4]; } gs; struct W { struct S x; int y; } w; typedef int v4 __attribute__((vector_size(16)));
char *f(void); struct S fs(void);
void g(int p) {
  char a[4] = str; /* { dg-error "invalid initializer" } */
  char b[] = str; /* { dg-error "invalid initializer" } */
  int c[2] = ia; /* { dg-error "invalid initializer" } */
  char d[4] = cs; /* { dg-error "invalid initializer" } */
  char e[4] = gs.s; /* { dg-error "invalid initializer" } */
  char h[4] = (str); /* { dg-error "invalid initializer" } */
  char i[4] = f(); /* { dg-error "invalid initializer" } */
  int j[2] = 0; /* { dg-error "invalid initializer" } */
  char k[4] = p ? "abc" : "def"; /* { dg-error "invalid initializer" } */
  char l[4] = fs().s; /* { dg-error "invalid initializer" } */
  struct W r = {gs, 1};
  char u[4] = ("abc");
  char v[4] = {("abc")};
  char x[4] = *&str; /* { dg-error "invalid initializer" } */
  char y[4] = "abc" + 0; /* { dg-error "invalid initializer" } */
  int z[2] = (int[2]){1, 2}; /* { dg-error "non-constant array expression" } */
  static int aa[2] = (int[2]){1, 2};
  char ab[4] = __extension__ "abc";
  char ac[4] = _Generic(0, int: "abc");
  char ad[4] = __builtin_choose_expr(1, "abc", 0);
  int ae[2] = *&(int[2]){1, 2}; /* { dg-error "invalid initializer|non-constant array expression" } */
  char af[4] = ({ "abc"; }); /* { dg-error "invalid initializer" } */
}
char f2[4] = str; /* { dg-error "invalid initializer" } */
static int v4[4] = (int[3]){1, 2, 3}; /* { dg-error "invalid initializer" } */
static int v5[4] = (int[]){1, 2, 3, 4};
static int v6[] = (int[3]){1, 2, 3};
static char v7[4] = (char[3]){1, 2}; /* { dg-error "invalid initializer" } */
static unsigned v8[2] = (int[2]){1, 2}; /* { dg-error "invalid initializer" } */
static char v9[4] = (char[]){"abc"};
static const int w1[2] = (int[2]){1, 2};
static int w2[2] = (const int[2]){1, 2};
static char w3[4] = (signed char[4]){1}; /* { dg-error "invalid initializer" } */
static char w4[4] = (char[3]){"ab"}; /* { dg-error "invalid initializer" } */
static char w5[4] = (unsigned char[4]){"abc"}; /* { dg-error "invalid initializer" } */
