// cpp-explicit-inst-1224: an explicit instantiation that defines nothing is refused by name
namespace n{template<class T>int f(T){return 1;}}template int n::f(int*,int); int main(){return 0;}
