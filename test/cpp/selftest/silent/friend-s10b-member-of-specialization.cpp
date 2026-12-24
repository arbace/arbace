// (s10 anew, b) A non-template member of one specialization as a friend, `friend ... M<int>::ok()` ([class.friend]/4): M<int>::ok
// has the access, M<char>::ok not; each asks through Box<U>::type, A, so its requirement is a substitution.
// expected: 1 0
extern "C" int printf(const char *, ...);
template <class U> struct Box;
template <class U> struct M { static constexpr bool ok(); };
struct A { private: int p = 1; friend constexpr bool M<int>::ok(); };
template <class U> struct Box { using type = A; };
template <class U> constexpr bool M<U>::ok() { return requires(typename Box<U>::type a) { a.p; }; }
constexpr int out[] = {M<int>::ok(), M<char>::ok()};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
