// cpp-explicit-inst-1224: an explicit instantiation that defines nothing is refused by name
template<class T>int v=1;template int w<int>; int main(){return 0;}
