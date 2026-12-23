#define TWO _Pragma("pack(push, 1)") _Pragma("pack(2)")
#define PRAGMA(x) _Pragma(#x)
TWO
struct A { char c; int i; };
PRAGMA(pack(pop))
struct B { char c; int i; };
static int body(void) {
  TWO
  struct C { char c; int i; };
  PRAGMA(pack(pop))
  PRAGMA(GCC diagnostic push) PRAGMA(GCC diagnostic pop)
  return sizeof(struct C);
}
int main(void) { return sizeof(struct A) != 6 || sizeof(struct B) != 8 || body() != 6; }
