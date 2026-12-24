// rust-dup-1222: small programs with a name given twice, each from its `//# NAME` line on, a crate of its own
//# a05_import_private_reexport
mod c { pub struct T { pub a: u8 } } mod a { use super::c::T; pub fn T() -> u8 { let _ = T { a: 1 }; 1 } } use a::T; struct T; fn main() { } //~ E0255
//# a49_use_single_seg_rename
mod f { } fn f() {} mod c { pub fn f() -> u8 { 1 } use self::f as g; struct g; fn h() { g(); } } fn main() { f(); } //~ E0255
//# a68_pub_use_macro_rules
macro_rules! inner { () => { 3 } } pub(crate) use inner; fn inner() {} mod z { pub fn f() -> u8 { crate::inner!() } } fn main() { inner(); z::f(); } //~ E0255
//# b14_raw_ident
fn r#match() {} fn r#type() {} struct r#type; fn main() { r#match(); } //~ E0428
//# d03_block_single_seg
fn f() {} fn main() { mod f { pub fn x() {} } use f as g; fn g() {} g(); } //~ E0255
//# d04_private_use_std
mod a { use std::cmp::Reverse; pub fn g() { let _ = Reverse(1); } pub mod Reverse {} } mod z { pub mod y { use crate::a::Reverse; fn Reverse() {} pub fn k() { Reverse() } } } fn main() { z::y::k(); } //~ E0255
//# c01_mod_fn_type
mod a {} type a = u8; fn main() {} //~ E0428
//# c02_raw
fn r#foo() {} fn foo() {} fn main() {} //~ E0428
//# c04_trait_generic_method
trait T<A> { fn f<A>(a: A); } fn main() {} //~ E0403
//# c05_macro_generic
macro_rules! g { ($t:ident) => { fn gg<T, $t>(a: T, b: $t) {} } } g!(T); fn main() {} //~ E0403
//# c06_lifetime_macro
macro_rules! g { ($t:lifetime) => { fn gg<'a, $t>(a: &'a u8, b: &$t u8) {} } } g!('a); fn main() {} //~ E0403
//# c07_use_same_twice
mod a { pub fn f() {} } use a::f; use a::f; fn main() { f(); } //~ E0252
//# c08_use_groups_self
mod a { pub mod n {} } use a::n::{self}; use a::n; fn main() {} //~ E0252
//# c09_import_enum_variant
enum E { A } use E::A; fn A() {} fn main() {} //~ E0255
//# c10_import_std_twice
use std::fmt::Display; use std::fmt::{Display, Debug}; fn main() {} //~ E0252
//# c11_std_item
use std::collections::HashMap; struct HashMap; fn main() {} //~ E0255
//# c12_extern_std_item
extern crate std as q; mod q {} fn main() {} //~ E0260
//# c13_extern_import
extern crate core as q; mod a { pub mod q {} } use a::q; fn main() {} //~ E0254
//# c15_macro_import_twice
use std::vec; use std::format as vec; fn main() {} //~ E0252
//# c16_pat_struct
struct S { a: u8, b: u8 } fn main() { let S { a, b: a } = S { a: 1, b: 2 }; } //~ E0416
//# c17_pat_slice_at
fn main() { let [a, a @ ..] = [1, 2]; let ref b @ Some(ref b) = Some(1); } //~ E0416 E0416
//# c18_param_slice
fn f([a, b]: [u8; 2], (c, b): (u8, u8)) {} fn main() {} //~ E0415
//# c19_method_self_param
struct S; impl S { fn f(&self, x: u8, x: u8) {} } trait T { fn f(&self, x: u8, x: u8) {} } fn main() { } //~ E0415 E0415
//# c20_while_let
fn main() { while let (x, x) = (1, 2) {} let (y, y) = (1, 2) else { return }; } //~ E0416 E0416
//# c21_let_static_import
mod a { pub static s: u8 = 1; } use a::s; fn main() { let s = 1; } //~ E0530
//# c22_let_glob_static
mod a { pub static s: u8 = 1; pub struct T(pub u8); } use a::*; fn main() { let s = 1; let T = 2; } //~ E0530 E0530
//# c23_let_prelude
fn main() { let Some = 1; let Ok = 2; let mut None = 1; for Err in 0..1 {} } //~ E0530 E0530 E0530 E0530
//# c24_let_ctor_match
struct T(u8); fn main() { match 1 { T => {} } if let T = 1 {} let c = |T: u8| 1; } //~ E0530 E0530 E0530
//# c25_let_at_const
const K: u8 = 1; static S: u8 = 1; fn main() { match 1 { K @ 1 => {} _ => {} } match 1 { S @ 1 => {} _ => {} } } //~ E0530 E0530
//# c26_constparam
fn f<const N: usize>() { let mut N = 1; } fn main() {} //~ E0530
//# c27_foreign_type
#![feature(extern_types)]
unsafe extern "C" { type T; type T; static q: u8; fn q(); } fn main() {} //~ E0428 E0428
//# c28_assoc_const_fn
struct S; impl S { const a: u8 = 1; const a: u8 = 2; } trait T { const A: u8; } impl T for S { const A: u8 = 1; const A: u8 = 2; } fn main() {} //~ E0201 E0592
//# c29_enum_ctor_ns
enum E { A { a: u8 }, A(u8) } enum F { B = 1, B = 2 } fn main() {} //~ E0428 E0428
//# c30_derive_dup
#[derive(Clone, Debug)] struct A { x: u8, x: u8 } #[derive(Clone)] struct A; fn main() {} //~ E0428 E0124
//# c31_block_import
mod a { pub fn f() {} pub fn g() {} } fn main() { use a::f; use a::g as f; { use a::f; fn f() {} } } //~ E0252 E0255
//# c32_nested_modules
mod a { mod b { mod c { struct D; enum D {} } } } fn main() {} //~ E0428
//# c33_anon_const
const _: () = { fn a() {} fn a() {} }; fn main() { const { struct Q; struct Q; } } //~ E0428 E0428
//# c34_fields_macro
macro_rules! m { ($a:ident) => { struct M { x: u8, $a: u8 } } } m!(x); fn main() {} //~ E0124
//# c35_impl_macro
struct S; macro_rules! m { ($a:ident) => { fn $a() {} } } impl S { m!(q); m!(q); } trait T { m!(q); m!(q); } fn main() {} //~ E0428 E0592
//# c36_union_struct
union U { a: u8 } struct U { a: u8 } trait U {} fn main() {} //~ E0428 E0428
//# c39_closure_nested_or
fn main() { let c = |(Ok(a) | Err(a)): Result<u8, u8>, a: u8| 1; } //~ E0415
//# c41_struct_generics_defaults
struct S<T = u8, T = u8>(T); type A<T, T> = T; union U<T: Copy, T> { a: T } trait Q<T, T> {} fn main() {} //~ E0403 E0403 E0403 E0403
//# c42_gat
trait T<X> { type A<X>; type B<X, Y>; } struct S; impl<X> T<X> for S { type A<X> = u8; type B<Z, Y> = u8; } fn main() {} //~ E0403 E0403 E0403
//# c43_three
fn a() {} fn a() {} fn a() {} struct B; struct B; struct B; fn main() {} //~ E0428 E0428 E0428 E0428
//# c44_import_three
mod a { pub fn f() {} } mod b { pub fn f() {} } mod c { pub fn f() {} } use a::f; use b::f; use c::f; fn main() {} //~ E0252 E0252
//# c45_import_item_before
fn f() {} mod f {} mod a { pub fn f() {} pub mod f {} } use a::f; fn main() {} //~ E0255
//# c46_unicode
fn main() { let (é, é) = (1, 2); } //~ E0416
//# c47_unicode_fn
fn é() {} fn é() {} fn main() {} //~ E0428
//# c48_macro2
#![feature(decl_macro)]
macro a() {} macro a() {} macro d() { fn h() {} fn h() {} } d!(); fn main() {} //~ E0428 E0428
//# c49_macro_rules_and_macro2
#![feature(decl_macro)]
#[macro_export] macro_rules! a { () => {} } macro a() {} fn main() {} //~ E0428
//# c50_for_nested_fn_param
fn main() { fn q(a: u8, a: u8) {} impl T for u8 { fn z(b: u8, b: u8) {} } trait T { fn z(b: u8, b: u8); } } //~ E0415 E0415
//# c51_async_params
async fn f(a: u8, a: u8) {} fn main() { let c = async |a: u8, a: u8| 1; } //~ E0415 E0415
//# c52_use_single_seg
mod m { pub fn x() {} } mod c { pub mod m {} use m as y; mod y {} } fn main() {} //~ E0255
//# c53_ns_inherent
#![feature(inherent_associated_types)]
struct S; impl S { type m = u8; fn m() {} } fn main() {} //~ E0592
//# c54_static_mut_ref
static mut G: u8 = 1; fn main() { let G = 1; let (ref G, _) = (1, 2); } //~ E0530
//# c55_import_variant_static_in_mod
mod m { pub enum E { V(u8) } } mod n { use super::m::E::V; fn f() { let V = 1; } } fn main() {} //~ E0530
//# c56_mod_static_same_mod
mod m { static q: u8 = 1; fn f(q: u8) { let q = 1; } } fn main() {} //~ E0530
//# c57_unnamed_dup_main
fn main() {} fn main() {} //~ E0428
//# c58_super_import
mod a { pub fn f() {} pub mod b { use super::f; use super::super::a::f; } } fn main() {} //~ E0252
//# c59_ed2015
// rf: edition 2015
mod a { pub fn f() {} } use a::f; use a::f as f; fn main() {} //~ E0252
//# c60_impl_block_generic_const
struct S<const N: usize>; impl<const N: usize> S<N> { fn f<const N: usize>() {} fn g<N>() {} } fn main() {} //~ E0403 E0403
//# e01_import_reexport_partial
mod c { pub struct T { pub a: u8 } } mod a { pub use super::c::T; pub fn T() {} } use a::T; struct T { b: u8 } fn main() {} //~ E0255
//# e02_import_glob_chain
mod c { pub struct T { pub a: u8 } } mod a { pub use super::c::*; } use a::T; struct T { b: u8 } fn main() {} //~ E0255
//# e03_impl_items_in_mod
mod m { pub struct S; } impl m::S { fn a() {} fn a() {} } fn main() {} //~ E0592
//# e04_single_seg
mod c { pub fn f() {} use f as g; fn g() {} } fn main() {} //~ E0255
//# e05_block_single_seg
fn main() { fn f() {} use f as g; fn g() {} } //~ E0255
//# e06_enum_variant_generic
enum E<T, T> { A(T) } fn main() { enum Q { A, A } } //~ E0428 E0403
//# e07_nfc
fn main() { let (é, é) = (1, 2); } //~ E0416
fn é() {} fn é() {} //~ E0428
//# e08_macro_place
macro_rules! m { ($($n:ident),*) => { $(static $n: u8 = 1;)* } } m!(a, b, a); macro_rules! s { () => { struct Z; struct Z; } } s!(); fn main() {} //~ E0428 E0428
//# e09_macro_imports
mod a { pub fn f() {} } macro_rules! u { () => { use a::f; } } u!(); u!(); fn main() {} //~ E0252
//# e10_macro_pat
macro_rules! p { ($a:ident) => { ($a, q, q) } } fn main() { let p!(q) = (1, 2, 3); } //~ E0416
//# e11_pub_use_std_self
use std::io; use std::io::{self, Read}; fn main() {} //~ E0252
//# e12_alias_ctor
struct T(u8); use T as U; fn main() { let U = 1; } //~ E0530
//# x_e06_glob_then_private
mod x { pub fn T() {} } mod c { pub fn T() {} pub struct U; } mod b { pub use crate::x::*; pub use crate::c::U; } use b::*; static q: u8 = 0; mod z { use super::*; fn f() { let q = 1; let _ = q; } } fn main() { T(); } //~ E0530
//# x_f01_foreign_static
unsafe extern "C" { static zz: u8; } unsafe extern "C" { static zz: u8; } fn main() {} //~ E0428
//# x_f02_const_param
fn a<const N: usize>() { let ref N = 1; } fn main() {} //~ E0530
//# x_f03_super
mod a { pub mod b { pub(super) fn g() {} pub fn t() {} } use b::g; fn g() {} } mod c { use crate::a::b::t; static t: u8 = 1; } fn main() {} //~ E0255 E0255
//# x_f04_super_struct
mod a { pub mod b { pub struct T(pub(super) u8); } use b::T; const T: u8 = 1; } fn main() {} //~ E0255
//# x_f05_in_path
mod a { pub mod b { pub struct T(pub(in crate::a) u8); pub(in super::super) fn u() {} } pub mod c { use super::b::T; fn T() {} } } use a::b::u; fn u() {} fn main() {} //~ E0255 E0255
//# x_f06_block_glob
mod a { pub static s: u8 = 1; } fn main() { use a::*; let s = 1; { use a::s as t; let t = 2; } } //~ E0530 E0530
//# x_f07_foreign_priv
mod a { unsafe extern "C" { pub fn p(); } pub mod p {} } use a::p; fn p() {} fn main() {} //~ E0255
//# x_f08_rules_static
macro_rules! m { ($n:ident) => { let $n = 1; let tmp = 2; } } static tmp: u8 = 1; static ss: u8 = 1; fn main() { m!(ss); } //~ E0530 E0530
//# x_f09_mod_static
mod m { static n: u8 = 1; pub fn f() { let n = 2; mod q { static r: u8 = 1; fn g(r: u8) {} } } } fn main() {} //~ E0530 E0530
//# x_f10_anon_lifetimes
fn u<'a, 'a>() {} fn main() {} //~ E0403
//# x_f11_macro2_twice
#![feature(decl_macro)]
macro dm($n:ident) { fn hid() {} fn hid() {} fn $n() {} } dm!(a); fn a() {} fn main() {} //~ E0428 E0428
//# x_f12_pub_fields
macro_rules! m { ($a:ident) => { struct M { x: u8, pub $a: u8 } struct N { $a: u8, $a : u16 } } } m!(x); fn main() {} //~ E0124 E0124
//# x_f13_regained_block
mod c { pub struct T { pub a: u8 } } mod a { pub use super::c::T; pub fn T() {} } fn main() { use a::T; struct T { b: u8 } } //~ E0255
//# x_f14_placeholder_lifetimes
fn u<'_, '_, T, T>(a: T) {} fn main() {} //~ E0403 E0403 E0637
//# x_f15_static_lifetimes
fn u<'static, 'static>() {} fn main() {} //~ E0403 E0262
//# y_g02_ref_static_then_fn
mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } use b::*; use a::*; fn main() { let ref s = 1; } //~ E0530
//# y_g03_at_two_statics
mod a { pub static s: u8 = 2; } mod b { pub static s: u8 = 1; } use b::*; use a::*; fn main() { let s @ _ = 1; } //~ E0530
//# y_g04_mut_two
mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } use b::*; use a::*; fn main() { let mut s = 1; s = 2; } //~ E0530
//# y_g07_param_mut
mod a { pub fn S() {} } mod b { pub struct S(pub u8); } use b::*; use a::*; fn f(mut S: u8) {} fn main() { } //~ E0530
//# y_w06_enum_globs
enum E { A, B } enum F { A(u8), C } use F::*; use E::*; fn main() { let ref B = 1; let ref D = 2; } //~ E0530
//# y_w09_three
mod a { pub fn s() {} } mod b { pub const s: u8 = 1; } mod c { pub static s: u8 = 1; } use b::*; use a::*; use c::*; fn main() { let mut s = 1; } //~ E0530
//# y_w10_groups
mod a { pub fn s() {} } mod b { pub const s: u8 = 1; } use {b::*, a::*}; fn main() { let mut s = 1; } //~ E0530
//# y_ed2015_import
// rf: edition 2015
mod a { pub fn f() {} pub mod f2 {} }
mod b { use a::f; fn f() {} } //~ E0255
fn g() {} mod c { use g as h; fn h() {} fn g() {} } //~ E0255
fn main() {}
//# y_g05_plain_two
mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } use b::*; use a::*; fn q() {} fn q() {} fn main() { let s = 1; } //~ E0428 E0659
