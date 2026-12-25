// cpp-checker-road-1224 (a75a's s3): the checker gives up on the lambda (an init-capture that is a pack), so the wrong static_assert in it is
// not seen (g++ and clang++ refuse the program); the build says that it did not judge that place
template <class... T> int f(T... t) {
  auto g = [...u = t] { static_assert(sizeof(int) == 8); return (0 + ... + u); }; return g(); }
int main() { return f(1, 2); }
