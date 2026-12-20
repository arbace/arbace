// std: gnu++20
// queue 872: members restrict-qualified after their parameters, and their parameters
// text: {:restrict 7}
struct S { int a = 0; int f(int *__restrict p) { return *p; } int g(int *p) __restrict; int h(int *p) const __restrict__ noexcept; auto k() __restrict -> int { return 0; } int l(char c = '(') { return 0; } int m(int *__restrict p); };
int S::g(int *p) __restrict { return *p; }
int S::h(int *p) const __restrict__ noexcept { return *p; }
template <class T> struct U { void r() __restrict; void q(T *__restrict); };
template <class T> void U<T>::r() __restrict {}
int main() { S s; int z = 0; return s.f(&z) + s.g(&z) + s.h(&z) + s.k() + s.l(); }
