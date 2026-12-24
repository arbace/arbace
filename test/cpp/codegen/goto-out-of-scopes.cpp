// cpp-loud-1224: a goto out of scopes with destructors, backwards and forwards, out of loops and try blocks, a destructor that throws on the way
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace gt1 {
int n; struct D { int k; D(int k) : k(k) {} ~D() { n = n * 10 + k; } }; int f(int m) { int i = 0; again: { D a(1); if (++i < m) goto again; } return i; } int g(int m) { for (int i = 0; ; i++) { D a(2); for (;;) { D b(3); if (i == m) goto out; break; } } out: return n; } int h() { try { D a(4); goto e; } catch (...) { } e: return n; } int k(int m) { int i = 0; { D a(5); back: int x; x = i; D b(6); if (++i < m) goto back; } return n; } void run() { int a = f(3); int p = n; n = 0; int b = g(1); n = 0; int c = h(); n = 0; int d = k(2); P(a, p, b, c); P(d, 0, 0, 0); }
}
namespace gt3 {
struct D { int k; ~D() noexcept(false) { printf("-%d ", k); if (k == 9) throw k; } }; int f(int m) { try { D a{1}; { D b{m}; goto out; } } catch (int e) { return e * 10; } out: return m; } int g() { int r = 0; try { { D b{9}; goto out; } out: r = 1; } catch (int e) { r = e; } return r; } void run() { int a = f(2), b = f(9), c = g(); P(a, b, c, 0); }
}
int main() { gt1::run(); gt3::run(); }
