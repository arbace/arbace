int t(int) { return 1; } int t(long) noexcept { return 2; }
int main() { int (*p)(int) noexcept = &t; return p(1); } // error: cannot convert
