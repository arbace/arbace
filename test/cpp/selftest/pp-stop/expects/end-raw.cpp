#define f(x) x
#define g(x) x
const char *s = R"(" g(( )";
int b = f (1; // { dg-error "macro .f." "" { target *-*-* } 5 }
int c;
