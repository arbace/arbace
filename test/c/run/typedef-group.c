/* A declarator that hides the typedef its own specifiers name: `tag tag, more;` declares two objects of the type tag, as a name's scope begins after its
   declarator and the specifiers stand before them all (C23 6.2.1p7). ci and c2r refused `more`, "unknown type name 'tag'" (c-typedef-group-1227; the kernel's
   drivers/of/resolver.c has the shape). `typeof (x) *x, y;` gave y the new x's type without a word. Arbace's own, EPL-1.0. */
typedef unsigned char tag;
typedef struct { short a, b; } pair;
extern int printf (const char *, ...);
struct box { tag tag; pair pair; };

/* sizeof tag is the object's; more, *at and row have the type */
static int both (struct box *b)
{
  tag tag, more = 200, *at = &more, row[3];
  tag = b->tag;
  more += tag;
  row[2] = more;
  return *at * 1000 + (int) sizeof row * 10 + (int) sizeof tag;
}

/* a structure's, an inner block's, and the type again after it */
static int nested (struct box *b)
{
  pair one = { 1, 2 }, two = one;
  {
    pair pair, next = { 30, 40 };
    pair = b->pair;
    two.a += pair.a + next.b;
  }
  pair last = two;
  return last.a * 10 + last.b;
}

/* a loop's own declaration */
static int turns (void)
{
  int n = 0;
  for (tag tag = 250, step = 3; tag > 3; tag += step) n++;
  return n;
}

/* typeof of a name that the first declarator hides: the outer object's type for both, the new one in an initializer */
static int outer (short x)
{
  {
    typeof (x) *x, y = 5, z = sizeof *x;
    x = &y;
    return (int) sizeof y * 1000 + (int) (sizeof x / sizeof (void *)) * 100 + z * 10 + *x;
  }
}

/* an array's bound and a function's parameters are the declarator's own, so they see the new x */
static int bounds (short x)
{
  int n = x;
  {
    long x = 2, a[sizeof (typeof (x))], (*f) (typeof (x)) = 0, b[sizeof x];
    n += (int) (sizeof a / sizeof a[0]) * 100 + (int) (sizeof b / sizeof b[0]) * 10 + _Generic (f, long (*) (long): 1, default: 0) + (int) x;
  }
  return n;
}

int main (void)
{
  struct box b = { 100, { 5, 6 } };
  tag last = 7;
  int x = both (&b), y = nested (&b), z = turns (), w = outer (1), v = bounds (1);
  printf ("%d %d %d %d %d %d\n", x, y, z, w, v, last);
  return x == 44031 && y == 462 && z == 2 && w == 2125 && v == 884 && last == 7 ? 0 : 1;
}
