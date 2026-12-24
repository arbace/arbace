// cpp-dead-case-1224 (main's review of 765e58b391): the checker reads a standard [[noreturn]] as it reads GNU's noreturn,
// one attribute in GCC (g++ handles both by handle_noreturn_attribute, the GCC 15.2 manual's "Common Function Attributes").
// A [[noreturn]] function is an argument of a parameter whose type is a typedef'd pointer to a non-returning function
// (template/pr34938-1.C's typedef): accepted, as its GNU spelling is (n02). It had been refused, "a function declared
// without noreturn": the native parser's node of [[noreturn]] begins at the name, which sema's noreturn-node? missed.
typedef void (*fptr)() __attribute((noreturn));
template<int> [[noreturn]] void foo();
template<fptr> void bar();
[[noreturn]] void g();
fptr f = bar< foo<0> >;
fptr h = bar< g >; // { dg-error "noreturn" } (the control: an error said where n01 has none)
fptr k = bar< &g >;
