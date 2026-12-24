extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
template <class A, class B> struct w { static constexpr int k = sizeof(A) * 10 + sizeof(B); };
template <class... T> struct tl { static constexpr int n = sizeof...(T); };
template <class A, class... T> int k(w<A, T>...) { return 100 + sizeof(A) * 10 + sizeof...(T); }
int k(...) { return 1; }
template <class A, class... T> int kc(tl<w<A, T>...>) { return 100 + sizeof(A) * 10 + sizeof...(T); }
int kc(...) { return 2; }
template <class T> struct s { static constexpr int n = 0; };
template <class A, class... T> struct s<tl<w<A, T>...>> { static constexpr int n = 100 + sizeof(A) * 10 + sizeof...(T); };
template <class A, class... T> int kp(A, w<A, T>...) { return 200 + sizeof...(T); }
int kp(...) { return 3; }
template <int N, class... T> struct ar {}; template <int N, class... T> int kn(ar<N, T>...) { return N * 10 + sizeof...(T); } int kn(...) { return 4; }
template <template <class, class> class Q, class... T> int kt(Q<T, char>...) { return 300 + sizeof...(T); } int kt(...) { return 5; }
int main() {
  P(k(w<int, char>())); P(k(w<int, char>(), w<int, long>())); P(k(w<int, char>(), w<char, long>())); P(k());
  P(kc(tl<w<int, char>, w<int, int>>())); P(kc(tl<w<int, char>, w<char, int>>()));
  P(s<tl<w<int, char>, w<int, int>>>::n); P(s<tl<w<int, char>, w<long, int>>>::n);
  P(kp(1, w<int, char>(), w<int, long>())); P(kp(1, w<char, char>())); P(kp('a'));
  P(kn(ar<3, int>(), ar<3, char>())); P(kn(ar<3, int>(), ar<4, char>())); P(kt(w<int, char>(), w<long, char>())); P(kt(w<int, char>(), w<long, int>()));
  printf("\n");
}
