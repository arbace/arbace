// args: -pedantic-errors
template <class T, int V> struct Y { }; template <class T, class U, U v> struct Y<T, v> { }; int main() { } // error: partial specialization is not more specialized than primary template
