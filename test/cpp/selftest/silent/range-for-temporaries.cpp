// cpp-right-1225: from C++23 on every temporary of a range-based for's initializer lives to the loop's end, [class.temporary]/7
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
