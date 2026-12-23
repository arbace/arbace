// b54 (rust-traits-1223; rustc's output): the traits in scope of a call, each row the fn that runs, by its number: imported, `as _`, by a
// glob, a block's, renamed, re-exported, shadowed; a bound's and a trait object's in no scope; inherent first at each step, a private one
// none; the enclosing impl's trait; macros'; two globs' traits of one name, the first's
// expect: ready
// expect: prints 1 2 2 2 2 1|306 1 2 1 1|306 12 2|2 3 24 6 5|77 2 20 21 23|23 24 25 25|1 2|
#![no_std]
#![no_main]
#![feature(decl_macro)]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
mod a { pub trait T { fn m(&self) -> i32 { 1 } fn f() -> i32 { 101 } const C: i32; } impl T for u8 { const C: i32 = 201; } impl<'a> T for &'a u16 { const C: i32 = 201; } impl T for i64 { const C: i32 = 201; } impl T for u32 { const C: i32 = 201; } }
mod b { pub trait T { fn m(&self) -> i32 { 2 } fn f() -> i32 { 102 } const C: i32; } impl T for u8 { const C: i32 = 202; } impl T for u16 { const C: i32 = 202; } impl T for i64 { const C: i32 = 202; } impl T for u32 { const C: i32 = 202; } }
mod r1 { use super::a::T; pub fn f() -> i32 { 5u8.m() } }
mod r2 { use super::b::T; pub fn f() -> i32 { 5u8.m() } }
mod r3 { use super::b::T as _; pub fn f() -> i32 { 5u8.m() } }
mod r4 { use super::b::*; pub fn f() -> i32 { 5u8.m() } }
mod r5 { pub fn f() -> i32 { use super::b::T; 5u8.m() } pub fn g() -> i32 { let x = { use super::a::T; 5u8.m() }; x } }
mod r6 { use super::b::T as Q; pub fn f() -> i32 { 5u8.m() + <u8>::f() + u8::C } }
mod r7 { mod p { pub use super::super::b::T as _; pub use super::super::a::*; } use p::*; use super::a::T as Z; pub fn g() -> i32 { super::r1::f() } }
mod r8 { mod p { pub use super::super::b::T as _; } use p::*; pub fn f() -> i32 { 5u8.m() } }
mod r9 { mod p { use super::super::b::T as _; pub use super::super::a::T; } use p::*; pub fn f() -> i32 { 5u8.m() } }
// a glob's name shadowed by the module's own of another kind
mod r10 { use super::b::*; use super::a::T as K; struct T; pub fn f() -> i32 { 5u8.m() } }
// a type parameter's bound and a trait object's own trait need none in scope; the parameter's bound before the scope's
mod r11 { pub fn f<X: super::b::T>(x: X) -> i32 { x.m() + X::f() + X::C } pub fn g(x: &dyn super::r12::D) -> i32 { x.d() } }
pub mod r12 { pub trait D { fn d(&self) -> i32 { 12 } } impl D for u8 {} }
mod r13 { use super::a::T; pub fn f<X: super::b::T>(x: X) -> i32 { x.m() } }
// by value, then &: &u16 has a::T by & of &u16, u16 has b::T by & at the first step
mod r14 { use super::a::T as A; use super::b::T as B; pub fn f() -> i32 { 5u16.m() } }
// inherent first at each step; a private one of another module is none
mod s { pub struct S; pub struct P; impl S { pub fn m(&self) -> i32 { 3 } } impl P { fn m(&self) -> i32 { 4 } pub fn own(&self) -> i32 { self.m() } fn n(&self) -> i32 { 4 } } impl super::a::T for S { const C: i32 = 0; } impl super::b::T for P { const C: i32 = 0; } }
mod r15 { use super::a::T; use super::s::S; pub fn f() -> i32 { S.m() } }
mod r16 { use super::b::T; use super::s::P; pub fn f() -> i32 { P.m() * 10 + P.own() } }
// by value of a trait before an inherent by reference
mod v { pub trait V { fn m(self) -> i32; } pub struct S; impl S { pub fn m(&self) -> i32 { 5 } } impl V for S { fn m(self) -> i32 { 6 } } }
mod r17 { use super::v::V; pub fn f() -> i32 { super::v::S.m() } pub fn g() -> i32 { (&super::v::S).m() } }
// the enclosing impl's own trait is in scope in it
mod t { pub trait I { fn i(&self) -> i32 { 7 } fn j(&self) -> i32; } }
struct J; impl t::I for J { fn j(&self) -> i32 { self.i() + 5u8.j() } } impl t::I for u8 { fn j(&self) -> i32 { 70 } }
// a macro's text: macro_rules! where it is called, a `macro` item's too when its names tell
macro_rules! call { ($e:expr) => { $e.m() } }
mod r19 { use super::b::T; pub fn f() -> i32 { call!(5u8) } }
// a trait a macro makes, in the module that calls it
macro_rules! mk { ($n:ident, $v:expr) => { pub trait $n { fn k(&self) -> i32 { $v } } impl $n for u8 {} } }
mod r20 { mk!(K, 20); pub fn f() -> i32 { 5u8.k() } } mod r21 { mk!(K, 21); pub fn f() -> i32 { 5u8.k() } }
// a trait of a block, and the module's of the same name behind it
mod r22 { use super::a::T; pub fn f() -> i32 { trait T { fn m(&self) -> i32 { 22 } } impl T for u64 {} 5u64.m() + 5u8.m() } }
// std's prelude beside the crate's
mod r23 { pub trait Mine { fn clone(&self) -> i32 { 23 } } pub struct N; impl Mine for N {} pub fn f() -> i32 { N.clone() } }
mod r24 { pub trait W { fn write_str(&mut self, _: &str) -> i32 { 24 } } impl W for u8 {} pub fn f() -> i32 { 5u8.write_str("") } }
// a supertrait's method on a bound
mod u { pub trait A { fn sa(&self) -> i32 { 25 } } pub trait B: A {} impl A for u8 {} impl B for u8 {} }
mod r25 { pub fn f<X: super::u::B>(x: X) -> i32 { x.sa() } pub fn g(x: &dyn super::u::B) -> i32 { x.sa() } }
// two of one trait name, the first glob's
mod r26 { use super::a::*; use super::b::*; pub fn f() -> i32 { 5u8.m() } } mod r27 { use super::b::*; use super::a::*; pub fn f() -> i32 { 5u8.m() } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    use t::I;
    printf(c"%d %d %d %d %d %d\n".as_ptr() as *mut i8, r1::f(), r2::f(), r3::f(), r4::f(), r5::f(), r5::g());
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, r6::f(), r7::g(), r8::f(), r9::f(), r10::f());
    printf(c"%d %d %d\n".as_ptr() as *mut i8, r11::f(5u8), r11::g(&5u8), r13::f(5u8));
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, r14::f(), r15::f(), r16::f(), r17::f(), r17::g());
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, J.j(), r19::f(), r20::f(), r21::f(), r22::f());
    printf(c"%d %d %d %d\n".as_ptr() as *mut i8, r23::f(), r24::f(), r25::f(5u8), r25::g(&5u8));
    printf(c"%d %d\n".as_ptr() as *mut i8, r26::f(), r27::f());
    0
}
