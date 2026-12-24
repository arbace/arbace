template <class T> struct B { friend struct X; template <class U> friend void g(U); }; struct X { int T; };
