// cpp-lookup-late-2-1225 (B5): the current instantiation spelled otherwise, a partial's O<T *>, n::O<T>, another head's names: not a dependent argument, so v is found in the base
extern "C" int printf(const char*,...);int v(){return 1;}template<int N>struct BN{int v(){return 20+N;}};template<class T>struct BT{int v(){return 30+sizeof(T);}};
#define G int g(){return v();}
namespace n{template<class T>struct O{static constexpr int a=4;struct s1:BN<n::O<T>::a>{G};struct s2:BN<::n::O<T>::a>{G};struct s6:BN<O<T>::a+1>{G};struct s7:BN<n::O<T>::a+a>{G};struct s8:BN<sizeof(T)>{G};};}int main(){using X=n::O<int>;printf("%d %d %d %d %d\n",X::s1().g(),X::s2().g(),X::s6().g(),X::s7().g(),X::s8().g());}
