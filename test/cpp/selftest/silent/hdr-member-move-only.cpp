#include <cstdio>
#include <map>
#include <memory>
#include <type_traits>
#include <vector>
struct No { int k; explicit No(int k = 0) : k(k) {} No(No &&) = default; No &operator=(No &&) = default; };
struct H { std::vector<No> v; int id = 7; };
struct U { std::vector<std::unique_ptr<int>> v; };
struct D : H { int d = 4; };
H make(int n) { H h; for (int i = 0; i < n; i++) h.v.push_back(No(i)); return h; }
H pick(bool b) { H x = make(2), y = make(3); if (b) return x; return y; }
int main() {
  H a = make(4), b(std::move(a)); H c; c = std::move(b); std::printf("%zu%zu %d %d\n", a.v.size(), c.v.size(), c.v[3].k, (int)pick(false).v.size());
  std::vector<H> w; for (int i = 0; i < 5; i++) w.push_back(make(i)); std::printf("%zu %zu %d\n", w.size(), w[4].v.size(), w[4].v[3].k);
  std::map<int, H> m; m[3] = make(3); m.emplace(1, make(1)); for (auto &[k, h] : m) std::printf("%d:%zu ", k, h.v.size());
  D d; d.v.push_back(No(9)); D e(std::move(d)); std::printf("%d%d%d\n", e.v[0].k, e.id, e.d);
  U u; u.v.push_back(std::make_unique<int>(5)); U t = std::move(u); std::printf("%d %zu\n", *t.v[0], u.v.size());
  std::printf("%d%d%d%d\n", std::is_copy_constructible_v<H>, std::is_move_constructible_v<H>, std::is_nothrow_move_constructible_v<H>, std::is_copy_assignable_v<U>);
}
