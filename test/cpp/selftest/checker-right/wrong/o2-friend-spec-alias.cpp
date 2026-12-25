template <class T> struct B { int k; }; template <class T> using Al = B<T>; struct C : B<int> { friend struct Al<int>; };
// error: using alias template specialization
