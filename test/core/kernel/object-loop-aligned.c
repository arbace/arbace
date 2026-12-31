/* A loop's test, and its step, name an object that a local of the body hides, and the objects are aligned past their type, so that the Rust
   has each in a wrapper and names its field (doc/core/SPEC.md §65). Without the body's own braces the inner one was read. Arbace's own, EPL-1.0. */
/* c2r-mutant: loop-scope-wrapped */
#define WIDE __attribute__((aligned(64)))
int buckets(int well)
{
  WIDE int deep = well;
  int drawn = 0;
  do {
    WIDE int deep = 2;
    drawn += deep;
  } while (drawn < deep);
  return drawn;
}
int rungs(int top)
{
  WIDE int stride = 3;
  int at, seen = 0;
  for (at = 0; at < top; at += stride) {
    WIDE int stride = 1;
    seen += stride;
  }
  return seen;
}
