// args: -pedantic-errors
template <class T, T V> int y = 0; template <class T, class U, U v> int y<T, v> = 1; int main() { } // error: partial specialization is not more specialized than primary template
