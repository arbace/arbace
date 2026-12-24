/* ci-run verdict: exit 0. __builtin_object_size of an object's address, which gcc folds at -O0 (tree-object-size.cc's
   addr_object_size): the bytes to the end of the object (types 0 and 2) and of the closest subobject (1 and 3); ci gave the unknown
   (-1 or 0) for all (c-words-1224, adfca's strict-flex.c: gcc 15.2's answer "1 1", a trailing char[1] with strict_flex_array and
   without it). A pointer's object stays unknown. The values beyond strict-flex.c's derived from tree-object-size.cc, gcc's run to
   confirm them. An object whose flexible array member its initializer gives bytes counts them (adfca's s6: gcc 25 and 5, ci's 20 and
   0, 64), and an element of a row of a two-dimensional array has the row as its closest subobject (adfca's s6: gcc 8, ci's 24, 128).
   Checks itself. gcc -O0's answer, which ci follows: gcc -O2 answers 32 here, since it then knows the object of the pointer p. */
int printf (const char *, ...);
struct s { int n; char a[1]; };
struct t { int n; char a[1] __attribute__ ((strict_flex_array (3))); };
struct u { int i; char c[6]; int j; };
int arr[10];
struct f { int n; char tail[]; } g = { 1, "flexible" };
int m[3][4];
int main (void)
{
  static struct s x;
  static struct t y;
  struct u z;
  char *p = z.c;
  int bad = 0;
  if (__builtin_object_size (x.a, 1) != 1 || __builtin_object_size (y.a, 1) != 1) bad |= 1;
  if (__builtin_object_size (&y, 0) != sizeof y || __builtin_object_size (&z, 1) != sizeof z) bad |= 2;
  if (__builtin_object_size (&arr[3], 0) != 28 || __builtin_object_size (&arr[3], 1) != 28) bad |= 4;
  if (__builtin_object_size (&z.c[2], 0) != sizeof z - 6 || __builtin_object_size (&z.c[2], 1) != 4) bad |= 8;
  if (__builtin_object_size (&z.j, 3) != 4 || __builtin_object_size (z.c, 2) != sizeof z - 4) bad |= 16;
  if (__builtin_object_size (p, 0) != (__SIZE_TYPE__) -1 || __builtin_object_size (p, 2) != 0) bad |= 32;
  if (__builtin_object_size (&g, 0) != 13 || __builtin_object_size (g.tail, 1) != 9) bad |= 64;
  if (__builtin_object_size (&m[1][2], 1) != 8 || __builtin_object_size (&m[1][2], 0) != 24 || __builtin_object_size (m[1], 3) != 32)
    bad |= 128;
  if (bad) printf ("object-size: %d\n", bad);
  return bad;
}
