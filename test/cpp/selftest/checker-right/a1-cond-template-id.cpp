// cpp-checker-cond-1224 (a32a's z26): tf<int> names one function, the written argument fitting the first template alone
template <class T> int tf(T) { return 1; } template <int N> int tf(int) { return N; } int g(int) { return 2; }
int main(int argc, char **) { bool b = argc > 0; return (b ? tf<int> : g)(1); }
