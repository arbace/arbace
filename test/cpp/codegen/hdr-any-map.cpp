// cpp-shared-ptr-1223: <any> and <map> whole, with <memory>'s allocate_shared, against g++.
#include <any>
#include <map>
#include <memory>
#include <string>
extern "C" int printf(const char *, ...);
static int live, bytes;
template <class T> struct al {
  using value_type = T; al() = default; template <class U> al(const al<U> &) {}
  T *allocate(std::size_t n) { ++live; bytes += (int)(n * sizeof(T) > 0); return static_cast<T *>(::operator new(n * sizeof(T))); }
  void deallocate(T *p, std::size_t) { --live; ::operator delete(p); }
  template <class U> bool operator==(const al<U> &) const { return true; }
};
struct big { long a[8]; big(long x) : a{x} {} };
struct nocopy { nocopy() = default; nocopy(const nocopy &) = delete; };
int main() {
  printf("%d%d%d%d\n", (int)std::is_constructible_v<std::any, int>, (int)std::is_constructible_v<std::any, nocopy>, (int)std::is_constructible_v<std::any, std::string>, (int)std::is_constructible_v<std::any, big &>);
  std::any a = 5, b = big(7), c;
  printf("%d %ld %d %d\n", std::any_cast<int>(a), std::any_cast<big &>(b).a[0], (int)c.has_value(), (int)(std::any_cast<long>(&a) == nullptr));
  c = b; a.swap(c); b.reset(); printf("%ld %d %d\n", std::any_cast<const big &>(a).a[0], std::any_cast<int>(c), (int)b.has_value());
  try { (void)std::any_cast<char>(c); } catch (const std::bad_any_cast &) { printf("bad\n"); }
  { auto p = std::allocate_shared<big>(al<big>(), 9L); auto q = p; printf("%ld %ld %d %d\n", q->a[0], (long)q.use_count(), live, bytes); }
  printf("%d\n", live);
  std::map<int, std::string> m{{3, "c"}, {1, "a"}}; m[2] = "b"; m.emplace(4, "d"); auto r = m.insert({1, "z"});
  printf("%d %d ", (int)r.second, (int)m.size()); for (auto &[k, v] : m) printf("%d%s", k, v.c_str());
  m.erase(3); printf(" %d %d %s\n", m.lower_bound(3)->first, (int)m.count(3), m.at(2).c_str());
  std::map<std::string, std::unique_ptr<int>, std::greater<>> u; u["x"] = std::make_unique<int>(1); u.try_emplace("y", new int(2)); for (auto &e : u) printf("%s%d", e.first.c_str(), *e.second); printf("\n");
  try { m.at(9); } catch (const std::out_of_range &) { printf("range\n"); }
}
