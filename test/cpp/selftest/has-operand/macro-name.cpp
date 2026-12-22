// after-tag 443: libcpp expands the operand of every __has_* operator but __has_include's own (PR63831, PR65238), in an #if and
// outside it: a macro to a name, through macros, a macro to a scoped name, a function-like macro's invocation, an empty expansion
#define A unused
#define B A
#define C B
#define D __has_attribute(unused)
#define E __has_attribute(C)
#define F(X) __has_attribute(X)
#define d2 gnu::noreturn
#define ID(x) x
#define EMPTY
#define BI __add_pointer
#define FE __enumerator_attributes__
#if __has_attribute(C) && __has_builtin(BI) && __has_feature(FE) && __has_extension(FE) && __has_cpp_attribute(ID(gnu::noreturn))
int i;
#endif
int a = __has_attribute(C);
int b = D + E + F(C);
int c = __has_attribute(d2);
int e = __has_attribute(ID(unused));
int f = __has_cpp_attribute(ID(gnu::noreturn));
int g = __has_attribute(EMPTY unused EMPTY);
int h = __has_builtin(BI);
int j = __has_attribute(ID(
  C
));
