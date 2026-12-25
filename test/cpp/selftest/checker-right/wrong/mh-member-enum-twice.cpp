template <class T> struct V { enum E : int; }; template <class A> enum V<A>::E : int { q = 12 }; template <class T> enum V<T>::E : int { q = 12 };
int main() { }
// error: multiple definition of 'enum E'
