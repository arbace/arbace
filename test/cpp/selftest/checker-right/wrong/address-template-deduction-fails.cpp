template <class T> int s(T *) { return 1; }
int main() { int (*p)(int) = &s; return p(1); } // error: no matches converting function
