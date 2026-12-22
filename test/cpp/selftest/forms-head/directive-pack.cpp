// std: gnu++20
// queue 872: pragmas between local classes and variables
template <class T> struct Box { T v; Box (T x) : v (x) { } };
int main () {
  int n = 0;
#pragma pack (push, 1)
  struct Q { char c; long l; } q {};
#pragma pack (pop)
  struct R { char c; long l; } r {};
#pragma omp parallel num_threads (1)
  Box e = Box<int> {3};
  return (sizeof (q) != 9) + 2 * (sizeof (r) != 16) + 4 * (e.v != 3) + n;
}
