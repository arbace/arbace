// cpp-headers-8-1224: std::unordered_map and std::unordered_set (bits/hashtable.h), whose base _Hashtable_base and whose partial
// specializations' members a header's declaration had lost: a class's own std::hash, an initializer list, find, count, erase, at,
// contains, reserve, a copy and ==, an unordered_multimap, the order of a small table
#include <cstdio>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
struct K { int a; bool operator==(const K &) const = default; }; template <> struct std::hash<K> { size_t operator()(K k) const { return k.a; } };
int main() {
  std::unordered_map<std::string, int> m; for (int i = 0; i < 100; i++) m[std::to_string(i)] = i; int s = 0; for (auto &p : m) s += p.second;
  std::printf("%d %zu %d %zu", s, m.size(), m.find("42")->second, m.count("x")); size_t e = m.erase("42"); std::printf(" %zu %d\n", e, (int)m.contains("42"));
  m.reserve(1000); std::printf("%d %zu\n", (int)(m.load_factor() <= m.max_load_factor()), m.bucket_count());
  std::unordered_map<K, int> k{{K{1}, 5}}; k[K{2}] = 6; k.insert_or_assign(K{1}, 7); std::printf("%d %d %d\n", k.at(K{1}), k[K{2}], (int)k.try_emplace(K{2}, 9).second);
  std::unordered_set<int> u{1, 2, 2, 30, 17}; std::printf("%zu %d:", u.size(), (int)u.insert(1).second); for (int x : u) std::printf(" %d", x); u.erase(1); std::printf(" %zu\n", u.size());
  auto c = m; std::unordered_multimap<int, int> q{{1, 1}, {1, 2}}; std::printf("%d %zu\n", (int)(c == m), q.count(1)); try { m.at("none"); } catch (const std::out_of_range &) { std::printf("none\n"); }
}
