// cpp-dead-case-1224 (main's review of 765e58b391): the checker reads a standard [[noreturn]] as it reads GNU's noreturn,
// one attribute in GCC (g++ handles both by handle_noreturn_attribute, the GCC 15.2 manual's "Common Function Attributes").
// The wrong side, refused before and after (template/pr34938-1.C): a function declared without noreturn is no argument of
// that parameter. A [[noreturn]] declaration of another function beside it changes nothing.
typedef void (*fptr)() __attribute((noreturn));
template<int> void foo();
template<fptr> void bar();
[[noreturn]] void g();
fptr f = bar< foo<0> >;
// { dg-error "noreturn" } (the control: its error line moved off)
