// cpp-explicit-inst-1224: an explicit instantiation that defines nothing is refused by name
template<class T>struct Q{int f(){return T::x;}};template struct Q<int>; int main(){return 0;}
