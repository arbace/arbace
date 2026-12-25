// cpp-lookup-late-1225: names and argument-dependent lookup see what is declared before the place that asks; refused before
int h(long); template <class T> int f(T t) { return h(t); } int h(double); int a = f(1);
