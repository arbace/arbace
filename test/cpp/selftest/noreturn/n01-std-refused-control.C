// cpp-dead-case-1224 (main's review of 01b248d004): the checker stays blind to a standard [[noreturn]], which gives g++'s
// verdict here by accident (sema's noreturn-node?: the code generator alone reads the native parser's node of [[noreturn]]).
// g++ 15.2 refuses a [[noreturn]] function as the argument of a parameter typed as a pointer to a non-returning function
// (template/pr34938-1.C's typedef; a99929's run). 01b248d004 had the checker read the attribute, and it took these.
typedef void (*fptr)() __attribute((noreturn));
template<int> [[noreturn]] void foo();
template<fptr> void bar();
[[noreturn]] void g();
fptr f = bar< foo<0> >; // { dg-error "noreturn" }
fptr h = bar< g >;
// { dg-error "noreturn" } (the control: one error line moved off)
fptr k = bar< &g >; // { dg-error "noreturn" }
