template <class T> struct V { enum E : int; }; template <class T> enum V<T>::E : long { q = 12 };
int main() { return V<char>::q; }
