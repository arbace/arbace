// rust-lifetime-names-1224 (part F of the lifetime checks): a lifetime not declared, left out where it may not be, or given wrongly.
// lt-e*: main's programs (data/rust-lifetime-names-1224/for-mac/lifetime-names.rs), each line's code and line rustc 1.99.1's, all but
// lt-e0491-assoc (E0309, `type O = &'a X` in `impl<'a, X> T<'a> for X`: X not known to outlive 'a, an outlives check and no name's: in
// assoc-outlives.rs). lt-x-*: wrong ones written here; lt-ok-*: right neighbours written by hand, by rustc's rules as the Reference and the error index
// state them; fault-*: a check's planted fault each (`// rf: fault NAME`), annotated with what the fault leaves.
//# lt-const-elided
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S; impl S { const C: &str = "a"; } fn main() { S::C; }
//# lt-e0106-field
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S { x: &i32 } fn main() { S { x: &1 }; } //~ E0106
//# lt-e0106-ret
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f() -> &i32 { &1 } fn main() { f(); } //~ E0106
//# lt-e0106-two
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f(x: &i32, y: &i32) -> &i32 { x } fn main() { f(&1, &2); } //~ E0106
//# lt-e0107-many
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); fn f(x: S<'static, 'static>) {} fn main() { } //~ E0107
//# lt-e0107-none
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S(i32); fn f(x: S<'static>) {} fn main() { f(S(1)); } //~ E0107
//# lt-e0195-early
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T { fn f<'a>(x: &'a str) -> &'a str; } struct B; impl T for B { fn f<'a: 'a>(x: &'a str) -> &'a str { x } } fn main() { } //~ E0195
//# lt-e0195-more
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T { fn f<'a>(x: &'a str); } struct B; impl T for B { fn f(x: &str) {} } fn main() { }
//# lt-e0195-type
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T { type A<'a>; } impl T for i32 { type A = i32; } fn main() { } //~ E0195
//# lt-e0226-two
// rf: bodies
// rf: lines
#![allow(warnings)]
trait F {} type A<'a, 'b> = dyn F + 'a + 'b; fn main() { } //~ E0226
//# lt-e0261-alias
// rf: bodies
// rf: lines
#![allow(warnings)]
type A = &'a i32; fn main() { let x: A = &1; } //~ E0261
//# lt-e0261-body
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let x: &'q i32 = &1; println!("{x}"); } //~ E0261
//# lt-e0261-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<T: 'a>(x: T) -> T { x } fn main() { f(1); } //~ E0261
//# lt-e0261-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f(x: Box<dyn Fn() + 'b>) { x() } fn main() { f(Box::new(|| ())); } //~ E0261
//# lt-e0261-fn
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f(x: &'a i32) -> i32 { *x } fn main() { f(&1); } //~ E0261
//# lt-e0261-impl
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); impl S<'a> { fn g(&self) -> i32 { *self.0 } } fn main() { S(&1).g(); } //~ E0261
//# lt-e0261-label-kind
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T { type A; } impl T for i32 { type A = &'z i32; } fn main() { } //~ E0261
//# lt-e0261-struct
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S { x: &'a i32 } fn main() { } //~ E0261
//# lt-e0262-static
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'static>(x: &'static i32) -> i32 { *x } fn main() { f(&1); } //~ E0262
//# lt-e0316-nested
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T<'a, 'b> {} fn f<X>(x: X) where for<'a> &'a X: for<'b> T<'a, 'b> {} fn main() { } //~ E0316
//# lt-e0392-enum
// rf: bodies
// rf: lines
#![allow(warnings)]
enum E<'a> { A } fn main() { E::A; } //~ E0392
//# lt-e0392-type
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<T> { x: i32 } fn main() { S::<i32> { x: 1 }; } //~ E0392
//# lt-e0392-unused
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a> { x: i32 } fn main() { S { x: 1 }; } //~ E0392
//# lt-e0403-twice
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a, 'a>(x: &'a i32) -> i32 { *x } fn main() { f(&1); } //~ E0403
//# lt-e0478-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait W<'a> {} struct P<'k, 's: 'k> { c: Box<dyn W<'k> + 's> } fn main() { }
//# lt-e0581-fnptr
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let f: for<'a> fn() -> &'a i32; } //~ E0581
//# lt-e0582-assoc
// rf: bodies
// rf: lines
#![allow(warnings)]
fn g<F>(t: F, x: &i32) where F: for<'a> Iterator<Item = &'a i32> {} fn main() { } //~ E0582
//# lt-e0582-output
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<F>(t: F) where F: for<'a> Fn(i32) -> Option<&'a i32> { t(1); } fn main() { f(|_| None); } //~ E0582
//# lt-e0621-n
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let f = |x: &'c i32| *x; f(&1); } //~ E0261
//# lt-e0637-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<T: Into<&u32>>(x: T) {} fn main() { } //~ E0637
//# lt-e0637-under
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'_>(x: &'_ i32) {} fn main() { f(&1); } //~ E0637
//# lt-e0637-where
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<T>(x: T) where T: '_ {} fn main() { } //~ E0637
//# lt-static-in-generic
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<const N: &'a str>() {} fn main() { } //~ E0770
//# lt-ok-impl-items
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); impl<'a> S<'a> { fn g(&self) -> &'a i32 { self.0 } fn h<'b>(&self, x: &'b i32) -> &'b i32 { x } } fn main() { let s = S(&1); s.g(); s.h(&2); }
//# lt-ok-trait-items
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T<'a> { fn f(&self, x: &'a i32) -> &'a i32; } impl<'a> T<'a> for i32 { fn f(&self, x: &'a i32) -> &'a i32 { x } } fn main() { 1.f(&2); }
//# lt-ok-for-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<F>(f: F) where F: for<'a> Fn(&'a i32) -> &'a i32 { f(&1); } fn main() { f(|x| x); }
//# lt-ok-for-predicate
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} impl<'a> Tr<'a> for &'a i32 {} fn f<X>() where for<'a> &'a X: Copy {} fn g<X>() where for<'a> &'a X: Tr<'a> {} fn main() { f::<u8>(); }
//# lt-ok-fn-pointer
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let f: for<'a> fn(&'a i32) -> &'a i32 = |x| x; f(&1); let g: fn(&i32) -> &i32 = |x| x; g(&2); }
//# lt-ok-dyn-for
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f(x: Box<dyn for<'a> Fn(&'a i32) -> &'a i32>) { x(&1); } fn main() { f(Box::new(|x| x)); }
//# lt-ok-labels
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a>(x: &'a i32) -> i32 { 'b: loop { break 'b *x; } } fn main() { 'a: for i in 0..2 { if i == 1 { break 'a; } } let v = 'c: { break 'c 3 }; f(&v); }
//# lt-ok-anonymous
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); impl S<'_> { fn g(&self) -> &i32 { self.0 } } fn f(x: &i32, s: S<'_>) -> &'static i32 { &5 } fn h(s: &S) -> i32 { *s.0 } fn k(x: &'_ i32) -> &'_ i32 { x } fn main() { let s = S(&1); s.g(); f(&1, S(&2)); h(&s); k(&3); }
//# lt-ok-macros
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! m { ($l:lifetime) => { fn h<$l>(x: &$l u8) -> &$l u8 { x } }; } m!('q); macro_rules! n { () => { struct W<'w>(&'w u8); fn w<'v>(x: &'v u8) -> W<'v> { W(x) } } } n!(); fn main() { h(&1); w(&2); }
//# lt-ok-static
// rf: bodies
// rf: lines
#![allow(warnings)]
static S: &str = "a"; const C: &'static [&str] = &["b"]; fn f() -> &'static str { S } fn main() { f(); C; }
//# lt-ok-outlives
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a, 'b: 'a, T: 'b>(x: &'a T, y: &'b T) -> &'a T where 'b: 'a, T: 'a { if true { x } else { y } } fn main() { f(&1, &2); }
//# lt-ok-opaque
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a>(x: &'a i32) -> impl Sized + use<'a> { x } fn g<'a>(x: &'a i32) -> impl Fn() -> i32 + 'a { move || *x } fn main() { f(&1); g(&2)(); }
//# lt-ok-gat
// rf: bodies
// rf: lines
#![allow(warnings)]
trait L { type I<'a> where Self: 'a; fn get<'a>(&'a self) -> Self::I<'a>; } impl L for Vec<i32> { type I<'a> = &'a i32 where Self: 'a; fn get<'a>(&'a self) -> Self::I<'a> { &self[0] } } fn main() { vec![1].get(); }
//# lt-ok-bound-output
// rf: bodies
// rf: lines
#![allow(warnings)]
fn g<F>(t: F) where F: for<'a> Fn(&'a i32) -> Option<&'a i32> { t(&1); } fn h<I>(i: I) where for<'a> &'a I: IntoIterator<Item = &'a i32> {} fn main() { g(|x| Some(x)); h(vec![1]); }
//# lt-ok-turbofish
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a: 'a>(x: &'a i32) -> i32 { *x } fn g<'a: 'a, 'b>(x: &'a i32, y: &'b i32) -> i32 { *x } fn main() { f::<'static>(&1); g::<'static>(&1, &2); }
//# lt-ok-object-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait F {} fn f<'a>(x: Box<dyn F + Send + 'a>) {} fn main() {}
//# lt-ok-written
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); struct R<'b> { s: S<'b>, t: &'b i32 } type A<'c> = &'c S<'c>; fn main() { let s = S(&1); let r = R { s: S(&2), t: &3 }; let a: A = &s; }
//# lt-ok-impl-header
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt; struct S<'a>(&'a i32); impl fmt::Debug for S<'_> { fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result { Ok(()) } } impl<'a> S<'a> { fn new(x: &'a i32) -> Self { S(x) } } fn main() { println!("{:?}", S::new(&1)); }
//# lt-ok-closure-in-method
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); impl<'a> S<'a> { fn g(&self) -> i32 { let c = |x: &'a i32| *x; c(self.0) } } fn main() { S(&1).g(); }
//# lt-ok-object-default
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T {} struct F<'a, 'b, X: ?Sized + 'a + 'b>(&'a i32, &'b i32, Box<X>); type A<'a, 'b> = F<'a, 'b, dyn T + 'a>; type B<'a> = &'a dyn T; fn main() {}
//# lt-ok-supertrait-default
// rf: bodies
// rf: lines
#![allow(warnings)]
trait F<'f>: 'f {} trait Z<'f>: F<'f> {} struct S<'f> { x: Box<dyn Z<'f>> } fn main() {}
//# lt-ok-trait-bounds
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn f(&self) -> &'a i32; } fn h<'x, T: Tr<'x> + 'x>(t: T) -> &'x i32 { t.f() } fn k<T>(t: T) where T: Fn(&i32) -> &i32 { t(&1); } fn main() { k(|x| x); }
//# lt-ok-closure-binder
// rf: bodies
// rf: lines
#![feature(closure_lifetime_binder)]
#![allow(warnings)]
fn main() { let c = for<'a> |x: &'a i32| -> &'a i32 { x }; c(&1); }
//# lt-ok-object-one-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T {} struct G<'a, X: ?Sized + 'a>(&'a X); type C<'a> = G<'a, dyn T>; struct H<'a, 'b, X: ?Sized + 'a + 'b>(&'a i32, &'b i32, Box<X>); type D<'a, 'b> = H<'a, 'b, dyn T + Send + 'a>; fn main() {}
//# lt-ok-impl-lifetime-used
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); trait T { type A; } impl<'a> T for S<'a> { type A = &'a i32; } fn main() {}
//# fault-rf-lifetime-names-e0261-fn
// rf: bodies
// rf: lines
// rf: fault rf-lifetime-names
#![allow(warnings)]
fn f(x: &'a i32) -> i32 { *x } fn main() { f(&1); }
//# fault-rf-lifetime-names-e0261-struct
// rf: bodies
// rf: lines
// rf: fault rf-lifetime-names
#![allow(warnings)]
struct S { x: &'a i32 } fn main() { }
//# fault-rf-lifetime-names-static-in-generic
// rf: bodies
// rf: lines
// rf: fault rf-lifetime-names
#![allow(warnings)]
fn f<const N: &'a str>() {} fn main() { }
//# fault-rf-lifetime-params-e0637-under
// rf: bodies
// rf: lines
// rf: fault rf-lifetime-params
#![allow(warnings)]
fn f<'_>(x: &'_ i32) {} fn main() { f(&1); }
//# fault-rf-anon-report-e0637-where
// rf: bodies
// rf: lines
// rf: fault rf-anon-report
#![allow(warnings)]
fn f<T>(x: T) where T: '_ {} fn main() { }
//# fault-rf-anon-report-e0637-bound
// rf: bodies
// rf: lines
// rf: fault rf-anon-report
#![allow(warnings)]
fn f<T: Into<&u32>>(x: T) {} fn main() { }
//# fault-rf-binder-lifetimes-e0582-output
// rf: bodies
// rf: lines
// rf: fault rf-binder-lifetimes
#![allow(warnings)]
fn f<F>(t: F) where F: for<'a> Fn(i32) -> Option<&'a i32> { t(1); } fn main() { f(|_| None); }
//# fault-rf-binder-lifetimes-e0581-fnptr
// rf: bodies
// rf: lines
// rf: fault rf-binder-lifetimes
#![allow(warnings)]
fn main() { let f: for<'a> fn() -> &'a i32; }
//# fault-rf-binder-lifetimes-e0226-two
// rf: bodies
// rf: lines
// rf: fault rf-binder-lifetimes
#![allow(warnings)]
trait F {} type A<'a, 'b> = dyn F + 'a + 'b; fn main() { }
//# fault-rf-binder-lifetimes-e0316-nested
// rf: bodies
// rf: lines
// rf: fault rf-binder-lifetimes
#![allow(warnings)]
trait T<'a, 'b> {} fn f<X>(x: X) where for<'a> &'a X: for<'b> T<'a, 'b> {} fn main() { }
//# lt-x-e0401-outer
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a>(x: &'a u8) { fn g(y: &'a u8) {} } fn main() { } //~ E0401
//# lt-e0106-alias
// rf: bodies
// rf: lines
#![allow(warnings)]
type A = &i32; fn main() { let x: A = &1; } //~ E0106
//# lt-e0106-path
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); struct R { s: S } fn main() { } //~ E0106
//# lt-e0106-trait-assoc
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T { type A; } impl T for i32 { type A = &i32; } fn main() { } //~ codeless
//# lt-e0106-under
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f() -> Option<&'_ i32> { None } fn main() { f(); } //~ E0106
//# lt-e0262-struct
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'static>(&'static i32); fn main() { S(&1); } //~ E0262
//# lt-e0726-elided
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt; struct S<'a>(&'a i32); impl fmt::Debug for S { fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result { Ok(()) } } fn main() { } //~ E0726
//# fault-rf-static-param-e0262-struct
// rf: bodies
// rf: lines
// rf: fault rf-static-param
#![allow(warnings)]
struct S<'static>(&'static i32); fn main() { S(&1); } //~ E0262 E0392
//# fault-rf-unnamed-e0106-path
// rf: bodies
// rf: lines
// rf: fault rf-unnamed
#![allow(warnings)]
struct S<'a>(&'a i32); struct R { s: S } fn main() { }
//# fault-rf-unnamed-e0106-trait-assoc
// rf: bodies
// rf: lines
// rf: fault rf-unnamed
#![allow(warnings)]
trait T { type A; } impl T for i32 { type A = &i32; } fn main() { }
//# fault-rf-header-lifetimes-e0726-elided
// rf: bodies
// rf: lines
// rf: fault rf-header-lifetimes
#![allow(warnings)]
use std::fmt; struct S<'a>(&'a i32); impl fmt::Debug for S { fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result { Ok(()) } } fn main() { }
//# fault-rf-unnamed-e0106-under
// rf: bodies
// rf: lines
// rf: fault rf-unnamed
#![allow(warnings)]
fn f() -> Option<&'_ i32> { None } fn main() { f(); }
//# lt-e0107-fn
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a: 'a>(x: &'a i32) {} fn main() { f::<'static, 'static>(&1); } //~ E0107
//# lt-e0207-lifetime
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S; trait T { type A; } impl<'a> T for S { type A = &'a i32; } fn main() { } //~ E0207
//# lt-e0227-ambiguous
// rf: bodies
// rf: lines
#![allow(warnings)]
trait F<'f>: 'f {} trait B<'b>: 'b {} trait Z<'f, 'b>: F<'f> + B<'b> {} struct S<'f, 'b> { x: dyn Z<'f, 'b> } fn main() { } //~ E0227
//# lt-e0228-object
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T {} struct F<'a, 'b, X: ?Sized + 'a + 'b> { x: &'a i32, y: &'b i32, t: Box<X> } type A<'a, 'b> = F<'a, 'b, dyn T>; fn main() { } //~ E0228
//# lt-e0794-late
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<'a>(x: &'a str) -> &'a str { x } fn main() { f::<'static>("a"); } //~ E0794
//# fault-rf-fn-lifetimes-e0794-late
// rf: bodies
// rf: lines
// rf: fault rf-fn-lifetimes
#![allow(warnings)]
fn f<'a>(x: &'a str) -> &'a str { x } fn main() { f::<'static>("a"); }
//# fault-rf-fn-lifetimes-e0107-fn
// rf: bodies
// rf: lines
// rf: fault rf-fn-lifetimes
#![allow(warnings)]
fn f<'a: 'a>(x: &'a i32) {} fn main() { f::<'static, 'static>(&1); }
//# fault-rf-impl-lifetimes-e0207-lifetime
// rf: bodies
// rf: lines
// rf: fault rf-impl-lifetimes
#![allow(warnings)]
struct S; trait T { type A; } impl<'a> T for S { type A = &'a i32; } fn main() { }
//# fault-rf-object-lifetimes-e0228-object
// rf: bodies
// rf: lines
// rf: fault rf-object-lifetimes
#![allow(warnings)]
trait T {} struct F<'a, 'b, X: ?Sized + 'a + 'b> { x: &'a i32, y: &'b i32, t: Box<X> } type A<'a, 'b> = F<'a, 'b, dyn T>; fn main() { }
//# fault-rf-object-lifetimes-e0227-ambiguous
// rf: bodies
// rf: lines
// rf: fault rf-object-lifetimes
#![allow(warnings)]
trait F<'f>: 'f {} trait B<'b>: 'b {} trait Z<'f, 'b>: F<'f> + B<'b> {} struct S<'f, 'b> { x: dyn Z<'f, 'b> } fn main() { }
//# lt-x-e0316-same-name
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<F>(g: F) where for<'a> F: for<'a> Fn(&'a u8) {} fn main() { } //~ E0316 E0496
//# lt-x-e0637-where-ref
// rf: bodies
// rf: lines
#![allow(warnings)]
fn f<T>() where &T: Copy {} fn main() { } //~ E0637
//# lt-x-e0262-twice
// rf: bodies
// rf: lines
#![allow(warnings)]
fn u<'static, 'static>() {} fn main() {} //~ E0403 E0262
//# fault-rf-lifetime-params-e0262-twice
// rf: bodies
// rf: lines
// rf: fault rf-lifetime-params
#![allow(warnings)]
fn u<'static, 'static>() {} fn main() {} //~ E0403
//# lt-x-e0106-assoc-path
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); trait T { type A; } impl T for i32 { type A = S; } fn main() { } //~ E0106
//# fault-rf-unnamed-e0106-assoc-path
// rf: bodies
// rf: lines
// rf: fault rf-unnamed
#![allow(warnings)]
struct S<'a>(&'a i32); trait T { type A; } impl T for i32 { type A = S; } fn main() { }
//# lt-x-e0726-async
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); async fn f(s: S) {} fn main() { } //~ E0726
//# lt-ok-async-trait
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); trait T { async fn f(s: S); } fn main() { }
//# lt-ok-async-written
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); trait T { async fn f(s: S<'_>); async fn g<'a>(s: S<'a>, t: &'a i32); } fn main() { }
//# lt-x-e0726-async-trait-body
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a u8); trait T { async fn f(s: S) {} } fn main() { } //~ E0726
//# lt-x-e0726-async-inherent
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a u8); struct Q; impl Q { async fn f(s: S) {} } fn main() { } //~ E0726
//# lt-x-e0726-async-trait-impl
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a u8); struct Q; trait T { async fn f(s: S<'_>); } impl T for Q { async fn f(s: S) {} } fn main() { } //~ E0726
//# lt-x-e0726-async-option
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a u8); async fn f(s: Option<S>) {} fn main() { } //~ E0726
//# lt-ok-async-return
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a u8); async fn f(s: &u8) -> S { S(s) } fn main() { }
//# lt-ok-async-closure
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a u8); fn main() { let c = async |s: S| {}; }
//# fault-rf-header-lifetimes-async
// rf: lines
// rf: fault rf-header-lifetimes
#![allow(warnings)]
struct S<'a>(&'a u8); async fn f(s: S) {} fn main() { }
//# lt-x-e0262-for-where
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} fn b<T>(t: T) where for<'static> T: Tr<'static> {} fn main() { } //~ E0262
//# lt-x-e0262-for-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} fn b<T: for<'static> Tr<'static>>(t: T) {} fn main() { } //~ E0262
//# lt-x-e0262-for-fnptr
// rf: bodies
// rf: lines
#![allow(warnings)]
fn b(f: for<'static> fn(&'static u8)) {} fn main() { } //~ E0262
//# lt-x-e0262-for-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} fn b(f: &dyn for<'static> Tr<'static>) {} fn main() { } //~ E0262
//# lt-x-e0262-for-let
// rf: bodies
// rf: lines
#![allow(warnings)]
fn main() { let f: Option<for<'static> fn(&'static u8)> = None; } //~ E0262
//# fault-rf-lifetime-params-e0262-for
// rf: bodies
// rf: lines
// rf: fault rf-lifetime-params
#![allow(warnings)]
fn b(f: for<'static> fn(&'static u8)) {} fn main() { }
//# lt-ok-for-binders
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} fn b<T>(t: T, f: for<'a> fn(&'a u8), g: &dyn for<'a> Tr<'a>) where for<'a> T: Tr<'a> {} fn c<T: for<'a> Tr<'a>>(t: T) {} fn main() { let f: Option<for<'a> fn(&'a u8)> = None; }
//# lt-x-e0106-assoc-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait As { type A; } impl As for u8 { type A = Box<dyn Tr>; } fn main() { } //~ E0106
//# lt-x-e0106-alias-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} type A = Box<dyn Tr>; fn main() { } //~ E0106
//# lt-x-e0106-field-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} struct S { x: Box<dyn Tr> } fn main() { } //~ E0106
//# lt-x-e0106-ret-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} fn g() -> Box<dyn Tr> { loop {} } fn main() { } //~ E0106
//# lt-x-e0726-async-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} async fn f(x: Box<dyn Tr>) {} fn main() { } //~ E0726
//# lt-x-e0726-async-impl
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} async fn f(x: impl Tr) {} fn main() { } //~ E0726
//# fault-rf-unnamed-e0106-alias-dyn
// rf: bodies
// rf: lines
// rf: fault rf-unnamed
#![allow(warnings)]
trait Tr<'a> {} type A = Box<dyn Tr>; fn main() { }
//# fault-rf-header-lifetimes-async-dyn
// rf: lines
// rf: fault rf-header-lifetimes
#![allow(warnings)]
trait Tr<'a> {} async fn f(x: Box<dyn Tr>) {} fn main() { }
//# lt-ok-dyn-named
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} trait As { type A; type B; } impl As for u8 { type A = Box<dyn for<'b> Tr<'b>>; type B = Box<dyn U + 'static>; } struct S<'a> { x: Box<dyn Tr<'a>>, y: Box<dyn U> } type T<'a> = Box<dyn Tr<'a> + 'a>; fn main() { }
//# lt-ok-dyn-elided
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} fn f(x: Box<dyn Tr>) {} fn g(x: &u8) -> Box<dyn Tr> { loop {} } fn main() { }
//# lt-ok-async-dyn-written
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} async fn f(x: Box<dyn Tr<'_>>, y: impl Tr<'_>, z: &dyn for<'b> Tr<'b>) {} trait T { async fn g(x: Box<dyn Tr>); } fn main() { }
//# lt-x-e0106-assoc-arg-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} trait V { type A; } struct X<T>(T); impl V for u8 { type A = X<Box<dyn Tr>>; } fn main() { } //~ E0106
//# lt-ok-fnptr-alias-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} type F = fn(Box<dyn Tr>); type G = fn(&u8) -> Box<dyn Tr>; fn main() { }
//# lt-ok-fn-arg-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn f(x: Box<dyn Fn(Box<dyn Tr>)>) {} fn main() { }
//# lt-ok-fnptr-field-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} struct S(fn(&dyn Tr)); fn main() { }
//# lt-ok-const-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} const C: Option<&dyn Tr> = None; static D: Option<&'static (dyn Tr + Sync)> = None; fn main() { }
//# lt-x-e0726-impl-self-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} impl U for Box<dyn Tr> {} fn main() { } //~ E0726
//# lt-x-e0726-impl-arg-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} struct W<T>(T); impl W<Box<dyn Tr>> {} fn main() { } //~ E0726
//# lt-x-e0106-where-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn f() where Box<dyn Tr>: U {} fn main() { } //~ E0106
//# lt-ok-let-dyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn g() { let x: Option<Box<dyn Tr>> = None; } fn main() { }
//# lt-x-e0106-ret-impl
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn f() -> impl Tr { struct Q; impl Tr<'_> for Q {} Q } fn main() { } //~ E0106
//# lt-x-e0106-supertrait
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} trait Z: Tr {} fn main() { } //~ E0106
//# lt-x-e0106-param-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn f<T: Tr>(t: T) {} fn main() { } //~ E0106
//# lt-x-e0106-assoc-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} trait Y { type B: Tr; } fn main() { } //~ E0106
//# lt-x-e0658-impl-arg
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn f(y: impl Tr) {} fn main() { } //~ E0658
//# fault-rf-bound-lifetimes-param
// rf: bodies
// rf: lines
// rf: fault rf-bound-lifetimes
#![allow(warnings)]
trait Tr<'a> {} fn f<T: Tr>(t: T) {} fn main() { }
//# fault-rf-bound-lifetimes-e0658
// rf: bodies
// rf: lines
// rf: fault rf-bound-lifetimes
#![allow(warnings)]
trait Tr<'a> {} fn f(y: impl Tr) {} fn main() { }
//# fault-rf-header-lifetimes-impl-dyn
// rf: bodies
// rf: lines
// rf: fault rf-header-lifetimes
#![allow(warnings)]
trait Tr<'a> {} trait U {} impl U for Box<dyn Tr> {} fn main() { }
//# fault-rf-unnamed-ret-impl
// rf: bodies
// rf: lines
// rf: fault rf-unnamed
#![allow(warnings)]
trait Tr<'a> {} fn f() -> impl Tr { struct Q; impl Tr<'_> for Q {} Q } fn main() { }
//# lt-ok-ret-impl-lent
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} struct Q; impl<'a> Tr<'a> for Q {} fn f(x: &u8) -> impl Tr { Q } fn main() { }
//# lt-x-e0106-struct-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} struct S<T: Tr>(T); fn main() { } //~ E0106
//# lt-x-e0106-impl-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} impl<T: Tr> U for T {} fn main() { } //~ E0106
//# lt-x-e0106-trait-param-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} trait Z<T: Tr> {} fn main() { } //~ E0106
//# lt-x-e0106-trait-where-self
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} trait Z where Self: Tr {} fn main() { } //~ E0106
//# lt-x-e0658-impl-arg-bodiless
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} trait Z { fn f(y: impl Tr); } fn main() { } //~ E0658
//# lt-ok-bounds-written-b
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn f<'b, T: Tr<'b>>(t: T) where Box<dyn Tr<'b>>: U {} fn g(x: impl Fn(&u8), y: impl Tr<'static>) {} trait Z: for<'a> Tr<'a> {} trait Y { type B: Tr<'static>; } fn main() { }
//# lt-ok-bounds-written-for
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn f<T: for<'a> Tr<'a>>(t: T) {} fn main() { }
//# lt-x-e0106-fn-sugar-object
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn g(h: &dyn Fn(&dyn Tr) -> &u8) {} fn main() { } //~ E0106
//# lt-x-e0106-fnptr-object
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn g(h: fn(&dyn Tr) -> &u8) {} fn main() { } //~ E0106
//# lt-x-e0106-fn-sugar-two
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn g(h: &dyn Fn(&u8, &u8) -> &u8) {} fn main() { } //~ E0106
//# lt-x-e0106-fnptr-two
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn g(h: fn(&u8, &u8) -> &u8) {} fn main() { } //~ E0106
//# lt-ok-fn-sugar-object-one
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn g(h: &dyn Fn(Box<dyn Tr>) -> &u8, k: fn(Box<dyn Tr>) -> &u8) {} fn main() { }
//# lt-ok-bounds-written-items
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} struct S<T: Tr<'static>>(T); impl<'b, T: Tr<'b>> U for T {} trait Z<T: for<'a> Tr<'a>> {} trait Y where Self: Tr<'static> {} fn main() { }
//# lt-ok-binder-elision
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> {} trait U {} struct S<'a>(&'a u8); type T = fn(&mut Vec<u8>) -> &u8; fn g(a: &dyn Fn(&u8) -> &u8, b: fn(&u8, u32) -> &u8, c: Box<dyn for<'a> Fn(&'a u8, &u8) -> &'a u8>, d: fn() -> u8, e: fn(&u8, &u8), f: fn(S) -> u8, h: fn(&str) -> &str, k: fn(S) -> &u8) {} fn h<F: Fn(&u8) -> &u8>(f: F) {} fn main() { }
//# fault-rf-binder-elision
// rf: bodies
// rf: lines
// rf: fault rf-binder-elision
#![allow(warnings)]
trait Tr<'a> {} trait U {} fn g(h: fn(&u8, &u8) -> &u8) {} fn main() { }
//# fault-rf-bound-lifetimes-struct
// rf: bodies
// rf: lines
// rf: fault rf-bound-lifetimes
#![allow(warnings)]
trait Tr<'a> {} trait U {} struct S<T: Tr>(T); fn main() { }
//# a29f-q-alias
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
type A<T: Tr> = T; //~ E0106
//# a29f-q-assocarg
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T: Iterator<Item = Foo>>(t: T) {} //~ E0106
//# a29f-q-assocobj
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T: Iterator<Item = Box<dyn Tr>>>(t: T) {} //~ E0106
//# a29f-q-assoctype
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
impl Hh for u8 { type A = Box<dyn Tr>; } trait Hh { type A: ?Sized; } //~ E0106
//# a29f-q-both
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T: Tr>(t: T, x: impl Tr) {} //~ E0106 E0658
//# a29f-q-closurebody
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a() { fn b<T: Tr>(t: T) {} let c = |x: Box<dyn Tr>| x; } //~ E0106
//# a29f-q-constparam
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a(x: &impl Tr, y: &u8) {} //~ E0658
//# a29f-q-enum
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
enum E<T: Tq<u8>> { A(T) } //~ E0106
//# a29f-q-gat
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
trait X { type A<T: Tr>; } //~ E0106
//# a29f-q-gatwhere
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
trait X { type A<T> where T: Tr; } //~ E0106
//# a29f-q-impl
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
impl<T: Tr> No for T {} //~ E0106
//# a29f-q-implanon
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a(x: impl Tr<'_>) {} //~ E0658
//# a29f-q-implbox
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a(x: Box<dyn No>, y: Vec<impl Tr>) {} //~ E0658
//# a29f-q-impldyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
impl<T: Wa<dyn Tr>> No for T {} //~ E0106
//# a29f-q-implitem
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a(x: impl Iterator<Item = Foo>) {} //~ E0658
//# a29f-q-implmethod
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
struct Z; impl Z { fn m<T: Tr>(&self, t: T, x: Foo) {} } //~ E0106
//# a29f-q-implref
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a(x: impl Iterator<Item = &u8>) {} //~ E0658
//# a29f-q-implwhere
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
impl<T> No for T where T: Tr {} //~ E0106
//# a29f-q-implwheredyn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
impl<T> No for T where Box<dyn Tr>: Wa<T> {} //~ E0106
//# a29f-q-opaquebound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a(x: &u8) -> impl Iterator<Item = Foo> { None.into_iter() }
//# a29f-q-retsugar
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a() -> impl Fn(u8) -> Foo { panic!() } //~ E0106
//# a29f-q-right
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T: Fn(Box<dyn Tr>)>(t: T) {} fn b<T: Fn(&dyn Tr, Foo) -> u8>(t: T) {} fn c<T>(t: T) where T: Wa<fn(Box<dyn Tr>)>, for<'x> T: Tr<'x> {} fn d(x: impl Fn(Box<dyn Tr>)) {} fn e(x: impl Fn(&u8, u8) -> &u8) {}
trait S1<'a>: Tr<'a> { type A: Tr<'static>; type B<'x>: Tr<'x>; type C: Fn(Foo); } trait S2: for<'x> Tr<'x> {} fn f(x: impl for<'x> Tr<'x>, y: impl Tr<'static>, z: &dyn Tr, w: &impl No) {}
fn g<T: Wa<dyn No>>(t: T) {} fn h<T: Wa<dyn for<'x> Tr<'x>>>(t: T) {} struct G<'a, T: Tr<'a>>(&'a T); impl<'a, T: Tr<'a>> G<'a, T> { fn m(&self) {} } fn i(x: Vec<Box<dyn Fn(Foo) -> &u8>>) {}
async fn j(x: impl Tr<'_>) {} fn k(x: &u8) -> impl Fn(Box<dyn Tr>) { |x: Box<dyn Tr>| () }
trait Q { fn m(&self, x: &dyn Tr, y: Box<dyn Tr>) where Self: Sized; } fn l(x: Box<dyn Tr>) -> impl Tr { 1u8 } impl<'a> Tr<'a> for u8 {}
fn n(x: &mut dyn FnMut(Foo), y: impl Into<Option<fn(Foo)>>) {}
//# a29f-q-static
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
const F: fn(Box<dyn Tr>) -> &u8 = |x| &1;
//# a29f-q-struct
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
struct A<T: Tr>(T); //~ E0106
//# a29f-q-sugarfoo
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T: Fn(u8) -> Foo>(t: T) {} //~ E0106
//# a29f-q-sugarobj
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T: Fn(u8) -> Box<dyn Tr>>(t: T) {} //~ E0106
//# a29f-q-swhere
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
struct A<T>(T) where T: Tr; //~ E0106
//# a29f-q-traitparam
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
trait X<T: Tr> {} //~ E0106
//# a29f-q-traitwhere
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
trait X<T> where T: Tr {} //~ E0106
//# a29f-q-trdecl
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
trait X { fn e(x: impl Tr); } //~ E0658
//# a29f-q-trself
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
trait X { fn m(&self) where Self: Tr; } //~ E0106
//# a29f-q-two
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T: Tr, U: Tq<u8>>(t: T, u: U) {} //~ E0106 E0106
//# a29f-q-wherefn
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8);
fn main() {}
fn a<T>(t: T) where for<'x> &'x T: Tr {} //~ E0106
//# a29f-lt5
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { }
struct Foo<'a>(&'a u8); impl<'a> Tr<'a> for u8 {} impl<'a> Tq<'a, u8> for u8 {}
fn a(x: &dyn Tr) {}
fn b(x: Box<dyn Tr>) {}
fn c(x: &u8) -> Box<dyn Tr> { Box::new(1u8) }
fn d(x: &u8) -> Box<dyn Tq<u8>> { Box::new(1u8) }
fn f(x: &u8) -> impl Tr { 1u8 }
fn g(f: fn(&dyn Tr) -> u8, h: &dyn Fn(&dyn Tr) -> u8) {}
const C: Option<&dyn Tr> = None; static S: Option<&(dyn Tq<u8> + Sync)> = None;
struct St { f: fn(&dyn Tr), g: Box<dyn Fn(Box<dyn Tr>)>, h: Box<dyn for<'x> Tr<'x>>, i: Box<dyn Tr<'static>>, j: Box<dyn No> }
struct Sl<'a> { f: Box<dyn Tr<'a>>, g: &'a dyn No, h: Box<dyn Tq<'a, u8> + 'a> }
type A = Box<dyn for<'x> Tq<'x, u8>>; type B = fn(Box<dyn Tr>) -> u8;
impl St { fn m(&self) -> &dyn Tr { &1u8 } fn n(&self, o: &dyn Tr) -> Box<dyn Tr + '_> { Box::new(1u8) } }
trait Hs { type A; fn q(x: Box<dyn Tr>); fn r(&self) -> Box<dyn Tr>; }
impl Hs for u8 { type A = fn(Box<dyn Tr>); fn q(x: Box<dyn Tr>) {} fn r(&self) -> Box<dyn Tr> { Box::new(1u8) } }
fn h<T: for<'x> Tr<'x>>(t: T) where Box<T>: No { let z: Option<Box<dyn Tr>> = None; let w: &dyn Tr = &1u8; let c = |x: &dyn Tr| (); }
async fn i(x: Box<dyn Tr<'_>>, y: impl Tr<'_>, z: Box<dyn No>, w: &dyn Fn(Box<dyn Tr>)) {}
macro_rules! mk { ($n:ident, $t:ident) => { fn $n(x: &dyn $t, y: &u8) -> u8 { *y } } } mk!(mm, Tr);
fn main() {}
//# a29f-lt6
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} }
fn g(h: &dyn Fn(&dyn Tr) -> &u8) {} //~ E0106
fn k(h: fn(Box<dyn Tr>) -> &u8) {}
fn main() {}
//# a29f-q-gatbind
// rf: lines
#![allow(warnings)]
pub trait Parse { type Out<'s>; fn parse<'s>(&self, s: &'s str) -> Self::Out<'s>; }
pub fn count<P>(p: &P) -> usize where P: for<'s> Parse<Out<'s> = Vec<&'s str>> { p.parse("a b").len() }
trait P2 { type Out; } fn main() {}
//# a29f-q-gatbind2
// rf: bodies
// rf: lines
#![allow(warnings)]
pub trait Parse { type Out<'s>; fn parse<'s>(&self, s: &'s str) -> Self::Out<'s>; }
pub fn count<P>(p: &P) -> usize where P: for<'s> Parse<Out<'s> = Vec<&'s str>> { p.parse("a b").len() }
trait P2 { type Out; } fn main() {}
fn w<P: for<'s> P2<Out = &'s str>>(p: P) {} //~ E0582
//# lt-ok-elide-named-struct
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
struct A<'a>(fn(&'a u8) -> &u8);
//# lt-ok-elide-named-sugar
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a<'a>(g: &dyn Fn(Foo<'a>) -> &u8) {}
//# lt-ok-elide-static-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn b<T: Fn(&'static str) -> &str>(t: T) {}
//# lt-ok-elide-static-alias
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
type B = fn(&'static u8) -> &u8;
//# lt-ok-elide-for
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
type C = for<'x> fn(&'x u8, u8) -> &u8;
//# lt-ok-elide-object-named
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn c<'a>(h: Box<dyn Fn(Box<dyn Tr<'a>>) -> Foo>) {}
//# lt-ok-elide-two-same
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn c<'a>(i: impl Fn(Two<'a, 'a>) -> &u8) {}
//# lt-x-e0106-elide-named-mix
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a<'a>(f: fn(&'a u8, &u8) -> &u8) {} //~ E0106
//# lt-x-e0106-elide-static-mix
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a(f: fn(&'static u8, &u8) -> &u8) {} //~ E0106
//# lt-x-e0106-elide-object-bound
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a(g: fn(Box<dyn Tr + '_>) -> &u8) {} //~ E0106
//# lt-x-e0106-elide-object-static
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a(i: fn(&(dyn No + 'static)) -> &u8) {} //~ E0106
//# lt-x-e0106-elide-named-two-params
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a<'a>(f: fn(&'a u8, &'a u8) -> &u8) {} //~ E0106
//# lt-x-e0658-impl-bound-anon
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn c(w: impl No + '_) {} //~ E0658
//# lt-x-e0106-elide-self
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
struct S<'a>(&'a u8); impl<'a> S<'a> { fn a(&self, f: fn(Self) -> &u8) {} } //~ E0106
//# lt-ok-elide-self-ref
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
struct S<'a>(&'a u8); impl<'a> S<'a> { fn a(&self, g: fn(&Self) -> &u8) {} } struct P; impl P { fn b(f: fn(&Self) -> &u8) {} }
//# a29f3-r-alias
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
type A = fn(Al) -> &u8; type B = fn(Ap, &u8) -> &u8; fn a(f: fn(Al) -> Foo, g: fn(Al<'_>) -> Al<'_>, h: &dyn Fn(Al) -> Al) {}
//# a29f3-r-generic
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a<T, F: Fn(&T) -> &T>(f: F) {} fn b<T: Copy>(f: fn(Gl<T>) -> &T, g: impl Fn(&G<T>) -> Option<&T>, h: fn(G<&T>) -> &T, i: fn(&[T; 3]) -> &[T], j: fn((&T, u8)) -> &T, k: fn(*const T, &T) -> &T) {} fn c(f: fn(std::slice::Iter<u8>) -> &u8, g: fn(std::str::Chars<'_>) -> &str, h: fn(&std::cell::Ref<u8>), i: fn(std::borrow::Cow<str>) -> &str) {} fn d<I: Iterator>(f: impl Fn(&I::Item) -> &u8) where for<'x> I: Tr<'x> {}
fn e<T>(f: T) where T: Fn(&str) -> &str, T: Wa<fn(&u8) -> &u8> {} struct F<T: Fn(&str) -> &str>(T); impl<T: Fn(&str) -> &str> F<T> { fn m(&self) -> &dyn Fn(&str) -> &str { &self.0 } } const K: fn(&u8) -> &u8 = |x| x; static L: &[fn(&str) -> &str] = &[];
//# a29f3-r-impl
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
const fn a<'a>(x: &'a u8) {} async fn b(x: impl Tr<'_>, y: impl Iterator<Item = &u8>, z: impl Fn(&u8) -> &u8) {} fn c(x: impl Fn(&u8), y: impl for<'x> Fn(&'x u8) -> &'x u8, z: &impl No, w: impl No + '_, v: impl Into<Option<fn(&u8) -> &u8>>) {} fn d(x: impl Iterator<Item = &'static u8>, y: impl Iterator<Item = Box<dyn Fn(&u8) -> Foo>>) {} fn e<'a>(x: impl Tr<'a>, y: impl Wa<Foo<'a>>, z: impl Wa<dyn No>) {} const fn f(x: &(impl No + ?Sized)) {} extern "C" fn g(x: &impl No) {} //~ E0658
//# a29f3-r-named
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
struct A<'a>(fn(&'a u8) -> &u8); fn a<'a>(f: fn(&'a u8, &'a u8) -> &u8, g: &dyn Fn(Foo<'a>) -> &u8) {} fn b<T: Fn(&'static str) -> &str>(t: T) {} type B = fn(&'static u8) -> &u8; type C = for<'x> fn(&'x u8, u8) -> &u8; fn c<'a>(h: Box<dyn Fn(Box<dyn Tr<'a>>) -> Foo>, i: impl Fn(Two<'a, 'a>) -> &u8) {} //~ E0106
//# a29f3-r-objects
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a(f: fn(Box<dyn Tr>) -> &u8, g: fn(Box<dyn Tr + '_>) -> &u8, h: &dyn Fn(&dyn No) -> &u8, i: fn(&(dyn No + 'static)) -> &u8) {} type A = fn(&dyn Fn(&u8) -> &u8) -> &u8; type B = fn(&fn(&u8, u8) -> &u8, u8) -> &u8; type C = Box<dyn Fn(&dyn Fn(Foo, Foo)) -> &u8>; //~ E0106 E0106
//# a29f3-r-self
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
struct S<'a>(&'a u8); impl<'a> S<'a> { fn a(&self, f: fn(Self) -> &u8, g: fn(&Self) -> &u8) {} fn b(f: &dyn Fn(&Self) -> &u8) -> Self { panic!() } } struct P; impl P { fn a(f: fn(&Self) -> &u8, g: impl Fn(&mut Self) -> &Self) {} } trait X { type I; fn a(f: fn(&Self) -> &Self::I) where Self: Sized; fn b(f: fn(&Self::I) -> &u8, g: &dyn Fn(<Self as X>::I, &u8) -> &u8); } //~ E0106
//# a29f3-w-alias2
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
type A = fn(Al, Al) -> &u8; //~ E0106
//# a29f3-w-foo2
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
type A = fn(Two) -> &u8; //~ E0106
//# a29f3-w-mix
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a<'a>(f: fn(&'a u8, &u8) -> &u8) {} //~ E0106
//# a29f3-w-named2
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a<'a, 'b>(f: fn(&'a u8, &'b u8) -> &u8) {} //~ E0106
//# a29f3-w-none
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
type A = fn(u8) -> &u8; //~ E0106
//# a29f3-w-static2
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
fn a(f: fn(&'static u8, &u8) -> &u8) {} //~ E0106
//# a29f3-w-two
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Tr<'a> { fn t(&self) {} } trait Tq<'a, T> {} trait No { } trait Wa<T: ?Sized> {} struct Foo<'a>(&'a u8); struct Two<'a, 'b>(&'a u8, &'b u8); type Al<'a> = Foo<'a>; type Ap = u8; struct G<T>(T); struct Gl<'a, T>(&'a T);
fn main() {}
type A = fn(&u8, &u8) -> &u8; //~ E0106
