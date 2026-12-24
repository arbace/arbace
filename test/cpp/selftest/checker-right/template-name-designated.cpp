struct S { int T; }; template <class T> int f() { S s{.T = 0}; return s.T; } int main() { return f<int>(); }
