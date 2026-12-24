template <class... T> struct B { struct I; typedef char U; }; template <class... U> struct B<U...>::I { int U; };
