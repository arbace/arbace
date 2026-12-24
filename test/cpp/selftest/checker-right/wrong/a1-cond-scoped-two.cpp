// cpp-checker-cond-1224 (review, a32a's e4-scoped-two): two scoped enumerations
extern "C" int printf(const char *, ...); int b = 1; enum class E { a }; enum class F { a }; int main() { b ? E::a : F::a; return 0; }
// error: implicitly (operands to '?:' have dif
