struct S { int T; }; template <class T> int f(S s) { return s.T + s.S::T; } int main() { return f<int>(S{0}); }
