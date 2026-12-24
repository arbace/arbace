template <class T> struct B { struct U; }; template <class U> struct B<U>::U { int x; };
