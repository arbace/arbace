// args: -pedantic-errors
template <class T, typename T::foo V> struct Y { }; template <class T, class U, U v> struct Y<T, v> { }; int main() { } // error: partial specialization is not more specialized than primary template
