struct A; int f() { static_assert(sizeof(A) == 4); return 1; } struct A { int i; }; // error: invalid application of 'sizeof' to an incomplete type
