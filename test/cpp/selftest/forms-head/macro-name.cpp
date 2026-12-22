// std: gnu++20
// queue 872: declared names from macros: each kind of specifier
// text: {:empty 1}
#define NM(n) n
#define PRE(n) my_##n
#define NAME pq
static inline constexpr int NM(a) = 0;
static inline int NM(b)() { return 0; }
constexpr int PRE(c)() { return 0; }
inline int NAME() { return 0; }
constexpr int NAME2 = 0;
auto &NM(d)(int &x) { return x; }
struct S { explicit operator int() { return 0; } constexpr static int NM(e) = 0; mutable int NM(f) = 0; int NM(g) : 3; virtual int PRE(h)() { return 0; } static constexpr int PRE(i)() { return 0; } };
extern int NM(never) asm("never_label");
thread_local int NM(tl) = 0;
int main() { static_assert(a == 0); static int NM(st) = 0; static const int PRE(su) = 0; register int NM(rr) = 0; int q = 0; return b() + my_c() + pq() + d(q) + S::e + S::my_i() + st + my_su + rr + tl; }
