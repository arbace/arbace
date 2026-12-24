// cpp-dead-case-1224 (main's review of 765e58b391): the checker reads a standard [[noreturn]] as it reads GNU's noreturn,
// one attribute in GCC (g++ handles both by handle_noreturn_attribute, the GCC 15.2 manual's "Common Function Attributes").
// GNU's spelling, accepted before and after: the rule n01 now shares.
typedef void (*fptr)() __attribute((noreturn));
template<int> __attribute__((noreturn)) void foo();
template<fptr> void bar();
__attribute__((noreturn)) void g();
fptr f = bar< foo<0> >;
fptr h = bar< g >;
