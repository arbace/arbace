// Two constraints that subsume each other, of which neither form has at most 1024 clauses, order nothing.
extern "C" int printf(const char *, ...); template <class T, int N> concept At = sizeof(T) >= N - N;
template <class T> concept P = At<T, 50> && (At<T, 0> || At<T, 1>) && (At<T, 2> || At<T, 3>) && (At<T, 4> || At<T, 5>) && (At<T, 6> || At<T, 7>) && (At<T, 8> || At<T, 9>) && (At<T, 10> || At<T, 11>) && (At<T, 12> || At<T, 13>) && (At<T, 14> || At<T, 15>) && (At<T, 16> || At<T, 17>) && (At<T, 18> || At<T, 19>) && (At<T, 20> || At<T, 21>);
template <class T> concept Q = P<T> && (At<T, 50> || (At<T, 0> && At<T, 1>) || (At<T, 2> && At<T, 3>) || (At<T, 4> && At<T, 5>) || (At<T, 6> && At<T, 7>) || (At<T, 8> && At<T, 9>) || (At<T, 10> && At<T, 11>) || (At<T, 12> && At<T, 13>) || (At<T, 14> && At<T, 15>) || (At<T, 16> && At<T, 17>) || (At<T, 18> && At<T, 19>) || (At<T, 20> && At<T, 21>));
template <P T> int m(T) { return 1; } template <Q T> int m(T) { return 2; } template <class T> concept Cm = requires (T t) { m(t); };
int main() { printf("%d\n", (int)Cm<int>); }
