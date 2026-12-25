// cpp-owed-3-1225: objects whose constructor leaves a member, an element or a union without a value are filled at the start of the program, not constants
extern "C" int printf(const char *, ...); struct N { int x = 1; unsigned c : 5; }; struct M { int x = 1; int y; private: int w; }; struct O { int x = 1; int y; constexpr O() = default; }; struct Q { M m; int z = 1; }; struct U { int x = 1; union { int a; char b; }; };
extern N g1, g2; extern M m1, m2, m3; extern const O o2; extern O o1; extern Q q1, q2; extern M ma[2], mb[2]; extern U u1, u2; int e[] = {g1.x, g2.x, m1.x, m2.x, o1.x, o2.x, q1.z, q2.z, ma[1].x, mb[1].x, u1.x, u2.x};
N g1; N g2{}; M m1; M m2{}; O o1; const O o2{}; Q q1; Q q2{}; M ma[2]; M mb[2] = {}; U u1; U u2{};
int main() { for (int i : e) printf("%d ", i); printf("\n"); }
