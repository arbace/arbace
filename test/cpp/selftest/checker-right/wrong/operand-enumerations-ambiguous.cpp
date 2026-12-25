// cpp-owed-4-1225: `x == x` of a class of operator E and operator int, ambiguous for g++ 15.2 and clang++ 23 both
extern "C" int printf(const char *, ...);
enum E { e = 3, e1 }; enum class S { s = 5, t }; enum F { f = 3 };
struct En { operator E() const { printf("E "); return e; } operator double() const { printf("d "); return 0.5; } }; struct Ei { operator E() const { printf("E "); return e; } operator int() const { printf("i "); return 8; } };
struct Eb { operator E() const { printf("E "); return e; } operator bool() const { printf("b "); return true; } operator long() const { printf("l "); return 9; } }; struct Es { operator S() const { printf("S "); return S::s; } operator int() const { printf("i "); return 5; } };
struct Ep { operator E() const { printf("E "); return e; } operator const char *() const { printf("p "); return ""; } }; struct Eo { operator E() const { printf("E "); return e; } };
int main() { Ei x; printf("%d\n", (int)(x == x)); }
// error: call is ambiguous
