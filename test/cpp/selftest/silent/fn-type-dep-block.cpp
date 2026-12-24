// cpp-decltype-function-1224: a function template's block-scope `T x;` instantiated with a function type is ill-formed
// ([temp.spec.general]/8)
template<class T> int f() { T x; return 1; }
int main() { return f<int(int)>() - 1; }
