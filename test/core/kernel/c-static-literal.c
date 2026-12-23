/* A compound literal of static storage in a function (C23 6.5.2.5, `(static T){..}`): one object, set before the program starts and
   not at each evaluation, its value kept from call to call and over a recursion; and an automatic one beside it, new each time
   (doc/core/SPEC.md §15.25). c2r made a new object each time, in silence, and cgo where the frame had room. Control static-literal-auto. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct s { int a; char b[4]; const char *n; };
static int g = 5;
static int step(int *p) { return ++*p; }
static int cl(int n);
static int k(int *p, int n) { *p = n; if (n) cl(n - 1); return *p; }
static int cl(int n) { return k(&(static int){7}, n); }
static int autos(void) { return step(&(int){7}); }
static int once(void) { return step(&(static int){7}); }
static int two(void) { return step(&(static int){1}) * 10 + step(&(static int){1}); }
static int arr(int i) { int *p = (static int[]){1, 2, [4] = 5}; p[i] += 10; return p[0] + p[1] + p[4]; }
static struct s *rec(void) { return &(static struct s){.b = "ab", .n = "name", .a = 3}; }
static int member(void) { return (static struct s){.a = 1}.a++; }
static int *kept(void) { int *p = &(static int){40}; (*p)++; return p; }
static int **deep(void) { return &(static int *){&g}; }
static int whole(void) { struct s x = (static struct s){.a = 4, .b = "z"}; x.a++; return x.a + x.b[0]; }
static int loop(void) { int r = 0; for (int i = 0; i < 3; i++) r = r * 10 + step(&(static int){0}); return r; }
/* the frame with room for one more int between c and l: cgo put the static one there */
static int cstep(char *p) { return ++*p; }
static int lstep(long *p) { return ++*p; }
static int gap(void) { char c = 1; long l = 2; int r = cstep(&c) * 100 + lstep(&l) * 10; return r + step(&(static int){1}); }
int main(void)
{
  int a = cl(3), b = autos(); b += autos(); int c = once(); c = c * 10 + once(); int d = two(); d = d * 1000 + two();
  printf("%d %d %d %d\n", a, b, c, d);
  a = arr(0); b = arr(4); c = arr(1); rec()->a++; rec()->b[1] = 'c';
  printf("%d %d %d %d %s %s\n", a, b, c, rec()->a, rec()->b, rec()->n);
  a = member(); a = a * 10 + member(); int *p = kept(); int same = p == kept(); **deep() = 6;
  printf("%d %d %d %d %d\n", a, same, *p, g, *deep() == &g);
  a = whole(); a += whole(); b = loop(); c = loop();
  printf("%d %d %d\n", a, b, c);
  a = gap(); a = a * 1000 + gap(); printf("%d\n", a);
  return 0;
}
