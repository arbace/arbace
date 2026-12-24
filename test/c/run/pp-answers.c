/* ci-run verdict: exit 0. (c-front-silent-1224) valid texts the preprocessor answered wrongly without a word. Each number and text is gcc 15.2's own under gnu23. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int n;
#define IS(a, b) do { n++; if ((a) != (b)) { printf("line %d: %lld for %lld\n", __LINE__, (long long)(a), (long long)(b)); abort(); } } while (0)
#define S(...) #__VA_ARGS__
#define TEXT(s, ...) do { n++; if (strcmp(S(__VA_ARGS__), s)) { printf("line %d: %s for %s\n", __LINE__, S(__VA_ARGS__), s); abort(); } } while (0)

/* the arguments of a variadic macro through ##: `,` and nothing are two arguments, not none */
#define E(a, ...) S(a, ##__VA_ARGS__)
#define G(a...) S(x, ##a)
#define cat(x, y) x##########y

/* an argument is expanded once, however often a __VA_OPT__ asks for it, in the order of the places */
#define COUNTS(a, ...) { a __VA_OPT__(,) __VA_ARGS__ }
#define TWICE(a, ...) { __VA_OPT__(a) , __VA_ARGS__ , a }
static const int once[] = COUNTS(1, __COUNTER__), next = __COUNTER__, two[] = TWICE(__COUNTER__, __COUNTER__), last = __COUNTER__;

/* the operators of an #if */
#if 'ab' == 24930 && 'abcd' == 1633837924
enum { chars = 1 };
#else
enum { chars = 0 };
#endif
#if (4 >> -1) == 8 && (4 << -1) == 2 && (-4 >> 1) == -2
enum { shifts = 1 };
#else
enum { shifts = 0 };
#endif
#if (1 ? 2, 3 : 4) == 3
enum { middle = 1 };
#else
enum { middle = 0 };
#endif
#if u8'a' == 97 && L'ab' == 98 && 1'000 == 1000
enum { digits = 1 };
#else
enum { digits = 0 };
#endif
#if 0
#elifdef __GNUC__
enum { elifs = 1 };
#else
enum { elifs = 0 };
#endif

/* names every __has_ operator answers, asked by nobody before */
#if __has_attribute(packed) && __has_attribute(__noinline__) && __has_builtin(__builtin_printf) && !__has_attribute(nosuch) && !__has_builtin(nosuch)
enum { has = 1 };
#else
enum { has = 0 };
#endif
#if __has_c_attribute(deprecated) == 202311 && __has_c_attribute(gnu::packed) == 1
enum { has_c = 1 };
#else
enum { has_c = 0 };
#endif

/* #line's name is a string: its escapes are read */
#line 5 "a\"b\\c"
static const char named[] = __FILE__; enum { line = __LINE__ };
#line 64 "pp-answers.c"
/* a predefined name of the program's own */
#undef __FILE__
#define __FILE__ "ours"
static const char file[] = __FILE__;

/* a paste is the token its text reads as */
#define P(a, b) a##b
#if (1 P(<, <) 3) != 8 || !(1 P(=, =) 1) || !(1 P(!, =) 2)
#error "a paste kept its left operand's kind"
#endif

/* (c-pp-dg-1224) a macro of the program's own named __COUNTER__ */
#undef __COUNTER__
#define __COUNTER__ 7
enum { counter = __COUNTER__ + __COUNTER__ };
#undef __COUNTER__

/* empty arguments pasted are placemarkers, which the next ## pastes to: not to the token before them */
#define E4(a, b) S((1 a##b##1) (a##1##b) () [2##a##b##2])
#define J(x, ...) S(x##,##__VA_ARGS__)

/* one name, in UTF-8 and with \\u; a poisoned macro is one no more */
#define h\u0127 1
#pragma push_macro("hħ")
#undef hħ
#define hħ 0
#pragma pop_macro("h\u0127")
enum { pushed = h\u0127 };
#define poisoned 1
#define uses poisoned
#pragma GCC poison poisoned
#if __has_feature(__tls__) && __has_extension(__c_alignas__) && !__has_feature(__tls)
enum { features = 1 };
#else
enum { features = 0 };
#endif
static const char raw[] = R"/"'(a)/"'";
/* a call's kept text over a line's end */
#define ID(x) x
static int width(int n, ...) { __builtin_va_list ap; __builtin_va_start(ap, n); int r = __builtin_va_arg(ap, unsigned
  int) == 5u && ID(sizeof(unsigned // a comment
  short)) == 2; __builtin_va_end(ap); return r; }

int main(void) {
  TEXT("a , b,c", a , b,c);
  IS(strcmp(E(1,,), "1,,"), 0); IS(strcmp(E(1,), "1,"), 0); IS(strcmp(E(1), "1"), 0); IS(strcmp(E(1,,2), "1,,2"), 0);
  IS(strcmp(G(,), "x,,"), 0); IS(strcmp(G(), "x"), 0); IS(strcmp(G(,,3), "x,,,3"), 0);
  IS(cat(1, 2), 12);
  IS(chars, 1); IS(shifts, 1); IS(middle, 1); IS(digits, 1); IS(elifs, 1); IS(has, 1); IS(has_c, 1);
  IS(strcmp(file, "ours"), 0);
  IS(strcmp(named, "a\"b\\c"), 0); IS(line, 5);
  IS(once[1], 0); IS(next, 1); IS(two[0], 2); IS(two[1], 3); IS(two[2], 2); IS(last, 4);
  IS(counter, 14); IS(pushed, 1); IS(features, 1); IS(strcmp(raw, "a"), 0); IS(width(1, 5u), 1);
  IS(strcmp(E4(,), "(1 1) (1) () [22]"), 0); IS(strcmp(E4(,5), "(1 51) (15) () [252]"), 0); IS(strcmp(E4(6,), "(1 61) (61) () [262]"), 0);
  IS(strcmp(J(1), "1"), 0); IS(strcmp(S(uses), "uses"), 0);
#define T(x) #x
  IS(strcmp(T("a" \), "\"a\" "), 0);
  IS(1 P(<, <) 3, 8); IS(2 P(>, =) 1, 1); IS(1 P(!, =) 1, 0); IS(sizeof P(L, "ab"), 12);
  printf("%d answers\n", n);
  return 0;
}
