struct S { template <class T> int g(T) { return 2; } };
template <> int S::g(int) { return 14; }
template <> int S::g(int) { return 15; } // error: redefinition of 'g'
