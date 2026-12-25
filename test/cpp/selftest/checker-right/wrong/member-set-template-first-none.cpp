struct M { template <class T> int f(T *) { return 5; } int f(long) { return 6; } };
int (M::*m1)(int) = &M::f; // error: no matches converting function
