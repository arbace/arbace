// cpp-right-1225: the == a defaulted <=> declares, only where the class declares none, before or after it, [class.compare.default]/5; a base's
// protected ==, [class.protected] (a32a's second reading)
extern "C" int printf(const char *, ...);
namespace std { struct strong_ordering { signed char v; static const strong_ordering less, equal, greater, equivalent; friend constexpr bool operator==(strong_ordering a, int) { return a.v == 0; } friend constexpr bool operator<(strong_ordering a, int) { return a.v < 0; } friend constexpr bool operator>(strong_ordering a, int) { return a.v > 0; } }; inline constexpr strong_ordering strong_ordering::less{-1}, strong_ordering::equal{0}, strong_ordering::greater{1}, strong_ordering::equivalent{0}; }
template <class T> concept Eq = requires(const T &a) { a == a; }; template <class T> concept Tw = requires(const T &a) { a <=> a; };
struct O { int o; };
struct Oe { O o; auto operator<=>(const Oe &) const = default; bool operator==(const Oe &) const { return true; } };
struct Eo { O o; bool operator==(const Eo &) const { return true; } auto operator<=>(const Eo &) const = default; };
struct Uz { int a; O z; auto operator<=>(const Uz &) const = default; bool operator==(const Uz &) const = default; };
struct Zu { int a; O z; bool operator==(const Zu &) const = default; auto operator<=>(const Zu &) const = default; };
struct Dd { int a; auto operator<=>(const Dd &) const = default; bool operator==(const Dd &) const = default; };
struct Fe { O o; auto operator<=>(const Fe &) const = default; friend bool operator==(const Fe &, const Fe &) { return true; } };
struct Im { int a; auto operator<=>(const Im &) const = default; }; struct In { O o; auto operator<=>(const In &) const = default; };
template <class T> struct Te { T t; auto operator<=>(const Te &) const = default; bool operator==(const Te &) const { return true; } };
struct Bp { int v; protected: bool operator==(const Bp &) const = default; }; struct Dp : Bp { int w; bool operator==(const Dp &) const = default; };
int main() {
  printf("%d%d%d%d%d%d%d%d%d%d\n", Eq<Oe>, Eq<Eo>, Eq<Uz>, Eq<Zu>, Eq<Dd>, Eq<Fe>, Eq<Im>, Eq<In>, Eq<Te<O>>, Eq<Dp>);
  printf("%d%d%d%d%d%d%d%d\n", Tw<Oe>, Tw<Eo>, Tw<Uz>, Tw<Zu>, Tw<Dd>, Tw<Fe>, Tw<Im>, Tw<Te<int>>);
  Oe a{1}, b{2}; Eo c{1}, d{2}; Te<O> t{1}, u{2}; Dd x{1}, y{2}; Fe f{1}, g{2}; printf("%d%d%d%d%d%d%d\n", a == b, c == d, t == u, x == y, x == x, x < y, f == g);
}
