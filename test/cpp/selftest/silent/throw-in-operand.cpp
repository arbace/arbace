// cpp-owed-4-1225: an operand of a conditional, a logical operator or a new-expression that throws before it has its value, `(throw h, 0)`: a phi's entries are
// the blocks that branch to it, or LLVM refuses the text; the operand on the left of `:` was refused by our lowering too ("a phi without the edge from")
extern "C" int printf(const char *, ...); namespace std { struct nothrow_t { }; const nothrow_t nothrow; } extern "C" void *malloc(unsigned long); extern "C" void free(void *);
void *operator new(decltype(sizeof 0), const std::nothrow_t &) noexcept { return malloc(16); } void operator delete(void *, const std::nothrow_t &) noexcept { printf("del "); } void *operator new[](decltype(sizeof 0), const std::nothrow_t &) noexcept { return malloc(64); }
struct H { int k; H(int k = 1) : k(k) { } H(const H &o) : k(o.k) { } ~H() { printf("~%d ", k); } }; int zero, one = 1; H gh(9); int in;
int right(int c) { H h; return c ? 5 : (in = 1, throw h, 0); }
int left(int c) { H h(2); return c ? (throw h, 6) : 7; }
int both(int c) { return c ? (throw 1, 6) : (throw 2, 7); }
bool land(int a) { return a && (throw 3, one); }
bool lor(int a) { return a || (throw 4, one); }
bool first(int a) { return (a ? throw 5 : 0, throw 6, one) && zero; }
H &place(int c) { return c ? gh : (throw 7, gh); }
H *pointer(int c) { return c ? (throw 8, &gh) : nullptr; }
int nested(int a, int b) { return a ? (b ? (throw 9, 1) : 2) : (b && (throw 10, one)) ? 3 : 4; }
int *made(int c) { return c ? new (std::nothrow) int(3) : new (std::nothrow) int((throw 11, 4)); }
int *many() { return new (std::nothrow) int[2]{1, (throw 12, 2)}; }
H object(int c) { return c ? H(3) : (throw 13, H(4)); }
double wide(int c) { double d = c ? (throw 14, 1.5) : 2.5; return d; }
int gnu(int c) { return c ?: (throw 15, 0); }
// (the throws themselves need libsupc++, which these rows' link has not: `both`, `first` and `many` are written and not called)
int main() {
  printf("%d ", right(1)); printf("%d ", left(0)); printf("%d%d ", land(0), lor(1)); printf("%d ", place(1).k); printf("%d ", pointer(0) == nullptr); printf("%d%d ", nested(0, 0), nested(1, 0));
  int *p = made(1); printf("%d ", *p); free(p); printf("%d ", object(1).k); printf("%d %d", (int)(wide(0) * 2), gnu(1)); return both == nullptr && first == nullptr && many == nullptr;
}
