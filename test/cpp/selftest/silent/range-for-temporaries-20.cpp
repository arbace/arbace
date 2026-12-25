// cpp-right-1225: -std=c++20: the temporary ends before the loop, as g++ 15.2 and clang++ 23 have it
extern "C" int printf(const char*, ...);
struct Holder {
  int arr[2] = {1, 2};
  ~Holder() { printf("dtor\n"); }
  const Holder& self() const { return *this; }
};
int main() {
  for (int x : Holder().self().arr) { printf("body\n"); (void)x; }
  return 0;
}
