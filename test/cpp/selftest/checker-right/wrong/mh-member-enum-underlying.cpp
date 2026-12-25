template <class T> struct V { enum E : int; }; template <class A> enum V<A>::E : long { q = 12 };
int main() { }
// error: different underlying type in enum 'E'
