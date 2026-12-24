struct S { S(); ~S(); }; int main() { goto L; S s[2]; L: return 0; }
// error: jump to label 'L' bypasses the initialization of 's'
