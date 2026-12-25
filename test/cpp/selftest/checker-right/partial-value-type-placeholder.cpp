// args: -pedantic-errors
template <class T, auto... V> struct Y { }; template <class T, class U, U v> struct Y<T, v> { }; int main() { }
