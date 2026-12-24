// cpp-dead-case-1224 (main's review of fd51800e90, k2.C): g++ 15.2 refuses every function as the argument of a parameter typed by
// a typedef of a pointer to a non-returning function (template/pr34938-1.C's), whatever the function says: a template's
// specialization, g and &g of GNU's noreturn, the standard [[noreturn]], a plain function; S<...> asks that alone, and bar<...>
// and baz<...> through it ("no matches converting function"). A plain initialization of such a pointer it takes (c2, c3).
// The checker's noret-check! refuses always, so whether it sees the attribute does not matter; it had taken GNU's spelling.
// clang++ 23 differs (it takes GNU's spelling and refuses the others); g++ is followed.
typedef void (*fptr)() __attribute((noreturn));
template<int> __attribute__((noreturn)) void foo();
__attribute__((noreturn)) void g();
[[noreturn]] void h();
void plain();
template<fptr> struct S {};
template<fptr> void bar();
S<foo<0>> s1; // { dg-error "" }
S<g> s2; // { dg-error "" }
S<&g> s3; // { dg-error "" }
S<h> s4; // { dg-error "" }
S<plain> s5; // { dg-error "" }
void (*b1)() = bar<foo<0>>; // { dg-error "" }
void (*b2)() = bar<g>; // { dg-error "" }
void (*b3)() = &bar<&g>; // { dg-error "" }
void (*b4)() = bar<h>; // { dg-error "" }
void (*b5)() = bar<plain>; // { dg-error "" }
template<fptr> __attribute__((noreturn)) void baz();
fptr c1 = baz<g>; // { dg-error "" }
fptr c2 = g;
fptr c3 = plain; // { dg-error "" } (the control: an error said where g++ takes it)
