template <class T> struct B { }; template <> struct B<int> { int T; }; int main() { return B<int>{0}.T; }
