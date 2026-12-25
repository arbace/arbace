// cpp-census-1225: a constexpr variable of a class parameter's conversion, <variant>'s swap
extern "C" int printf(const char*,...);using size_t=decltype(sizeof 0);inline constexpr size_t npos=-1;
template<class T,T N>struct ic{static constexpr T value=N;constexpr operator T()const noexcept{return N;}};
template<class T>T&&dv()noexcept;template<class F,class...A>struct ir{using type=decltype(dv<F>()(dv<A>()...));};template<class F,class...A>constexpr typename ir<F,A...>::type inv(F&&f,A&&...a){return static_cast<F&&>(f)(static_cast<A&&>(a)...);}
template<size_t N>constexpr int g(int v){return v+N;}
template<class T>struct W{int q=0;template<size_t N>constexpr void em(int k){q=k+N;}
 void sw(W&o){inv([this,&o](auto&&m,auto idx)mutable{constexpr size_t j=idx;if constexpr(j!=npos){em<j>(m);o.template em<j>(g<j>(1));}},7,ic<size_t,2>());}
 void s2(W&o){inv([this,&o](auto&&m,auto idx)mutable{if constexpr(idx!=npos){if(o.q==9)return;o.template em<idx>(m);em<idx>(3);}},7,ic<size_t,2>());}};
int main(){W<int>a,b;a.sw(b);printf("%d %d\n",a.q,b.q);a.s2(b);printf("%d %d\n",a.q,b.q);}
