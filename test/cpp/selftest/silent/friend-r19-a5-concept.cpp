// Control (SPEC §51, cpp-diff-4): a concept is no class's member nor friend: HasP<A> is false asked from A's member and A's friend
// ([temp.constr.atomic]/3); a requires-expression written in the member itself is true.
// expected: 0 0 1
extern "C" int printf(const char *, ...);
template <class T> concept HasP = requires(T t) { t.p; };
struct A { private: int p = 1; public:
  template <class T> static constexpr bool c(T) { return HasP<T>; }
  template <class T> friend constexpr bool fc(T) { return HasP<T>; }
  template <class T> static constexpr bool r(T t) { return requires { t.p; }; } };
constexpr int out[] = {A::c(A{}), fc(A{}), A::r(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
