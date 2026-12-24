int a3[3]; int (*pa)[3] = &a3; const int (*cpa)[3]; template <class T> int g4(T (*)[3]) { return 1; } template <class T> int g4(const T (*)[3]) { return 2; } int f() { return g4(cpa); }
int main() { }
