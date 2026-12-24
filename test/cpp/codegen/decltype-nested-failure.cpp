// a decltype met in a decltype's own operand fails it, a substitution failure of the signature: an alias's in an explicit
// template argument (nd1) and in sizeof's type operand (nd3); and decltype(sizeof(x), char()) is char, not size_t (nd5);
// SN has no begin, Str has: all 8, then all 1, as g++
#include <cstdio>
template <class T> T &&dv();
template <class T> using Beg = decltype(dv<T &>().begin());
struct SN { int i; }; struct Str { char *begin() { return 0; } };
template <class T> auto nd1(int) -> decltype(dv<Beg<T> *>(), char()) { return 0; } template <class T> long nd1(...) { return 0; }
template <class T, class = Beg<T>> char nd2(int) { return 0; } template <class T> long nd2(...) { return 0; }
template <class T> char nd3(int, decltype(sizeof(Beg<T>)) = 0) { return 0; } template <class T> long nd3(...) { return 0; }
template <class T> char nd4(int, Beg<T> * = 0) { return 0; } template <class T> long nd4(...) { return 0; }
template <class T> auto nd5(int) -> decltype(sizeof(dv<T>().begin()), char()) { return 0; } template <class T> long nd5(...) { return 0; }
int main() {
  std::printf("%d %d %d %d %d\n", (int)sizeof(nd1<SN>(0)), (int)sizeof(nd2<SN>(0)), (int)sizeof(nd3<SN>(0)), (int)sizeof(nd4<SN>(0)), (int)sizeof(nd5<SN>(0)));
  std::printf("%d %d %d %d %d\n", (int)sizeof(nd1<Str>(0)), (int)sizeof(nd2<Str>(0)), (int)sizeof(nd3<Str>(0)), (int)sizeof(nd4<Str>(0)), (int)sizeof(nd5<Str>(0)));
}
