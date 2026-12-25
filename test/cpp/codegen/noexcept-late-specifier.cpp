// cpp-vector-order-1225: a noexcept-specifier asked before the body that needs it, std::terminate where it says true. From selftest/silent.
extern "C" int printf(const char *, ...);
extern "C" void _exit(int); namespace std { typedef void (*th)(); th set_terminate(th) noexcept; } extern "C" int fflush(void *); void onterm() { printf("term\n"); fflush(0); _exit(0); }
template <int N> struct Rec { static int r(int k) noexcept(noexcept(Rec<N - 1>::r(1))) { if (k == N) throw 7; return Rec<N - 1>::r(k); } }; template <> struct Rec<0> { static int r(int) noexcept { return 0; } }; template <> struct Rec<10> { static int r(int k) { return k; } };
int main() { std::set_terminate(onterm); try { Rec<13>::r(13); } catch (int i) { printf("a%d\n", i); } try { Rec<13>::r(12); } catch (int i) { printf("b%d\n", i); } fflush(0); try { Rec<3>::r(3); } catch (int i) { printf("c%d\n", i); } printf("end\n"); }
