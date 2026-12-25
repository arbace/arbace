struct A { int *p; long *q; }; bool f() { return &A::p == &A::q; } // error: cannot convert
