struct K { int m(int) { return 1; } template <class T> int m(T *) { return 2; } };
int main() { int (K::*q)(long) = &K::m; K k; return (k.*q)(0); } // error: no matches converting function
