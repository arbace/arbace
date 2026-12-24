// cpp-diff-3-1223: #__VA_ARGS__ keeps the spaces around its commas, a new-line one of them, [cpp.stringize]/2, [cpp.replace.general]/11.
extern "C" int puts(const char *);
#define S(...) puts(#__VA_ARGS__)
#define T(a, b) S(b, a)
#define U(a, b) S(L<b>, a , b)
#define V(a, ...) S(a,__VA_ARGS__ , a) + puts(#a) + puts(#__VA_ARGS__)
#define N(x, ...) S(x __VA_OPT__(,) __VA_ARGS__)
#define W(x, args...) puts(#args) + S(args)
#define E(...) S(__VA_ARGS__, ##__VA_ARGS__)
int main() { T(int *, const int *); U(x, y); S(a , b); S(a,b); S( a ,b ); S(a  ,  b); S(a,
b); S(a
b, c
, d); 
  S(); S(,); S( , a, ); V(1,2,3); N(1); N(1, 2); N(1,2); 
  W(q, r , s); W(q,r,s); S(T(1, 2), (a , b)); S("a , \"b\"" , '\n'); E(a , b); S(/*c*/a/*d*/,/*e*/b); }
