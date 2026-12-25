// cpp-checker-road-1224 (a75a's s3): the checker gives up on the lambda (an init-capture that is a pack), so the private member named in it is
// not seen (g++ and clang++ refuse the program); the build says that it did not judge that place
template <class T> struct P { P() {} private: int x = 1; }; template <class... T> int f(T... t) {
  auto g = [...u = t] { P<int> p; return p.x + (0 + ... + u); }; return g(); }
int main() { return f(1, 2); }
