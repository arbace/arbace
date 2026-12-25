template <auto V> struct A { }; template <class T, T V> int dd(A<V>, T) { return sizeof(T); } int main() { return dd(A<5>(), 2L); }
// error: no matching
