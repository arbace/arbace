template <class T> int t(T) { return 1; } int t(long) noexcept { return 2; }
int main() { int (*p)(int) noexcept = t; return p(1); } // error: no matches converting function
