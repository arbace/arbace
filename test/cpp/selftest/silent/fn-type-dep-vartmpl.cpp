// cpp-decltype-function-1224: a variable template `T vt;` specialized with a function type is ill-formed ([temp.spec.general]/8)
template<class T> T vt;
int main() { int (*p)(int) = vt<int(int)>; return p != nullptr ? 0 : 1; }
