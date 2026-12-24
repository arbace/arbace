// cpp-requires-1224: a call asked about through a decltype, as std::invocable's, of a function whose constraint instantiates a class with a base
// written by an alias of a decltype: false for every type before, the base resolved with its parameters unbound to see whether it is dependent.
// std::invocable<std::ranges::less &, std::string_view, std::string_view> is one, asked before anything else named std::common_reference.
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept; template <class...> using V = void; template <bool, class T = void> struct Ei {}; template <class T> struct Ei<true, T> { typedef T type; };
template <class A, class B> using cr = decltype(false ? dv<A (&)()>()() : dv<B (&)()>()());
template <class A, class B, class = void> struct Cm { static constexpr int v = 0; }; template <class A, class B> struct Cm<A, B, V<cr<A, B>>> { static constexpr int v = 1; };
template <class T> struct Wr { static constexpr int v = 1; }; template <class A, class B> struct Bs : Wr<cr<A, B>> {}; struct N {}; struct M {};
struct F { template <class T, class U> requires (Bs<T, U>::v < 2) constexpr int operator()(T &&, U &&) const noexcept(Bs<T, U>::v) { return Bs<T, U>::v; } };
template <class Fn, class... A> struct Res { template <class G, class... B> static Ei<true, decltype(dv<G>()(dv<B>()...))> t(int); template <class...> static void t(...); typedef decltype(t<Fn, A...>(0)) type; };
template <class T> struct has { static constexpr bool v = true; }; template <> struct has<void> { static constexpr bool v = false; };
template <class Fn, class... A> concept Inv = has<typename Res<Fn, A...>::type>::v && requires(Fn &&f, A &&...a) { static_cast<Fn &&>(f)(static_cast<A &&>(a)...); };
int main() { printf("%d%d%d%d\n", Inv<F &, char, long>, Inv<F &, N, N>, Inv<F &, int, int>, Inv<F &, N>); }
