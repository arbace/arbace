// cpp-census-1225: a class object as a non-type template argument, by its conversion function; a parameter that is not read
extern "C" int printf(const char*,...);using size_t=decltype(sizeof 0);
template<class T,T N>struct ic{static constexpr T value=N;constexpr operator T()const noexcept{return N;}};
struct D{int v;constexpr operator int()const{return v;}};enum class E{a,b};struct Ee{constexpr operator E()const{return E::b;}};
template<size_t N>constexpr int g(int v){return v+N;}template<int N>struct X{static constexpr int v=N;};template<E e>constexpr int h(){return (int)e*7;}
template<int N>int ov(int){return N;}template<class T>int ov(int){return -1;}
constexpr D gd{5};
template<class T>concept Can=requires(T t){X<t>::v;};
template<class T>int rf(const T&r){return X<r>::v+g<r>(1);}
int main(){constexpr D d{4};ic<size_t,2>l;Ee e;
printf("%d %d %d %d %d %d %d\n",g<l>(3),X<d>::v,X<gd>::v,g<ic<size_t,9>{}>(1),h<e>(),ov<d>(0),ov<D>(0));printf("%d\n",rf(ic<int,3>{}));
printf("%d%d\n",Can<ic<int,3>>,Can<D>);}
