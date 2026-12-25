// cpp-lookup-late-2-1225 (B5): the current instantiation spelled otherwise, a partial's O<T *>, n::O<T>, another head's names: not a dependent argument, so v is found in the base
extern "C" int printf(const char*,...);int v(){return 1;}template<int N>struct BN{int v(){return 20+N;}};template<class T>struct BT{int v(){return 30+sizeof(T);}};
#define G int g(){return v();}
template<class T>struct O{static constexpr int a=4;};template<class T>struct O<T*>{static constexpr int a=5;struct s1:BN<O<T*>::a>{G};struct s2:BN<O<T *>::a>{G};struct s3:BN<O<T>::a>{G};struct s4:BN<O::a>{G};struct s5:BN<O<T**>::a>{G};};int main(){using X=O<int*>;printf("%d %d %d %d\n",X::s1().g(),X::s2().g(),X::s3().g(),X::s4().g());}
