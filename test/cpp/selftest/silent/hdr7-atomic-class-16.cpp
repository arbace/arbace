// cpp-headers-7-1224: a 16-byte class's generic atomic load is libatomic's __atomic_load_16 under g++ 15.2 (no -mcx16), which the
// link has not: refused by that name.
extern "C" int printf(const char *, ...);
struct W { long a, b; };
int main() { W w{1, 2}, r; __atomic_load(&w, &r, 5); printf("%ld\n", r.a + r.b); }
