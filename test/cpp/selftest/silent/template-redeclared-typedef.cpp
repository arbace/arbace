// cpp-census-1225: a non-type parameter's type spelled otherwise in the definition, <array>'s get
extern "C" int printf(const char*,...);using size_t=decltype(sizeof 0);
namespace s{using size_t=decltype(sizeof 0);template<class T,size_t N>struct array;
template<size_t I,class T,size_t N>constexpr T&get(array<T,N>&)noexcept;template<size_t I,class T,size_t N>constexpr T&&get(array<T,N>&&)noexcept;template<size_t I,class T,size_t N>constexpr const T&get(const array<T,N>&)noexcept;template<size_t I,class T,size_t N>constexpr const T&&get(const array<T,N>&&)noexcept;
template<class T,size_t N>struct array{T e[N];};
template<s::size_t I,class T,s::size_t N>[[nodiscard]]constexpr T&get(array<T,N>&a)noexcept{return a.e[I];}template<s::size_t I,class T,s::size_t N>[[nodiscard]]constexpr T&&get(array<T,N>&&a)noexcept{return static_cast<T&&>(a.e[I]);}template<s::size_t I,class T,s::size_t N>[[nodiscard]]constexpr const T&get(const array<T,N>&a)noexcept{return a.e[I];}template<s::size_t I,class T,s::size_t N>[[nodiscard]]constexpr const T&&get(const array<T,N>&&a)noexcept{return static_cast<const T&&>(a.e[I]);}}
int main(){const s::array<int,4>c{4,3,2,1};s::array<int,4>d{5,6,7,8};printf("%d %d %d\n",s::get<2>(c),s::get<1>(d),s::get<0>(static_cast<const s::array<int,4>&&>(c)));}
