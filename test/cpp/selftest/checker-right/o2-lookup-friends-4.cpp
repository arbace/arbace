// a friend declared alone, asked in a substitution: found by its class alone, its result's type the answer
template <class T> struct It {}; struct S { friend char g(It<S>); friend bool operator==(It<S>, It<S>); friend S *begin(It<S> &); friend S *end(It<S> &); template <class T> friend short h(It<S>, T); }; struct X {};
template <class T> auto ag(int) -> decltype(g(T{})); template <class T> long ag(...); template <class T> auto ah(int) -> decltype(h(T{}, 1)); template <class T> long ah(...);
template <class T> concept Eq = requires(T t) { t == t; }; template <class T> concept Rg = requires(T &t) { begin(t); end(t); };
static_assert(sizeof(ag<It<S>>(0)) == 1); static_assert(sizeof(ag<It<X>>(0)) == sizeof(long)); static_assert(sizeof(ag<It<It<S>>>(0)) == sizeof(long)); static_assert(sizeof(ah<It<S>>(0)) == 2); static_assert(sizeof(ah<It<X>>(0)) == sizeof(long));
static_assert(Eq<It<S>>); static_assert(!Eq<It<X>>); static_assert(Rg<It<S>>); static_assert(!Rg<It<X>>);
template <class T> struct W { friend T w(W); friend char v(W *, T); }; static_assert(sizeof(w(W<short>{})) == 2); static_assert(sizeof(w(W<char>{})) == 1); static_assert(sizeof(v((W<int> *)nullptr, 1)) == 1);
int main() { return 0; }
