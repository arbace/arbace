// cpp-checker-cond-1224 (review, a32a's e1-scoped-int): a scoped enumeration beside an int ([expr.cond]/7)
extern "C" int printf(const char *, ...); int b = 1; enum class E { a }; int main() { b ? E::a : 0; return 0; }
// error: implicitly (operands to '?:' have dif
