// cpp-explicit-inst-1224: an explicit instantiation that defines nothing is refused by name
template<class T>struct Q{static int s;};template<class T>int Q<T>::s=1;template int Q<int>::t; int main(){return 0;}
