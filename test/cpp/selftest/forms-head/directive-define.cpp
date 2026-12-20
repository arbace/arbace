// std: gnu++20
// queue 872: a #define between two local declarations: the second uses the new value
template <class T> struct Box { T v; Box (T x) : v (x) { } };
struct Plain { int v; Plain (int x) : v (x) { } };
#define N 1
int ctad () {
  int a = N;
#undef N
#define N 2
  Box b = Box<int> {N};
  return a * 10 + b.v;
}
#undef N
#define N 1
int plain () {
  int a = N;
#undef N
#define N 2
  Plain b = Plain {N};
  return a * 10 + b.v;
}
#undef N
#define N 1
int autod () {
  int a = N;
#undef N
#define N 2
  auto b = Box<int> (N);
  return a * 10 + b.v;
}
#undef N
#define N 1
int dflt () {
  int a = N;
#undef N
#define N 2
  Box b (N);
  return a * 10 + b.v;
}
int main () { return (ctad () != 12) + 2 * (plain () != 12) + 4 * (autod () != 12) + 8 * (dflt () != 12); }
