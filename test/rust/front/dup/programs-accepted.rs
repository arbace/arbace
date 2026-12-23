// rust-dup-1222: small programs rustc 1.99.1 accepts, each from its `//# NAME` line on, a crate of its own: none may be refused
// (the review's of the first version, which refused 26 of them)
//# a01_static_root_let_in_mod
static stat: u8 = 1; mod m { pub fn f() -> u8 { let stat = 2; stat } } fn main() { m::f(); }
//# a02_const_root_param_ref_in_mod
pub struct Unit; pub struct Tup(pub u8); mod m { pub fn f(Tup: u8) -> u8 { let mut Unit = Tup; Unit += 1; Unit } } fn main() { m::f(1); }
//# a03_glob_private_static
mod a { static cnt: u8 = 1; pub fn g() -> u8 { cnt } } use a::*; fn main() { let cnt = g(); let _ = cnt; }
//# a04_glob_private_ctor
mod a { pub struct Sup(u8); pub fn mk() -> Sup { Sup(1) } } use a::*; fn main() { let Sup = 3; let _ = mk(); let _ = Sup; }
//# a06_import_private_foreign
mod a { unsafe extern "C" { fn getpid() -> i32; } pub mod getpid {} pub fn u() { unsafe { getpid(); } } } use a::getpid; fn getpid() {} fn main() { a::u(); getpid(); }
//# a07_pub_in_path_ctor
mod a { pub mod b { pub struct S(pub(in crate::a) u8); } pub fn m() -> b::S { b::S(1) } } use a::b::S; fn S() {} fn main() { S(); let _x: S = a::m(); }
//# a08_pub_in_path_item
mod a { pub mod b { pub(in crate::a) fn q() {} pub mod q {} } pub fn m() { b::q() } } use a::b::q; fn q() {} fn main() { q(); a::m(); }
//# a09_self_in_braces_type_only
mod a { pub mod n { pub fn z() {} } pub fn n() {} } use a::n::{self}; fn n() {} fn main() { n(); n::z(); a::n(); }
//# a10_test_fn
#[test] fn t() {} fn t() {} #[cfg(test)] mod tests { } mod tests {} fn main() { t(); }
//# a11_cfg_param
fn f(#[cfg(any())] a: u8, a: u16) -> u16 { a } fn main() { f(1); }
//# a12_cfg_fields
struct S { #[cfg(any())] a: u8, a: u16 } enum E { #[cfg(any())] X, X, V { #[cfg(any())] q: u8, q: u16 } } fn main() { let _ = S { a: 1 }.a; let _ = E::V { q: 1 }; let _ = E::X; }
//# a13_cfg_generics
fn f<#[cfg(any())] T, T>(t: T) -> T { t } fn main() { f(1); }
//# a14_cfg_pat_field
struct S { a: u16, b: u8 } fn main() { let S { #[cfg(any())] b: a, a, .. } = (S { a: 1, b: 2 }); let _ = a; }
//# a15_cfg_impl_items
struct S; impl S { #[cfg(any())] fn a() {} fn a() {} } trait T { #[cfg(any())] fn a(); fn a(); } impl T for S { #[cfg(any())] fn a() {} fn a() {} } fn main() { S::a(); }
//# a16_cfg_closure_param
fn main() { let c = |#[cfg(any())] a: u8, a: u16| a; c(1); }
//# a17_cfg_attr_use
#[cfg(any())] use std::fmt::Debug; use std::fmt::Debug; #[cfg_attr(all(), allow(dead_code))] fn d<T: Debug>(_: T) {} fn main() { d(1); }
//# a18_macro2_static
#![feature(decl_macro)]
macro dm() { static q: u8 = 1; } dm!(); fn main() { let q = 2; let _ = q; }
//# a19_macro2_nested_rules
#![feature(decl_macro)]
macro dm() { macro_rules! inner { () => { fn hid() {} } } inner!(); } dm!(); dm!(); fn hid() {} fn main() { hid(); }
//# a20_macro2_fields_params
#![feature(decl_macro)]
macro st($n:ident) { struct St { $n: u8, other: u8 } impl St { pub fn mk() -> St { St { $n: 1, other: 2 } } } } mod z { super::st!(other); } fn main() {}
//# a21_macro2_generic
#![feature(decl_macro)]
macro g($t:ident) { fn gg<T, $t>(a: T, b: $t) {} } g!(T); fn main() { }
//# a22_box_let
fn main() { let Box = 1; let _ = Box; let Rc = 2; let _ = Rc; }
//# a23_exitcode
use std::process::ExitCode; fn ExitCode() {} fn main() { ExitCode(); let _ = std::process::ExitCode::SUCCESS; }
//# a24_glob_std_private_ctor
use std::process::*; fn main() { let ExitCode = 1; let _ = ExitCode; }
//# a25_instant
use std::time::Instant; fn Instant() {} fn main() { Instant(); let _ = std::time::Instant::now(); }
//# a26_block_uses
mod a { pub fn f() {} } mod b { pub fn f() {} } fn main() { { use a::f; f(); } { use b::f; f(); } if true { use a::f; f() } else { use b::f; f() } }
//# a27_enum_glob
enum E { A, B } enum F { A, C } use E::*; use F::C; fn A() {} fn main() { A(); let _ = (B, C, F::A, E::A); }
//# a29_label_lifetime
fn f<'a>(x: &'a u8) { 'b: loop { 'c: loop { break 'b; } } } fn g<'a, a>(x: &'a a) {} fn main() { 'x: loop { break 'x; } 'x: loop { break 'x; } f(&1); g(&1); }
//# a30_assoc_type_fn
trait T { type a; fn a(); } struct S; impl T for S { type a = u8; fn a() {} } fn main() { S::a(); }
//# a31_generic_struct_impls
struct W<T>(T); impl W<u8> { fn n() {} } impl W<u16> { fn n() {} } trait X { fn n(); } trait Y { fn n(); } impl X for u8 { fn n() {} } impl Y for u8 { fn n() {} } fn main() { W::<u8>::n(); W::<u16>::n(); <u8 as X>::n(); <u8 as Y>::n(); }
//# a33_extern_rename
extern crate core as c1; extern crate alloc; extern crate std as s2; mod x { extern crate alloc; use alloc::vec::Vec; pub fn f() -> Vec<u8> { Vec::new() } } fn alloc() {} fn main() { alloc(); x::f(); }
//# a34_extern_self
extern crate self as me; fn me() {} fn main() { me(); crate::me(); }
//# a35_use_crate_rename
use core as k; use std as s; fn core() {} fn std() {} fn main() { core(); std(); let _ = k::mem::size_of::<u8>(); let _ = s::mem::size_of::<u8>(); }
//# a36_mod_core_std
mod core {} mod alloc {} fn main() { let _ = ::core::mem::size_of::<u8>(); }
//# a37_thread_local
use std::cell::Cell; thread_local! { static A: Cell<u8> = Cell::new(1); static B: Cell<u8> = const { Cell::new(1) }; } thread_local!(static C: Cell<u8> = Cell::new(1)); fn main() { A.with(|a| a.set(2)); B.with(|a| a.set(2)); C.with(|a| a.set(2)); }
//# a38_rules_shadow_exported
macro_rules! m { () => { 1 } } #[macro_export] macro_rules! m { () => { 2 } } fn main() { let _ = m!(); }
//# a39_use_vec_macro
use std::vec; fn vec() {} macro_rules! vec2 { () => {} } fn main() { vec(); let _ = vec![1]; }
//# a40_use_f32_u32
use std::f32; use std::u8; use std::str; fn f32() {} fn main() { f32(); let _ = f32::consts::PI; let _: f32 = 1.0; }
//# a41_derive_and_trait
use std::fmt::Debug; use std::hash::Hash; fn Hash() {} #[derive(Debug, Hash, Clone)] struct S { state: u8, f: u8 } fn main() { Hash(); }
//# a42_or_nested
fn main() { match (Some(1), Some(2)) { (Some(a), None) | (None, Some(a)) | (Some(a), Some(_)) => { let _ = a; } _ => {} } let (Ok(x) | Err(x)) = Ok::<u8, u8>(1); let _ = x; if let (Some(a @ 1) | Some(a @ 2)) = Some(1) { let _ = a; } }
//# a43_let_chain
fn main() { let x = Some(Some(1)); if let Some(x) = x && let Some(x) = x && x > 0 {} while let Some(y) = Some(1) && let y = y + 1 { let _ = y; break; } }
//# a44_guard_iflet
#![feature(if_let_guard)]
fn main() { match Some(1) { Some(x) if let Some(x) = Some(x) => { let _ = x; } _ => {} } }
//# a45_nested_generic_items
fn f<T>(t: T) { fn g<T>(t: T) {} struct T1<T>(T); enum E<T> { A(T) } trait Q<T> { fn z<U>(); } impl<T> Q<T> for T1<T> { fn z<U>() {} } g(t); } fn main() { f(1); const X: usize = { struct S<T>(T); 1 }; }
//# a46_item_in_assoc
struct P<X>(X); impl<X> P<X> { fn n() { struct X; fn m<X>(x: X) {} const K: u8 = { fn m<X>(x: X) {} 1 }; } const L: usize = { fn h<X>() {} 1 }; } fn main() { P::<u8>::n(); }
//# a47_hrtb
fn f<'a, F>(f: F) where F: for<'b> Fn(&'b u8), F: for<'b> Fn(&'b u8) {} type A = for<'x> fn(&'x u8) -> fn(&u8); fn main() { f(|_| {}); }
//# a48_gat
trait T { type G<'a> where Self: 'a; type H<U>; } impl<X> T for Vec<X> { type G<'a> = &'a u8 where Self: 'a; type H<U> = U; } fn main() {}
//# a50_use_as_in_mod_parent
struct f { a: u8 } mod c { pub fn f() -> u8 { 1 } use f as g; struct g { a: u8 } fn h() { g(); } } fn main() { }
//# a51_macro_hyg_nested
macro_rules! two { ($a:ident) => { let (x, $a) = (1, 2); let _ = (x, $a); } } macro_rules! o { ($b:ident) => { two!($b); let (x, $b) = (1, 2); two!(x); let _ = (x, $b); } } macro_rules! f { ($p:ident) => { fn ff(tmp: u8, $p: u8) -> u8 { tmp + $p } } } f!(tmp); fn main() { o!(x); ff(1, 2); }
//# a52_macro_local_def
fn main() { macro_rules! l { ($i:ident) => { let (loc, $i) = (1, 2); let _ = (loc, $i); } } let loc = 1; l!(loc); let _ = loc; }
//# a53_glob_twice
mod a { pub fn f() {} } use a::*; use a::*; use a::f; fn main() { f(); }
//# a54_glob_conflict_unused
mod a { pub fn f() {} pub static s: u8 = 1; } mod b { pub fn f() {} pub mod s {} } use a::*; use b::*; fn main() { let _ = s; }
//# a55_mod_items_let_shadow_fn
fn n() {} struct S2 { a: u8 } mod q {} union U { a: u8 } type Al = u8; trait Tra {} fn main() { let n = 1; let S2 = 2; let q = 3; let U = 4; let Al = 5; let Tra = 6; let _ = (n, S2, q, U, Al, Tra); }
//# a56_struct_variant_let
enum E { V { a: u8 } } use E::V; fn main() { let V = 1; let _ = V; let _ = E::V { a: 1 }; }
//# a57_block_static_later_fn
fn a() { static z: u8 = 1; let _ = z; } fn b() { let z = 1; let _ = z; } fn main() { { static w: u8 = 1; } let w = 1; let _ = w; fn i() { let w = 2; let _ = w; } mod mm { pub fn k() { } } a(); b(); i(); }
//# a58_static_in_block_mod
fn main() { static y: u8 = 1; mod mm { pub fn k() { let y = 1; let _ = y; } } mm::k(); let _ = y; }
//# a59_const_param_fn
fn f<const N: usize>() { fn g() { let N = 1; let _ = N; } g(); } fn h<const n: usize>() -> usize { n } fn i(n: u8) {} fn main() { f::<1>(); h::<2>(); i(1); }
//# a60_reexport_chain
mod a { pub mod i { pub struct S(u8); impl S { pub fn n() -> S { S(1) } } } pub use self::i::S; } mod b { pub use crate::a::S; } use b::S; fn S() {} fn main() { S(); let _ = a::S::n(); }
//# a61_pub_crate_self
mod a { pub(self) fn f() {} pub(super) mod f { } pub fn g() { f() } } use a::f; fn f() {} fn main() { f(); a::g(); }
//# a62_nested_use_groups
use std::{collections::{self, HashMap}, fmt::{self as ff, Display}, io::{self, Read as _, Write as _}}; use std::fmt; use std::fmt::Write as _; fn io() {} fn main() { io(); let _: HashMap<u8, u8> = collections::HashMap::new(); }
//# a63_extern_blocks_params
unsafe extern "C" { fn a(x: i32, x: i32, _: i32, _: i32); safe fn b(q: i32); } unsafe extern "C" { fn c(x: i32); } fn main() {}
//# a64_async_closure
async fn f(a: u8) { let c = async |a: u8| a; let d = async move { let a = a; a }; } fn main() {}
//# a65_global_asm_const
use std::arch::asm; const _: u8 = 1; const _: u16 = 2; static A: u8 = 1; fn main() { let a = 1u64; unsafe { asm!("nop", in("rax") a, options(nostack)); asm!("nop"); } }
//# a66_global_alloc_twice_names
use std::alloc::System; #[global_allocator] static G: System = System; fn main() { let v = vec![1]; let _ = v; }
//# a67_macro_scoped_rules
mod a { macro_rules! x { () => { 1 } } pub fn f() -> u8 { x!() } } mod b { macro_rules! x { () => { 2 } } pub fn f() -> u8 { x!() } } mod x {} fn x() {} struct y; macro_rules! y { () => {} } fn main() { x(); a::f(); b::f(); }
//# a69_statement_macros
macro_rules! it { ($t:ty) => { { fn conv(x: $t) -> $t { x } struct Tmp; const N: u8 = 1; let _ = conv(1); } } } fn main() { it!(u8); it!(u16); }
//# a70_impl_macro
trait Z { const N: u8; fn z(); } macro_rules! im { ($($t:ty),*) => { $(impl Z for $t { const N: u8 = 1; fn z() { fn h() {} h() } })* } } im!(u8, u16, u32); fn main() { u8::z(); }
//# a71_static_shadow_field_struct
static x: u8 = 1; static y: u8 = 1; struct P { x: u8, y: u8 } fn main() { let P { x: a, y: b } = (P { x: 1, y: 2 }); let P { x: _, y: _ } = (P { x, y }); let _ = (a, b); }
//# a72_no_body_static
static x: u8 = 1; trait T { fn f(x: u8); } unsafe extern "C" { fn ff(x: u8, x: u8); } type F = fn(x: u8, x: u8); fn main() {}
//# a73_glob_super_private_import
mod a { use std::sync::atomic::Ordering::Relaxed; use std::cmp::Reverse; pub fn g() { let _ = (Relaxed, Reverse(1)); } } use a::*; fn main() { g(); let Relaxed = 1; let Reverse = 2; let _ = (Relaxed, Reverse); }
//# a74_macro_generic
macro_rules! g { ($t:ident) => { fn gg<A, $t>(a: A, b: $t) {} } } g!(B); fn main() { gg(1, 2); }
//# a75_enum_in_variants_disc
#[repr(u8)] enum E { A = { fn q() {} 1 }, B = { fn q() {} 2 } } fn main() { let _ = (E::A, E::B); }
//# a76_lifetime_fn_impl
struct R<'a>(&'a u8); impl<'a> R<'a> { fn f<'b>(&'b self) {} } impl<'a> R<'a> { fn g<'b>(&'b self) {} } fn main() { R(&1).f(); }
//# a77_priv_enum_import
mod a { enum E { A } pub fn E() -> u8 { let _ = E::A; 1 } } use a::E; enum E { B } fn main() { E(); let _ = E::B; }
//# a78_mod_static_import_priv_const
mod a { const K: u8 = 1; pub mod K { } pub fn f() -> u8 { K } } use a::K; const K: u8 = 2; fn main() { a::f(); let _ = K; }
//# b01_import_private_use
mod c { pub struct T { pub a: u8 } } mod a { use super::c::T; pub fn T() -> u8 { let _ = T { a: 1 }; 1 } } use a::T; struct T { b: u8 } fn main() { T(); a::T(); }
//# b02_single_seg_self_mod
struct f { a: u8 } mod c { pub fn f() -> u8 { 1 } use f as g; struct g { a: u8 } fn h() { g(); } } fn main() { }
//# b03_pub_in_named_mod
mod a { pub mod b { pub struct S(pub(in crate::a) u8); } } use a::b::S; const S: u8 = 1; fn main() { let _ = S; }
//# b04_static_root_match_closure_for
static i: u8 = 1; mod m { pub fn f(o: Option<u8>) -> u8 { for i in 0..2 { let _ = i; } let c = |i: u8| i; match o { Some(i) => c(i), None => 0 } } } fn main() { m::f(None); }
//# b05_static_root_deep
static total: u64 = 1; mod m { pub mod n { pub struct A; impl A { pub fn sum(&self) -> u64 { let mut total = 0; total += 1; total } } } } fn main() { m::n::A.sum(); }
//# b06_bench_testcase
#![feature(test)]
#[bench] fn t(b: &mut test::Bencher) {} fn t() {} fn main() { t(); }
//# b07_test_in_mod_use
mod x { pub fn setup() {} } #[cfg(test)] use x::setup; fn setup() {} #[test] fn one() {} #[test] #[ignore] fn two() {} fn main() { setup(); }
//# b08_glob_priv_const_param
mod a { const M: u8 = 1; pub fn g() -> u8 { M } } use a::*; fn h(ref M: u8) { let _ = M; } fn main() { g(); h(1); }
//# b09_glob_of_glob_private
mod a { pub mod i { pub static st: u8 = 1; } use self::i::*; pub fn g() -> u8 { st } } use a::*; fn main() { let st = g(); let _ = st; }
//# b10_glob_private_crate_visible_child
mod p { static v: u8 = 1; pub fn r() -> u8 { v } pub mod q { pub fn f() { let v = 1; let _ = v; } } } fn main() { p::q::f(); p::r(); }
//# b11_macro_export_in_fn
fn a() { #[macro_export] macro_rules! ex1 { () => {} } } macro_rules! ex1 { () => {} } fn main() { a(); ex1!(); }
//# b12_macro2_vs_rules
#![feature(decl_macro)]
macro mm() {} macro_rules! nn { () => {} } mod k { pub macro mm() {} } fn mm() {} fn main() { mm!(); mm(); }
//# b13_trait_alias_etc
trait A {} fn A() {} mod B {} macro_rules! B { () => {} } static B: u8 = 1; fn main() { A(); let _ = B; }
//# b15_impl_const_block_fn
const _: () = { struct H; impl H { fn a() {} } fn q() {} }; const _: () = { struct H; impl H { fn a() {} } fn q() {} }; static S1: u8 = { fn q() {} 1 }; fn main() {}
//# b16_let_else_nested
fn main() { let Some(x) = Some(1) else { let x = 1; let _ = x; return }; let [a, b, ..] = [1, 2, 3]; let (a, b) = (b, a); let _ = (x, a, b); let _y = |(p, q): (u8, u8), r: u8| { let (q, p) = (p, q); p + q + r }; }
//# b17_format_args_locals
fn main() { let args = 1; let v = 2; println!("{args} {v} {0} {x}", args, x = v); let s = format!("{v}"); assert!(s == "2", "{s}"); assert_eq!(args, 1, "{}", v); dbg!(v); let left_val = 1; assert_eq!(left_val, 1); }
//# b18_matches_vec
fn main() { let res = 1; let v = vec![res; 3]; let e = matches!(v.get(0), Some(e) if *e == 1); let r: Result<u8, u8> = (|| { let val = Err(1u8)?; Ok(val) })(); let _ = (e, r); }
//# b20_derive_generic_names
#[derive(Clone, PartialEq, Eq, Hash, PartialOrd, Ord, Debug)] struct G<T, H, __H>(T, H, std::marker::PhantomData<__H>); #[derive(Clone, PartialEq, Debug, Default)] enum G2<S> { #[default] A, B(S), C { state: S, f: u8 } } fn main() {}
//# b21_edition2018
// rf: edition 2018
extern crate alloc; mod m { pub fn f() {} } use m::f; use crate::m as mm; fn alloc() {} fn main() { f(); mm::f(); alloc(); let async_ = 1; }
//# b22_edition2015
// rf: edition 2015
extern crate core; mod m { pub fn f() {} } use m::f; fn core() {} mod n { use m::f as g; pub fn f() { g() } } trait T { fn q(u8, u8, u8); } fn main() { f(); n::f(); core(); }
//# b23_edition2021
// rf: edition 2021
extern "C" { fn getpid() -> i32; } mod m { extern "C" { pub fn getpid() -> i32; } } use m::*; #[no_mangle] fn q() {} fn main() { unsafe { getpid(); } }
//# b24_import_same_generic_other_ns
mod a { pub struct X; } mod b { pub mod X {} pub fn Y() {} } mod c { pub trait Y {} } use b::Y; use c::Y as Yt; mod d { pub trait Z {} pub fn Z() {} } use d::Z; fn main() { Y(); Z(); }
//# b25_import_item_and_macro
mod a { #[macro_export] macro_rules! mx { () => {} } pub fn mx() {} } use a::mx; fn main() { mx(); mx!(); }
//# b26_inherent_and_trait_same
struct S; trait T { fn a(&self) {} const C: u8 = 1; } impl S { fn a(&self) {} const C: u8 = 2; } impl T for S { fn a(&self) {} const C: u8 = 3; } fn main() { S.a(); }
//# b27_impl_trait_bounds
struct W<T>(T); trait A1 {} impl<T> W<T> where T: A1 { fn f() {} } impl<T: Clone> W<Vec<T>> { fn g() {} } impl W<&u8> { fn h() {} } impl W<String> { fn h() {} } impl<T> W<*const T> { fn h() {} } fn main() {}
//# b29_opaque_types
fn f(a: impl Fn(u8) -> u8, b: impl Fn(u8) -> u8) -> impl Sized { a(1) + b(1) } fn g(x: &dyn for<'a> Fn(&'a u8) -> &'a u8) {} fn main() {}
//# b30_use_underscore_items
use std::io::Read as _; use std::io::Write as _; extern crate core as _; extern crate alloc as _; static _S: u8 = 1; fn _s() {} fn main() { let (_, _) = (1, 2); let f = |_: u8, _: u8| 1; f(1, 2); }
//# b31_std_glob_items
use std::collections::*; use std::sync::*; use std::cell::*; fn main() { let Cell = 1; let RefCell = 2; let Mutex = 3; let Once = 4; let Condvar = 5; let Ref = 6; let _ = (Cell, RefCell, Mutex, Once, Condvar, Ref); }
//# b32_std_import_vs_fn
use std::cell::Cell; use std::sync::{Arc, Mutex}; use std::rc::{Rc, Weak}; use std::num::NonZeroU8; use std::ops::Range; use std::alloc::Layout; use std::any::TypeId; use std::ffi::{CString, OsStr}; use std::path::Path; use std::task::Context; fn Cell() {} fn Arc() {} fn Mutex() {} fn Rc() {} fn Weak() {} fn NonZeroU8() {} fn Range() {} fn Layout() {} fn TypeId() {} fn CString() {} fn OsStr() {} fn Path() {} fn Context() {} fn main() { }
//# b33_std_modfn
use std::{env, fs, mem, ptr, thread, process, time, char, slice, array, iter, any, ops, convert, option, result, string, boxed}; fn env() {} fn mem() {} fn thread() {} fn array() {} static iter: u8 = 1; fn main() { env(); mem(); }
//# b35_derive_macro_import
use std::prelude::v1::*; use std::clone::Clone; use std::default::Default; #[derive(Clone, Default)] struct A; fn main() {}
//# b36_static_mut_local_block_after
fn main() { let q = 1; { static q2: u8 = 1; let _ = q2; } { let q2 = q; let _ = q2; } fn inner() { const Z: u8 = 1; } let Z = 1; let _ = Z; }
//# b37_static_after_in_sibling_mods
mod a { pub static n: u8 = 1; } mod b { pub fn n() -> u8 { let n = 1; n } } use a::n as an; fn main() { let n = b::n(); let _ = n + an; }
//# b39_crate_macro_item_names
macro_rules! mods { ($($n:ident $v:expr;)*) => { $(pub mod $n { pub static V: u8 = $v; pub fn get() -> u8 { let v = V; v } })* } } mods! { p 1; q 2; } fn main() { p::get(); q::get(); }
//# b40_macro_enum_variants
macro_rules! en { ($n:ident { $($v:ident),* }) => { enum $n { $($v),* } impl $n { fn name(&self) -> &str { match self { $($n::$v => stringify!($v)),* } } } } } en!(E1 { A, B }); en!(E2 { A, B }); fn main() { E1::A.name(); E2::B.name(); }
//# b41_const_named_as_fnlocal
const MAX: u8 = 3; mod m { pub fn f() { let MAX = 1; let ref mut MAX = 2; let _ = MAX; } } fn main() { m::f(); }
//# b42_test_mod_cfg_not
#[cfg(not(test))] mod t { } #[cfg(test)] mod t { #[test] fn x() {} } #[cfg(target_os = "windows")] fn os() {} #[cfg(target_os = "linux")] fn os() {} #[cfg(target_pointer_width = "32")] type P = u32; #[cfg(target_pointer_width = "64")] type P = u64; #[cfg(debug_assertions)] fn d() {} #[cfg(not(debug_assertions))] fn d() {} #[cfg(feature = "x")] fn g() {} #[cfg(not(feature = "x"))] fn g() {} #[cfg(panic = "unwind")] fn h() {} #[cfg(panic = "abort")] fn h() {} fn main() { os(); d(); g(); h(); }
//# b44_stmt_cfg
fn main() { #[cfg(any())] fn a() {} #[cfg(all())] fn a() {} a(); #[cfg(any())] let x = 1; let x = 2; match x { #[cfg(any())] y => {} y => { let _ = y; } } }
//# d01_import_private_use_deep
mod c { pub struct T { pub a: u8 } } mod a { use super::c::T; pub fn T() -> u8 { let _ = T { a: 1 }; 1 } } mod z { pub mod y { use crate::a::T; struct T { b: u8 } pub fn g() { T(); } } } fn main() { z::y::g(); }
//# d02_import_priv_use_fn
mod c { pub fn f() {} } mod a { use super::c::f; pub mod f {} pub fn g() { f() } } mod z { pub mod y { use crate::a::f; fn f() {} pub fn h() { f() } } } fn main() { a::g(); z::y::h(); }
//# d05_std_static_like
use std::f64::consts::*; use std::sync::atomic::Ordering::*; use std::cmp::Ordering as O; fn main() { let Less = 1; let pi = PI; let _ = (Less, pi, SeqCst, O::Less); }
//# d06_fn_param_named_like_root_fnstruct
struct buf(u8); enum list { len, cap } mod util { pub fn f(buf: u8, len: u8) -> u8 { let cap = len; buf + cap } } fn main() { util::f(1, 2); }
//# d07_test_attr_only_name
#[test] fn it_works() { let r = 1; } mod it_works {} static it: u8 = 1; #[test] fn it() {} fn main() { let _ = it; }
//# d08_static_root_closure_in_impl_block
static N: u8 = 1; static data: [u8; 2] = [1, 2]; mod imp { pub struct B { pub data: u8 } impl B { pub fn new(data: u8) -> B { B { data } } pub fn d(&self) -> u8 { let B { data } = self; *data } } } fn main() { imp::B::new(1).d(); let _ = (N, data); }
//# x_e01_derive_names
static f: u8 = 1; static state: u8 = 2; static other: u8 = 3; const __self_0: u8 = 4;
#[derive(Debug, Clone, PartialEq, Eq, Hash, PartialOrd, Ord, Default)] struct S { a: u8, b: u8 }
fn main() { let _ = (S { a: f, b: state }, other, __self_0); }
//# x_e04_vis_alias
pub mod a { pub mod b { pub struct T(pub(super) u8); pub(super) fn g() {} pub(self) fn h() {} pub(in super::super::a) fn k() {} } pub fn T() {} }
mod c { use crate::a::b::T; fn T() {} } fn main() {}
//# x_e05_regained
mod c { pub struct T { pub a: u8 } } mod a { pub use super::c::T; pub fn T() {} } mod d { use super::a::T; pub fn mk() -> T { T(); T { a: 1 } } } fn main() { d::mk(); }
//# x_e07_block_let
static n: i32 = 1; mod m { pub fn f() -> i32 { { fn g() {} g(); } let n = { const k: i32 = 2; k }; let k = n; k } } fn main() { m::f(); let _ = n; }
//# x_e08_const_param_nested_fn
fn a<const N: usize>() { fn b(N: u8) -> u8 { N } b(1); } fn main() { a::<1>(); }
//# x_e09_foreign
unsafe extern "C" { fn puts(s: *const i8) -> i32; static environ: *const u8; } mod m { pub fn f(environ: u8, puts: u8) -> u8 { environ + puts } } mod n { unsafe extern "C" { fn puts(s: *const i8) -> i32; } } fn main() { m::f(1, 2); }
//# x_e10_anon_lifetime
struct R<'a>(&'a u8); impl R<'_> { fn f(&self, _: R<'_>) {} } fn main() {}
//# x_e11_trait_impl_ns
trait T { type a; fn a(); const b: u8; type b; } struct S; impl T for S { type a = u8; fn a() {} const b: u8 = 1; type b = u8; } fn main() {}
//# x_e12_enum_mod_private_glob
mod a { enum E { A, B } use E::*; pub fn f() { let _ = (A, B, E::A); } pub static A2: u8 = 1; } use a::*; fn main() { let A = 1; f(); let _ = (A, A2); }
//# x_e13_use_some
mod m { use Some as Yes; pub fn f() { let _ = Yes(1); } } use None as No; fn main() { m::f(); let _: Option<u8> = No; }
//# x_e14_extern_private
mod a { extern crate core as k; pub fn k() { let _ = k::mem::size_of::<u8>(); } } use a::k; mod q { pub fn z() {} } use q as kk; fn kk() {} fn main() { k(); kk(); kk::z(); }
//# x_e15_self_glob
mod a { pub use self::b::*; pub mod b { pub use super::*; pub static s: u8 = 1; } } use a::*; mod w { pub fn f(s: u8) -> u8 { s } } fn main() { w::f(s); }
//# x_e16_test_in_impl_mod
mod t { #[test] fn a() {} #[test] fn b() {} pub fn a() {} pub static b: u8 = 1; } fn main() { t::a(); #[allow(dead_code)] fn x() {} let _ = t::b; }
//# x_e17_cfg_test
#[cfg(test)] fn a() {} #[cfg_attr(all(), test)] fn a() {} fn a() {} fn main() { a(); }
//# x_e19_const_pattern_in_mod
const k: u8 = 1; mod m { pub fn f(x: u8) -> u8 { let k = x; match x { k => k } } } fn main() { m::f(k); }
//# x_e20_vec_names
static mut_: u8 = 1; static iter: u8 = 2; static res: u8 = 3; static args: u8 = 4; fn main() { for _ in vec![1, 2] { println!("{}", mut_); } let _ = (iter, res, args); assert!(true, "x {}", 1); }
//# x_g01_glob_reexport_narrow
mod a { mod p { pub(super) static s: u8 = 1; } pub use p::*; pub fn f() { let _ = s; } } use a::*; fn main() { let s = 1; f(); let _ = s; }
//# x_g02_in_path_2015
// rf: edition 2015
mod a { pub mod b { pub struct T(pub(in a) u8); } } use a::b::T; fn T() {} fn main() {}
//# y_g01_ref_fn_then_static
mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } use a::*; use b::*; fn main() { let ref s = 1; }
//# y_g06_const_fn_ref
mod a { pub fn S() {} } mod b { pub const S: u8 = 1; } use a::*; use b::*; fn main() { let ref S = 1; let mut S = 2; let S @ _ = 1; }
//# y_g08_nested_glob_vis
mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } mod m { pub use crate::a::*; use crate::b::*; } use m::*; fn main() { let ref s = 1; }
//# y_k01_in_path_self_crate
extern crate self as me; mod a { pub mod b { pub(in crate::me::a) fn Some() {} } use self::b::*; pub fn f() { let Some = 1; let _ = Some; } } fn main() { a::f(); }
//# y_k08_glob_chain_mod_before
use m::*; use a::*; mod m { pub use self::n::*; mod n { pub use crate::b::*; } } mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } fn main() { let ref s = 1; let _ = s; }
//# y_w01_derived_first
mod a { pub fn S() {} } mod b { #[derive(Clone)] pub struct S(pub u8); } use b::*; use a::*; fn main() { let ref S = 1; }
//# y_w02_macro_made_first
macro_rules! m { ($n:ident) => { pub static $n: u8 = 1; } } mod a { pub fn s() {} } mod b { m!(s); } use b::*; use a::*; fn main() { let ref s = 1; }
//# y_w03_macro_made_module
macro_rules! m { ($($t:tt)*) => { $($t)* } } mod a { pub fn s() {} } m! { mod b { pub static s: u8 = 1; } } use b::*; use a::*; fn main() { let ref s = 1; }
//# y_w04_macro_made_use
macro_rules! m { ($($t:tt)*) => { $($t)* } } mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } m! { use b::*; } use a::*; fn main() { let ref s = 1; }
//# y_w05_glob_by_alias
mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } use z::*; use a::*; use b as z; fn main() { let ref s = 1; }
//# y_w07_block
mod a { pub fn s() {} } mod b { pub static s: u8 = 1; } fn main() { use a::*; use b::*; let ref s = 1; { use b::*; use a::*; let ref t = 1; } }
//# y_w08_private_first
mod a { pub fn s() {} } mod b { static s: u8 = 1; pub fn z() { let _ = s; } } mod c { pub static s: u8 = 1; } use b::*; use a::*; use c::*; fn main() { let ref s = 1; z(); }
