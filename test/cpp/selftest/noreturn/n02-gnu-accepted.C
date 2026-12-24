// cpp-dead-case-1224 (main's review of 01b248d004): the checker stays blind to a standard [[noreturn]], which gives g++'s
// verdict here by accident (sema's noreturn-node?: the code generator alone reads the native parser's node of [[noreturn]]).
// GNU's spelling, accepted before and after: the checker's rule for it (CPP-SURVEY.md, cpp-tmpl-c).
typedef void (*fptr)() __attribute((noreturn));
template<int> __attribute__((noreturn)) void foo();
template<fptr> void bar();
__attribute__((noreturn)) void g();
fptr f = bar< foo<0> >;
fptr h = bar< g >;
