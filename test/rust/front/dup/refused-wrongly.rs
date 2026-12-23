// rust-refuse-1223's cure: programs the branch's first form refused, or took with another's item, a cause a few rows; rustc 1.99.1's answers
//# y01_struct_field_def
mod a { pub fn len() {} } mod b { pub fn len() {} } use a::*; use b::*; fn main() { let _ = <[u8]>::len(&[1]); }
//# y05_qself_type
mod a { pub struct Item; } mod b { pub struct Item; } use a::*; use b::*; fn f<T: Iterator>(t: T) -> <T as Iterator>::Item { loop {} } fn g<T: Iterator>(t: T) -> <T>::Item { loop {} } fn main() { }
//# y07_in_pat
mod a { pub const MAX: u8 = 1; } mod b { pub const MAX: u8 = 1; } use a::*; use b::*; fn main() { match 1 { <u8>::MAX => {} _ => {} } }
//# q01_qself_trait
mod a { pub trait T { fn f() {} } } mod b { pub trait T { fn f() {} } } use a::*; use b::*; impl a::T for u8 {} fn main() { <u8 as T>::f(); } //~ E0659
//# std_hash_map
mod qa { macro_rules! hash_map { ($($t:tt)*) => { } } pub(crate) use hash_map; } use qa::*; hash_map! {}
fn main() { }
//# std_derive
mod qa { macro_rules! derive { ($($t:tt)*) => { } } pub(crate) use derive; } use qa::*; derive! {}
fn main() { }
//# j1_chain_consts
mod a { pub use crate::m1::{A, B}; } use a::{A, B}; mod m1 { pub use crate::m2::{A, B}; } mod m2 { pub use crate::m3::{A, B}; } mod m3 { pub use crate::m4::{A, B}; } mod m4 { pub const A: u8 = 1; pub const B: u8 = 2; } fn main() { match 1 { A | B => {} _ => {} } }
//# j5_chain_trait_oneglob5
mod a { pub trait T { fn x(&self); } } mod m1 { pub use crate::m2::T; } mod m2 { pub use crate::m3::T; } mod m3 { pub use crate::m4::T; } mod m4 { pub use crate::m5::T; } mod m5 { pub trait T { fn y(&self); } } use a::*; use m1::T; impl T for u8 { fn y(&self) {} } fn main() { }
//# g18_chain_glob_prelude_use
mod a { pub mod core { pub fn f() {} } } use a::*; use m1::core; mod m1 { pub use crate::m2::core; } mod m2 { pub use crate::m3::core; } mod m3 { pub use crate::m4::core; } mod m4 { pub mod core { pub fn f() {} } } use core::f; fn main() { f(); }
//# di_rev_8_first
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; use m1::f; mod m8 { pub fn f() {} } mod m7 { pub use crate::m8::f; } mod m6 { pub use crate::m7::f; } mod m5 { pub use crate::m6::f; } mod m4 { pub use crate::m5::f; } mod m3 { pub use crate::m4::f; } mod m2 { pub use crate::m3::f; } mod m1 { pub use crate::m2::f; } fn main() { f(); }
//# m11_ns_split
mod a { pub struct T; pub fn v() {} } mod b { pub type T = u8; pub fn T() -> u8 { 1 } } mod c { pub use crate::a::v; pub use crate::b::*; } use c::T; fn main() { let x: T = T(); let _ = x; c::v(); }
//# w01_chain_static
use std::cell::Cell; mod z { pub type T = crate::Cell<u8>; } use z::*; use m1::T; mod m1 { pub use crate::z::*; pub use crate::m2::T; } mod m2 { pub use crate::z::*; pub use crate::m3::T; } mod m3 { pub use crate::z::*; pub use crate::m4::T; } mod m4 { pub use crate::m5::T; } mod m5 { pub type T = u8; } static S: T = 1; fn main() { }
//# w02_chain_static_not
mod z { pub type T = u8; } mod y { pub type T = u16; } mod m5 { pub type T = *const u8; } mod m4 { pub use crate::m5::T; } mod m3 { pub use crate::m4::T; } mod m2 { pub use crate::m3::T; } mod m1 { pub use crate::m2::T; } use m1::T; use z::*; use y::*; static S: T = std::ptr::null(); fn main() { } //~ E0277
//# w03_circle_static
mod z { pub type T = *const u8; } mod a { pub use crate::b::T; } mod b { pub use crate::c::T; } mod c { pub use crate::a::T; pub use crate::z::*; } use a::T; static S: T = std::ptr::null(); fn main() { } //~ E0277
//# w04_block_chain
fn main() { use n::*; use m::T; mod n { pub type T = std::cell::Cell<u8>; } mod m { pub use self::m1::T; mod m1 { pub use super::m2::T; } mod m2 { pub use super::m3::T; } mod m3 { pub use super::m4::T; } mod m4 { pub type T = u8; } } static S: T = 1; }
//# w05_path_fragment
macro_rules! u { ($p:path) => { use $p; } } mod a { pub fn f() {} pub fn g() {} } u!(a::f); fn main() { f(); }
//# n12_two_macro_mods
macro_rules! w { ($n:ident, $($t:tt)*) => { mod $n { $($t)* } } } mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::*; use b::*; w! { i1, use crate::b::m; pub fn f() { m!(); } } w! { i2, use crate::b::m; mod z { use crate::a::*; pub fn f() { m!(); } } pub fn f() { m!(); z::f() } } fn main() { i1::f(); i2::f(); }
//# n14_wrap_std_macro
macro_rules! w { ($n:ident { $($t:tt)* }) => { pub mod $n { $($t)* } } } mod a { macro_rules! println { ($($t:tt)*) => { 1 } } pub(crate) use println; } use a::*; w! { i1 { pub fn f() { println!("x"); } } } fn main() { i1::f(); }
//# g20_params_nobody
mod a { pub const N: usize = 1; } mod b { pub const N: usize = 1; } use a::*; use b::*; trait T { fn f(N: usize); } fn main() { }
//# p36_hrtb_static
trait Tr<'a> {} impl Tr<'static> for u8 {} struct S<T>(T); impl<T> S<T> where for<'a> T: Tr<'a> { fn f() {} } impl S<u8> { fn f() {} } fn main() { }
//# p01_neg_local
#![feature(negative_impls)]
trait Tr {} struct N; impl !Tr for N {} struct S<T>(T); impl<T: Tr> S<T> { fn f() {} } impl S<N> { fn f() {} } fn main() { }
//# m5_neg_clone
#![feature(negative_impls)]
struct N; impl !Clone for N {} struct S<T>(T); impl<T: Clone> S<T> { fn f() {} } impl S<N> { fn f() {} } fn main() { }
//# t16_user_auto
#![feature(auto_traits, negative_impls)]
auto trait M {} struct N(*const u8); struct W<T>(T); unsafe impl<T: M> Sync for W<T> {} static S: W<N> = W(N(std::ptr::null())); fn main() { }
//# t37_supertrait_alias
#![feature(trait_alias)]
trait A = Send + Sync; trait T: A {} static S: Option<&dyn T> = None; fn main() { }
//# w16_leaves_then_a_pointer
struct A0(u8);struct A1(A0, A0);struct A2(A1, A1);struct A3(A2, A2);struct A4(A3, A3);struct A5(A4, A4);struct A6(A5, A5);struct A7(A6, A6);struct A8(A7, A7);struct A9(A8, A8);struct A10(A9, A9);struct A11(A10, A10);struct A12(A11, A11);struct A13(A12, A12);struct A14(A13, A13);struct A15(A14, A14);struct A16(A15, A15);struct P(A16, *const u8); static S0: Option<A16> = None; static S1: Option<P> = None; fn main() { } //~ E0277
