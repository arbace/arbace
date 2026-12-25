// cpp-explicit-inst-1224: an explicit instantiation that defines nothing is refused by name
template<class T>int f(T){return 1;}template int f(int,int); int main(){return 0;}
