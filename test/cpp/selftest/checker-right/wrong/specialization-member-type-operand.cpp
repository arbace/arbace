template <class T> struct A { int k; }; template <> struct A<long> { struct C { int z; }; };
int g = A<long>::C + 1;
// error: expected primary-expression before '+' token
