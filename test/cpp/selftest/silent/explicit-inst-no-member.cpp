// cpp-explicit-inst-1224: an explicit instantiation that defines nothing is refused by name
template<class T>struct Q{int f(){return 1;}};template int Q<int>::f(int); int main(){return 0;}
