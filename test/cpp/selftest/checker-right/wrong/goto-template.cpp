struct S { S(); ~S(); }; template <class X> int f() { goto L; X s; L: return 0; } int main() { return f<S>(); }
// error: jump to label 'L' bypasses the initialization of 's'
