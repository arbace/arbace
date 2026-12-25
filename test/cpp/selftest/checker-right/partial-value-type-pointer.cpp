// args: -pedantic-errors
template <class T, T V> struct Y { }; template <class U, U *v> struct Y<U *, v> { }; int main() { }
