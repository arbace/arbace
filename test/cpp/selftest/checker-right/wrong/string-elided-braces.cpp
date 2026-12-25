struct A { char s[2][3]; int n; }; A a[] = {"ab", "cd", 5};
const char p[2] = {("abc")};
// error: initializer-string is too long
