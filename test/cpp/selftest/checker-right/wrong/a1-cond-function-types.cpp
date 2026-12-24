// cpp-checker-cond-1224 (review, a32a's f3-functions-types): functions of two types, no composite pointer type
extern "C" int printf(const char *, ...); int b = 1; int f() { return 3; } long g() { return 4; } int main() { return (b ? f : g)(); }
// error: cannot convert {:k :ptr, :to {:k :fn, :ret {:k :b, :n :long}
