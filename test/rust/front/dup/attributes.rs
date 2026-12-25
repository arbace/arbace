//# attr-unknown
// rust-leads-1225: attributes nothing knows, an attribute before a macro's `$e`, no prelude under #![no_implicit_prelude], #[target_feature] (RFC 2396),
// a returned borrow with a trait object's lifetimes among the parameters'; rustc 1.99.1's answers of 2026-12-25
// rf: bodies
// rf: lines
#![allow(warnings)]
#[foo] fn a() {} //~ codeless
#[inlin] fn b() {} //~ codeless
struct S { #[bar] x: i32 } //~ codeless
fn c() { #[baz] let x = 1; } //~ codeless
fn d(x: i32) { match x { #[qux] 1 => {} _ => {} } } //~ codeless
fn e(#[quux] x: i32) {} //~ codeless
#[my::tool] fn f() {} //~ E0433
#[rustfmt::skip] fn g() {}
#[clippy::foo] fn h() {}
#[rustfmt::foo] fn i() {}
enum E { #[v] A } //~ codeless
trait T { #[ti] fn f(); } //~ codeless
#[derive(Clone)] #[serde(skip)] struct Q; //~ codeless
fn main() {}
//# attr-macro
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! u { ($e:expr) => { #[foo] $e; }; } //~ codeless
macro_rules! w { ($e:expr) => { #[my::tool] $e; #[rustfmt::skip] $e; #[allow(unused)] $e; }; } //~ E0433
fn c() { u!(1); }
fn e() { w!(1); }
fn main() {}
//# attr-expression
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! v { ($e:expr) => { let x = #[allow(unused)] $e; }; } //~ E0658
fn d() { v!(1); }
fn main() {}
//# attr-known
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::prelude::v1::test as mytest; use std::prelude::v1::derive as der;
#[der(Clone)] struct A; #[mytest] fn t() {}
#[derive(Default)] enum E { #[default] A, B } #[derive(Clone, Debug, PartialEq, Eq, Hash, PartialOrd, Ord, Copy)] #[non_exhaustive] #[must_use = "x"] struct S { #[doc(hidden)] x: i32 }
#[std::prelude::v1::derive(Clone)] struct B; #[test] fn u() {} #[rustfmt::skip] mod m { #![allow(unused)] #![allow(clippy::all)] /** d */ #[inline(always)] #[cold] #[track_caller] pub fn f() {} }
#[deprecated] #[doc = "x"] fn g(#[allow(unused)] x: i32, #[cfg(any())] #[foo] y: i32) { #[allow(unused)] let z = 1; #[expect(unused)] { 1; } match x { #[allow(unused)] 1 => {} #[cfg(any())] #[bar] 2 => {} _ => {} } }
#[cfg(any())] #[baz] fn h() {} #[cfg_attr(any(), qux)] fn i() {} #[cfg(test)] mod tests { #[test_only] fn x() {} }
#[repr(C)] union U { #[allow(unused)] a: i32 } #[link(name = "c")] unsafe extern "C" { #[link_name = "abs"] safe fn c_abs(x: i32) -> i32; } #[unsafe(no_mangle)] pub extern "C" fn k() {} #[macro_export] macro_rules! mm { () => {} } #[clippy::cognitive_complexity = "9"] fn l() {} #[miri::x] fn n() {} #[rust_analyzer::skip] fn o() {} #[diagnostic::on_unimplemented(message = "a")] trait T {}
fn p() { println!("{}", 1); assert_eq!(1, 1); let v = vec![1]; dbg!(1); thread_local!(static X: i32 = 1); let _ = matches!(1, 1); write!(String::new(), ""); } use std::fmt::Write as _;
fn main() {}
//# attr-fragment
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! a { ($e:expr) => { [#[cfg(any())] $e, 2] }; } fn a() -> i32 { let x: [i32; 1] = a!(1); x[0] }
macro_rules! b { ($e:expr) => { #[cfg(any())] $e; }; } fn b() { b!(return 1); }
macro_rules! c { ($s:stmt) => { #[cfg(any())] $s; }; } fn c() -> i32 { let q = 1; c!(let q = "a"); q }
macro_rules! d { ($e:expr) => { d2(#[cfg(any())] $e, 2) }; } fn d2(x: i32) {} fn d() { d!(1) }
macro_rules! e { ($b:block) => { #[cfg(any())] $b }; } fn e() { e!({ return 1; }); }
macro_rules! f { ($i:item) => { #[cfg(any())] $i }; } f!(fn f() -> i32 { "" }); fn f() {}
macro_rules! g { ($t:tt) => { #[cfg(any())] $t; }; } fn g() { g!({ return 1 }); }
macro_rules! h { ($m:ident, $l:literal) => { #[cfg(any())] $m!($l); #[cfg(any())] $l; }; } fn h() { h!(nomacro, 1); }
macro_rules! i { ($p:pat, $e:expr) => { match 1 { #[cfg(any())] $p => $e, _ => 0 } }; } fn i() -> i32 { i!(1, "s") }
macro_rules! j { ($e:expr) => { (#[cfg(any())] $e, 1,) }; } fn j() { let x: (i32,) = j!("a"); }
macro_rules! k { ($e:expr) => { vec![#[cfg(any())] $e, 2u8] }; } fn k() { let x: Vec<u8> = k!("a"); }
macro_rules! l { ($n:ident, $e:expr) => { L { #[cfg(any())] $n: $e, y: 1 } }; } struct L { y: i32 } fn l() -> L { l!(x, 2) }
fn main() {}
//# attr-fragment-statement
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! st { ($s:stmt) => { #[cfg(any())] $s; }; }
macro_rules! on { ($s:stmt) => { #[cfg(all())] $s; }; }
macro_rules! tail { ($s:stmt) => { { #[cfg(any())] $s; 3 } }; }
fn a() { st!(nope()); st!(return 1); st!(let _q = nope()); st!({ nope(); }); st!(nope!(1)); let mut n = ""; st!(n += 5); }
fn b() -> i32 { let mut n = 1; on!(n += 5); on!(let k = n); tail!(nope()) + k }
fn c() { st!(if nope() { 1 } else { 2 }); st!(struct S(Nope);); }
fn main() {}
//# attr-fragment-cfg
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! m { ($e:expr) => { #[cfg(any())] $e; }; }
macro_rules! k { ($($s:stmt)*) => { $(#[allow(unused)] $s;)* }; }
fn a() -> i32 { let mut n = 0; m!(n += 1); n }
fn b() { k!(let a = 1); }
fn g() -> i32 { let v = [#[cfg(any())] 1, 2]; let x: [i32; 1] = v; x[0] }
macro_rules! f { ($($e:expr),*) => { h2($(#[cfg(all())] $e),*, #[cfg(any())] 3) }; }
fn h2(a: i32, b: i32) -> i32 { a + b } fn h() -> i32 { f!(1, 2) }
macro_rules! t { ($($(#[$a:meta])* $n:ident = $v:literal;)*) => { $($(#[$a])* let $n = $v;)* }; }
fn i() -> i32 { let q = 1; { t!(#[cfg(any())] q = "a"; #[allow(unused)] r = 2;); q } }
macro_rules! arm { ($x:expr, $(#[$a:meta])* $p:pat => $r:expr) => { match $x { $(#[$a])* $p => $r, _ => 0 } }; }
fn j(x: i32) -> i32 { arm!(x, #[cfg(any())] 1 => "s") }
fn main() {}
//# no-prelude-types
// rf: bodies
// rf: lines
#![no_implicit_prelude]
#![allow(warnings)]
extern crate std;
fn a() { let x: Option<i32>; } //~ E0425
fn d(x: Vec<i32>) {} //~ E0425
mod m { fn e(x: Vec<i32>) {} } //~ E0425
fn main() {}
//# no-prelude-module
// rf: bodies
// rf: lines
#![allow(warnings)]
fn a() { println!("x"); let x: Option<i32> = None; }
mod m { #![no_implicit_prelude]
  fn b() { let x: Option<i32> = ::std::option::Option::None; } //~ E0425
  mod n { fn c() { let v: Vec<i32>; } } //~ E0425
  fn e() { ::std::println!("a"); }
  use ::std::vec::Vec as V; use super::o::*; fn g(x: V<u8>, y: Own) {}
}
mod o { pub struct Own; }
fn main() {}
//# no-prelude-values
// rf: bodies
// rf: lines
#![no_implicit_prelude]
#![allow(warnings)]
extern crate std;
fn a() { let x = None::<i32>; } //~ E0425
fn b() { drop(1); } //~ E0425
fn c() { let x = std::option::Option::Some(1); }
fn d() { std::mem::drop(1); let x: u8 = 1; let y = std::vec![1]; let z: &str = "a"; let w = [1, 2].len(); }
fn main() {}
//# target-feature
// rf: bodies
// rf: lines
#![allow(warnings)]
#[target_feature(enable = "avx2")] fn av() -> i32 { 1 }
#[target_feature(enable = "avx2")] unsafe fn uav() -> i32 { 1 }
#[target_feature(enable = "avx2,bmi1")] fn both() -> i32 { 1 }
#[target_feature(enable = "sse2")] fn base() -> i32 { 1 }
struct Sv; impl Sv { #[target_feature(enable = "avx2")] fn m(&self) -> i32 { 1 } #[target_feature(enable = "avx2")] fn s() -> i32 { 1 } }
fn a() -> i32 { av() } //~ E0133
fn b() -> i32 { unsafe { av() } }
fn c() -> i32 { base() } //~ E0133
#[target_feature(enable = "avx2")] fn d() -> i32 { av() }
#[target_feature(enable = "avx")] fn e() -> i32 { av() } //~ E0133
#[target_feature(enable = "avx2")] fn f() -> i32 { both() } //~ E0133
#[target_feature(enable = "avx2,bmi1")] fn g() -> i32 { both() }
fn h(s: &Sv) -> i32 { s.m() } //~ E0133
fn i() -> i32 { Sv::s() } //~ E0133
fn j() { let f: fn() -> i32 = av; } //~ E0308
fn k() { let f: unsafe fn() -> i32 = av; }
#[target_feature(enable = "avx2")] fn l() { let f: fn() -> i32 = av; }
#[target_feature(enable = "avx2")] fn m() -> i32 { let c = || av(); c() }
fn n() -> i32 { let c = || av(); c() } //~ E0133
#[target_feature(enable = "avx512f")] fn o() -> i32 { av() }
#[target_feature(enable = "avx2")] fn p() -> i32 { base() }
fn q() { std::mem::drop(av); }
fn r1<F: Fn() -> i32>(f: F) {}
fn s1() { r1(av); } //~ E0277
#[target_feature(enable = "avx2")] fn t() -> i32 { uav() } //~ E0133
fn main() {}
//# object-lends
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Ga<'a, T> { fn g(&self) -> &'a str; } trait P {} type Al<'a> = Box<dyn Ga<'a, u8>>;
fn b(x: Box<dyn Ga<'_, i32> + '_>) -> &str { x.g() } //~ E0106
fn c(x: &dyn Ga<'_, i32>) -> &str { x.g() } //~ E0106
fn d(x: Box<dyn Ga<'_, i32>>) -> &str { x.g() }
fn e(x: &dyn P) -> &str { "" }
fn f(x: &(dyn P + '_)) -> &str { "" } //~ E0106
fn g<'a>(x: &dyn Ga<'a, i32>) -> &str { "" } //~ E0106
fn h<'a>(x: &'a dyn Ga<'a, i32>) -> &str { "" }
fn i(x: Box<dyn P + '_>, y: &u8) -> &str { "" } //~ E0106
fn j(x: Box<dyn Fn(&u8) -> &u8>) -> &str { "" } //~ E0106
fn k(x: &dyn Fn(&u8) -> &u8) -> &str { "" }
fn l(x: &dyn for<'x> Ga<'x, u8>) -> &str { "" }
fn m(x: Box<dyn Ga<'static, u8>>) -> &str { "" }
fn n(x: Box<dyn Ga<'static, u8> + '_>) -> &str { "" } //~ E0106
fn o(x: &dyn Ga<'static, &u8>) -> &str { "" } //~ E0106
fn p(x: Al<'_>) -> &str { "" }
fn main() {}
//# object-lends-right
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Ga<'a, T> { fn g(&self) -> &'a str; } trait P {} trait Q { type O; }
fn a<'a>(x: Box<dyn Ga<'a, &'a u8> + 'a>) -> &str { x.g() }
fn b(x: Box<dyn for<'x> Ga<'x, &'x u8> + '_>) -> &str { "" }
fn c<'a>(x: &'a (dyn P + 'a)) -> &str { "" }
fn d(x: Box<dyn Fn(&u8) -> &u8>, y: &u8) -> &u8 { y }
fn e(x: Box<dyn P + '_>) -> &str { "" }
fn f(x: Box<dyn Q<O = &u8>>) -> &str { "" }
fn g(x: Box<dyn Ga<'_, fn(&u8) -> &u8>>) -> &str { "" }
fn h(x: Box<dyn P + 'static>) -> &str { "" }
fn i(x: &'static u8) -> &u8 { x }
struct S; impl S { fn j(&self, x: &(dyn P + '_)) -> &str { "" } }
fn k<'a>(x: &'a dyn Ga<'a, Box<dyn P + 'a>>) -> &str { "" }
fn main() {}
//# fault-attr-any
// rf: fault rf-attr-any
// rf: bodies
// rf: lines
#![allow(warnings)]
#[foo] fn a() {}
fn main() {}
//# fault-frag-attrs
// rf: fault rf-frag-attrs
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! d { ($e:expr) => { d2(#[cfg(any())] $e, 2) }; } fn d2(x: i32) {} fn d() { d!(1) } //~ E0061
fn main() {}
//# fault-frag-statement
// rf: fault rf-frag-attrs
// rf: bodies
// rf: lines
#![allow(warnings)]
macro_rules! st { ($s:stmt) => { #[cfg(any())] $s; }; }
fn a() { st!(nope()); } //~ E0425
fn main() {}
//# fault-implicit-prelude
// rf: fault rf-implicit-prelude
// rf: bodies
// rf: lines
#![allow(warnings)]
mod m { #![no_implicit_prelude] fn b(x: Option<i32>) {} }
fn main() {}
//# fault-target-feature
// rf: fault rf-target-feature
// rf: bodies
// rf: lines
#![allow(warnings)]
#[target_feature(enable = "avx2")] fn av() -> i32 { 1 }
fn a() -> i32 { av() }
fn j() { let f: fn() -> i32 = av; }
fn r<F: Fn() -> i32>(f: F) {} fn s() { r(av); }
fn main() {}
//# fault-object-lends
// rf: fault rf-object-lends
// rf: bodies
// rf: lines
#![allow(warnings)]
trait P {} fn f(x: &(dyn P + '_)) -> &str { "" }
fn main() {}
