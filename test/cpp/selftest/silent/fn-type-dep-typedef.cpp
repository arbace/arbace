// cpp-decltype-function-1224: the same through a member typedef of the parameter: `typedef T F; F m;` is ill-formed for a function
// type T ([temp.spec.general]/8)
template<class T> struct W { typedef T F; F m; int k; };
W<int(int)> w;
int main() { return w.k; }
