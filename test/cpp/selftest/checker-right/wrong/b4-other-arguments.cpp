template <class T> struct S; template <class T> struct S<T *> { int x; }; int main() { S<int> s; s.x = 1; } // error: incomplete type
