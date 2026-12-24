// cpp-dead-case-1224 (main's review of 01b248d004): the checker stays blind to a standard [[noreturn]], which gives g++'s
// verdict here by accident (sema's noreturn-node?: the code generator alone reads the native parser's node of [[noreturn]]).
// The wrong side, refused before and after (template/pr34938-1.C): a function declared without noreturn is no argument of
// that parameter. A [[noreturn]] declaration of another function beside it changes nothing.
typedef void (*fptr)() __attribute((noreturn));
template<int> void foo();
template<fptr> void bar();
[[noreturn]] void g();
fptr f = bar< foo<0> >;
// { dg-error "noreturn" } (the control: its error line moved off)
