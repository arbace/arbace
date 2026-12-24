/* ci-run verdict: exit 0. __builtin_object_size of an object's address, which gcc folds at -O0 (tree-object-size.cc's
   addr_object_size): the bytes to the end of the object (types 0 and 2) and of the closest subobject (1 and 3); ci gave the unknown
   (-1 or 0) for all (c-words-1224, adfca's strict-flex.c: gcc 15.2's answer "1 1", a trailing char[1] with strict_flex_array and
   without it). A pointer's object stays unknown. The values beyond strict-flex.c's derived from tree-object-size.cc, gcc's run to
   confirm them. Checks itself. */
int printf (const char *, ...);
struct s { int n; char a[1]; };
struct t { int n; char a[1] __attribute__ ((strict_flex_array (3))); };
struct u { int i; char c[6]; int j; };
int arr[10];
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
  if (bad) printf ("object-size: %d\n", bad);
  return bad;
}
