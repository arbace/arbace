// rust-front-left-1223: a macro's name by its scopes, legal programs, but for a `*const u8` in a static, E0277, which says the macro (rustc 1.99.1); b51 of test/core/k2/probes says which macro
//# v01_rename
mod a { macro_rules! m { () => { 1 } } pub(crate) use m as k; } use a::k; fn main() { let _: i32 = k!(); }
//# v02_rename_path
mod a { macro_rules! m { () => { 1 } } pub(crate) use m as k; } fn main() { let _: i32 = a::k!(); let _: i32 = crate::a::k!(); }
//# v03_two_modules
mod a { macro_rules! m { () => { 1u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { "b" } } pub(crate) use m; } fn main() { let x: u8 = a::m!(); let y: &str = b::m!(); }
//# v04_vec_child
mod a { macro_rules! vec { () => { 1 } } pub(crate) use vec; } mod z { use super::a::vec; pub fn f() -> i32 { vec!() } } fn main() { let v: Vec<u8> = vec![1]; z::f(); }
//# v05_vec_scoped
mod a { macro_rules! vec { () => { 1 } } pub fn g() -> i32 { vec!() } } fn main() { let v: Vec<u8> = vec![1]; a::g(); }
//# v06_std_rename
use std::vec as v; use std::println as p; fn main() { let x: Vec<u8> = v![1]; p!("{:?}", x); }
//# v07_glob_rename
mod a { macro_rules! m { () => { 1 } } pub(crate) use m as k; } use a::*; fn main() { let _: i32 = k!(); }
//# v08_export_path
mod a { #[macro_export] macro_rules! m { () => { 1 } } } mod b { pub fn f() -> i32 { crate::m!() } } fn main() { b::f(); m!(); }
//# v09_macro_use
#[macro_use] mod a { macro_rules! m { () => { 1 } } } fn main() { let _: i32 = m!(); }
//# v10_nested_text
macro_rules! m { () => { 1u8 } } mod a { pub fn f() -> u8 { m!() } macro_rules! m { () => { "a" } } pub fn g() -> &'static str { m!() } } fn main() { let _: u8 = a::f(); let _: &str = a::g(); let _: u8 = m!(); }
//# v11_fn_local
fn f() -> u8 { macro_rules! m { () => { 1u8 } } m!() } macro_rules! m { () => { "o" } } fn main() { f(); let _: &str = m!(); }
//# v12_alias_module
mod a { pub mod b { macro_rules! m { () => { 1 } } pub(crate) use m; } } use a::b as c; fn main() { let _: i32 = c::m!(); }
//# v13_super_self
mod a { macro_rules! m { () => { 1 } } pub(crate) use m; pub mod b { pub fn f() -> i32 { super::m!() } } pub fn g() -> i32 { self::m!() } } fn main() { a::b::f(); a::g(); }
//# v14_dollar_crate
mod a { #[macro_export] macro_rules! inner { () => { 7u8 } } #[macro_export] macro_rules! outer { () => { $crate::inner!() } } } mod b { macro_rules! inner { () => { "x" } } pub fn f() -> u8 { crate::outer!() } pub fn g() -> &'static str { inner!() } } fn main() { b::f(); b::g(); }
//# v15_macro20
#![feature(decl_macro)]
mod a { pub macro m() { 1u8 } } mod b { pub macro m() { "b" } } use a::m; use b::m as n; fn main() { let _: u8 = m!(); let _: &str = n!(); }
//# v16_std_shadow_text
macro_rules! vec { () => { 1 } } fn main() { let _: i32 = vec!(); let _: Vec<u8> = std::vec![1]; let _: Vec<u8> = ::std::vec![2]; }
//# v17_block_use
mod a { macro_rules! vec { () => { 1 } } pub(crate) use vec; } fn main() { use a::vec; let _: i32 = vec!(); }
//# v18_reexport_chain
mod a { macro_rules! m { () => { 1 } } pub(crate) use m; } mod b { pub(crate) use super::a::m as n; } mod c { pub(crate) use super::b::n as o; } use c::o; fn main() { let _: i32 = o!(); }
//# v19_macro_defines
macro_rules! def { ($n:ident) => { macro_rules! $n { () => { 1u8 } } } } def!(q); mod a { pub fn f() -> u8 { q!() } } fn main() { let _: u8 = q!(); a::f(); }
//# v20_cfg
#[cfg(any())] mod a { macro_rules! m { () => { "no" } } pub(crate) use m; } #[cfg(not(any()))] mod a { macro_rules! m { () => { 1u8 } } pub(crate) use m; } fn main() { let _: u8 = a::m!(); }
//# v21_redefined
macro_rules! m { () => { 1u8 } } fn f() -> u8 { m!() } macro_rules! m { () => { "x" } } fn main() { f(); let _: &str = m!(); }
//# v22_mixed_fn
mod a { macro_rules! vec { ($($t:tt)*) => { std::vec![$($t)*] } } pub(crate) use vec as v; } fn main() { let x: Vec<u8> = a::v![1, 2]; let y = vec![x]; }
//# v24_nested_in_macro_arg
mod a { macro_rules! m { () => { 1u8 } } pub(crate) use m as k; } use a::k; fn main() { println!("{}", k!()); assert_eq!(k!(), 1); }
// their scopes: blocks, what macros make, visibility, a `macro` item's own text (the review of rust-front-left-1223)
//# r01_private_use_glob
mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } mod n { use crate::b::m; pub fn f() { let _: m!() = std::ptr::null(); } } mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } use n::*; use a::*; static S: m!() = 0; fn main() { f(); }
//# r02_private_glob_glob
mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } mod n { use crate::b::*; pub fn f() { let _: m!() = std::ptr::null(); } } mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } use n::*; use a::*; static S: m!() = 0; fn main() { f(); }
//# r03_decl_def_site
#![feature(decl_macro)]
mod b { macro_rules! h { () => { *const u8 } } pub(crate) use h; pub fn g() { let _: h!() = std::ptr::null(); static S: crate::a::k!() = 0; } } mod a { macro_rules! h { () => { u8 } } pub(crate) use h; pub(crate) macro k() { h!() } } fn main() { b::g(); }
//# r04_block_mod_shadow
mod a { macro_rules! m { () => { *const u8 } } pub(crate) use m; } fn main() { mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } static S: a::m!() = 0; } fn g() { let _: a::m!() = std::ptr::null(); }
//# r05_block_use_mod
mod x { pub mod a { macro_rules! m { () => { *const u8 } } pub(crate) use m; } } mod y { pub mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } } use x::a; fn main() { use y::a; static S: a::m!() = 0; } fn g() { let _: a::m!() = std::ptr::null(); }
//# r06_made_mod_std_name
macro_rules! mk { ($n:ident) => { mod $n { macro_rules! vec { () => { u8 } } pub(crate) use vec; } } } mk!(a); use a::vec; static S: vec!() = 0; fn main() { }
//# r11_made_export
macro_rules! mk { ($n:ident) => { #[macro_export] macro_rules! $n { () => { u8 } } } } mod b { macro_rules! q { () => { *const u8 } } pub static P: Option<fn(q!())> = None; } mk!(q); static S: q!() = 0; fn main() { let _ = b::P; }
//# r12_enum_and_mod
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } enum E { a } fn f(e: E) { use E::*; } fn main() { static S: a::m!() = 0; }
//# r13_wrapped_crate
macro_rules! w { ($($t:tt)*) => { $($t)* } } w! { mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } use a::m; static S: m!() = 0; fn main() { let _: b::m!() = std::ptr::null(); } }
//# r14_wrapped_std
macro_rules! w { ($($t:tt)*) => { $($t)* } } w! { mod a { macro_rules! vec { () => { u8 } } pub(crate) use vec; } use a::vec; static S: vec!() = 0; } fn main() { }
//# r15_cfg_if_style
macro_rules! cfg_if { (if { $($t:tt)* } else { $($e:tt)* }) => { #[cfg(all())] mod imp { $($t)* } #[cfg(any())] mod imp { $($e)* } } } cfg_if! { if { macro_rules! assert { () => { u8 } } pub(crate) use assert; } else { } } use imp::assert; static S: assert!() = 0; fn main() { }
//# r16_std_in_mod_after_text
mod a { pub fn f() -> Vec<u8> { vec![1] } } macro_rules! vec { ($($t:tt)*) => { 1u8 } } fn main() { let v: Vec<u8> = a::f(); let _: u8 = vec![1]; let _ = v.len(); }
//# r18_use_type_named_as_macro
mod t { pub struct m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } use t::m; mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod g { use crate::a::*; pub static S: m!() = 0; } fn main() { let _ = (m, g::S); let _: b::m!() = std::ptr::null(); }
//# r19_use_type_glob_macro
mod t { pub struct m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } use t::m; use a::*; static S: m!() = 0; fn main() { let _ = m; let _: b::m!() = std::ptr::null(); }
//# r20_use_mod_named_vec
mod t { pub mod vec { pub fn f() {} } } use t::vec; fn main() { vec::f(); let v: Vec<u8> = vec![1]; let _ = v; }
//# r21_std_use_vec_mod
use std::vec; fn main() { let v: vec::Vec<u8> = vec![1]; let _ = v; }
//# r23_std_matches_own
mod b { macro_rules! matches { ($a:expr, $b:pat) => { 1u8 } } pub fn f() -> u8 { matches!(1, 1) } } fn main() { let _: bool = matches!(1, 1); assert!(true); b::f(); }
//# s01_inner_block
macro_rules! m { () => { u8 } } fn main() { { macro_rules! m { () => { *const u8 } } type _T = m!(); } static S: m!() = 0; }
//# s02_if_block
macro_rules! m { () => { u8 } } fn main() { if true { macro_rules! m { () => { *const u8 } } type _T = m!(); } static S: m!() = 0; }
//# s03_closure_block
fn main() { macro_rules! m { () => { u8 } } let c = || { macro_rules! m { () => { *const u8 } } type _T = m!(); }; c(); static S: m!() = 0; }
//# s04_glob_block_earlier
enum E { A, B } mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } use a::m; fn f(e: E) -> u8 { use E::*; match e { A => 1, B => 2 } } fn main() { static S: m!() = 0; let _ = f(E::A); let _ = f(E::B); let _: b::m!() = std::ptr::null(); }
//# s05_name_block_earlier
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } mod f { pub fn f() { use crate::b::m; let _: m!() = std::ptr::null(); } } use a::m; fn main() { static S: m!() = 0; f::f(); }
//# s06_block_use
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } fn main() { use a::m; static S: m!() = 0; let _: b::m!() = std::ptr::null(); }
//# s07_block_use_std
mod b { macro_rules! vec { ($($t:tt)*) => { 1u8 } } pub(crate) use vec; } mod c { pub fn g() -> u8 { crate::b::vec!(1) } } fn main() { use std::collections::*; let v: Vec<u8> = vec![1]; let _ = (v.len(), HashMap::<u8, u8>::new(), c::g()); }
//# s08_std_ptr_addr_of
mod q { macro_rules! pin { ($e:expr) => { 1u8 } } pub(crate) use pin; pub fn f() -> u8 { pin!(3) } } fn main() { let p = std::pin::pin!(async {}); let _: std::pin::Pin<&mut _> = p; q::f(); }
//# s09_std_path_item
macro_rules! addr_of { ($($t:tt)*) => { compile_error!("own addr_of") } } fn main() { let x = 1u8; let p: *const u8 = std::ptr::addr_of!(x); let _ = p; }
//# s10_decl_macro_def_site
#![feature(decl_macro)]
mod a { macro_rules! h { () => { u8 } } pub(crate) use h; pub(crate) macro k() { h!() } } mod b { macro_rules! h { () => { *const u8 } } pub(crate) use h; pub fn g() { let _: h!() = std::ptr::null(); static S: crate::a::k!() = 0; } } fn main() { b::g(); }
//# s11_made_mod_path
macro_rules! mk { ($n:ident, $t:ty) => { mod $n { macro_rules! m { () => { $t } } pub(crate) use m; } } } mk!(a, u8); mk!(b, *const u8); static S: a::m!() = 0; fn main() { let _: b::m!() = std::ptr::null(); }
//# s12_block_mod
mod o { macro_rules! m { () => { *const u8 } } pub(crate) use m; } fn main() { mod i { macro_rules! m { () => { u8 } } pub static S: m!() = 0; pub(super) use m; } static T: i::m!() = 0; let _: o::m!() = std::ptr::null(); }
//# s13_fn_in_impl
macro_rules! m { () => { u8 } } struct Q; impl Q { fn a() { macro_rules! m { () => { *const u8 } } let _: m!() = std::ptr::null(); } fn b() { static S: m!() = 0; } } fn main() { Q::a(); Q::b(); }
//# s14_match_arms
macro_rules! m { () => { u8 } } fn main() { match 1 { 1 => { macro_rules! m { () => { *const u8 } } let _: m!() = std::ptr::null(); } _ => { static S: m!() = 0; } } }
//# s15_expr_macro_def
macro_rules! m { () => { u8 } } macro_rules! d { () => { { macro_rules! m { () => { *const u8 } } let _: m!() = std::ptr::null(); } } } fn main() { d!(); static S: m!() = 0; }
//# s16_exported_in_mod
mod a { #[macro_export] macro_rules! m { () => { u8 } } } mod b { macro_rules! m { () => { *const u8 } } pub static P: Option<fn(m!())> = None; } static S: crate::m!() = 0; fn main() { let _ = b::P; }
//# s17_cfg_attr
#[cfg_attr(all(), macro_use)] mod a { macro_rules! m { () => { u8 } } } mod b { macro_rules! m { () => { *const u8 } } pub static P: Option<fn(m!())> = None; } static S: m!() = 0; fn main() { let _ = b::P; }
//# s18_cfg_attr_export
mod a { #[cfg_attr(all(), macro_export)] macro_rules! m { () => { u8 } } } mod b { macro_rules! m { () => { *const u8 } } pub static P: Option<fn(m!())> = None; } static S: crate::m!() = 0; fn main() { let _ = b::P; }
//# s19_cfg_use
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } #[cfg(any())] use b::m; #[cfg(all())] use a::m; static S: m!() = 0; fn main() { let _: b::m!() = std::ptr::null(); }
//# s20_private_glob
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } mod n { use crate::b::*; pub fn f() { let _: m!() = std::ptr::null(); } } use n::*; use a::*; static S: m!() = 0; fn main() { f(); }
//# s21_private_use
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } mod n { use crate::b::m; pub fn f() { let _: m!() = std::ptr::null(); } } use n::*; use a::*; static S: m!() = 0; fn main() { f(); }
//# s22_std_alias
mod b { macro_rules! println { ($($t:tt)*) => { 1u8 } } pub(crate) use println; pub fn f() -> u8 { println!() } } use std as s; fn main() { let _: () = s::println!("x"); b::f(); }
//# s23_std_reexport
mod x { pub use std::println as p; } mod b { macro_rules! p { () => { 1u8 } } pub fn f() -> u8 { p!() } } use x::p; fn main() { let _: () = p!("x"); b::f(); }
//# s24_macro_use_after
mod a { #[macro_use] pub mod c { macro_rules! m { () => { u8 } } } pub static S: m!() = 0; } macro_rules! m { () => { *const u8 } } fn main() { let _: m!() = std::ptr::null(); }
//# s25_redefine
macro_rules! m { () => { u8 } } static S: m!() = 0; macro_rules! m { () => { *const u8 } } fn main() { let _: m!() = std::ptr::null(); }
//# s26_use_then_text
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; macro_rules! m { () => { *const u8 } } pub fn f() { let _: m!() = std::ptr::null(); } } use a::m; static S: m!() = 0; fn main() { a::f(); }
//# s27_extern_macro_use_std
#[macro_use] extern crate std as st; mod b { macro_rules! vec { ($($t:tt)*) => { 1u8 } } pub fn f() -> u8 { vec!() } } fn main() { let v: Vec<u8> = vec![1]; let w: Vec<u8> = st::vec![1]; let _ = (v, w, b::f()); }
//# s28_dollar_crate
mod a { #[macro_export] macro_rules! h { () => { u8 } } #[macro_export] macro_rules! m { () => { $crate::h!() } } } mod b { macro_rules! h { () => { *const u8 } } pub static P: Option<fn(h!())> = None; pub static S: crate::m!() = 0; } fn main() { let _ = (b::P, b::S); }
//# s29_derive_after
macro_rules! m { () => { u8 } } #[derive(Clone, Debug, PartialEq, Default)] struct Q { a: m!() } fn main() { let q = Q::default(); let _ = q.clone() == q; static S: m!() = 0; }
//# s30_const_block
macro_rules! m { () => { u8 } } const _: () = { macro_rules! m { () => { *const u8 } } type _T = m!(); }; static S: m!() = 0; fn main() { }
//# q06_made_mod_vec
macro_rules! mk { ($n:ident) => { mod $n { macro_rules! vec { () => { *const u8 } } pub(crate) use vec; } } } mk!(a); use a::vec; static S: vec!() = std::ptr::null(); fn main() { } //~ E0277
//# q14_wrapped_vec
macro_rules! w { ($($t:tt)*) => { $($t)* } } w! { mod a { macro_rules! vec { () => { *const u8 } } pub(crate) use vec; } use a::vec; static S: vec!() = std::ptr::null(); } fn main() { } //~ E0277
//# q15_cfg_if_value
macro_rules! mk { ($($t:tt)*) => { $($t)* } } mk! { mod imp { macro_rules! vec { ($($t:tt)*) => { 1u8 } } pub(crate) use vec; } } use imp::vec; fn main() { let _: u8 = vec![1]; }
//# q16_text_after_exported
#[macro_use] mod a { macro_rules! vec { () => { *const u8 } } } static S: vec!() = std::ptr::null(); fn main() { } //~ E0277
//# e1_block_macro_after
macro_rules! m { () => { u8 } } fn main() { { macro_rules! m { () => { *const u8 } } let _: m!() = std::ptr::null(); } let _: m!() = 0; }
//# e2_block_use_before
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } fn main() { let _: m!() = 0; use a::m; { use b::m; let _: m!() = std::ptr::null(); } }
//# e3_made_glob
mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } macro_rules! w { ($($t:tt)*) => { $($t)* } } w! { use a::*; } static S: m!() = 0; fn main() { let _: b::m!() = std::ptr::null(); }
//# e4_text_beats_glob_after
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } use a::m as k; macro_rules! m { () => { *const u8 } } static S: k!() = 0; fn main() { let _: m!() = std::ptr::null(); }
//# e5_macro_use_nested
#[macro_use] mod o { #[macro_use] mod i { macro_rules! m { () => { u8 } } } macro_rules! n { () => { m!() } } } mod x { macro_rules! m { () => { *const u8 } } pub fn f() { let _: m!() = std::ptr::null(); } } static S: m!() = 0; static T: n!() = 0; fn main() { x::f(); }
//# e6_export_root
mod x { #[macro_export] macro_rules! m { () => { u8 } } } mod y { macro_rules! m { () => { *const u8 } } pub fn f() { let _: m!() = std::ptr::null(); } } static S: crate::m!() = 0; fn main() { y::f(); }
//# e7_super_in_block
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; pub mod c { pub fn f() { mod d { macro_rules! m { () => { *const u8 } } pub(super) use m; } let _: super::m!() = 0; let _: d::m!() = std::ptr::null(); } } } fn main() { a::c::f(); }
//# e8_rec_macro
macro_rules! c { () => { 0u8 }; ($a:tt $($t:tt)*) => { c!($($t)*) } } mod z { macro_rules! c { () => { "x" } } pub fn f() -> &'static str { c!() } } fn main() { let _: u8 = c!(a b c); z::f(); }
//# e9_two_undecided_dollar_crate
#[macro_export] macro_rules! p { () => { $crate::q!() } } #[macro_export] macro_rules! q { () => { 1u8 } } mod z { macro_rules! q { () => { "x" } } pub fn f() -> &'static str { q!() } } fn main() { let _: u8 = p!(); z::f(); }
//# g1_decl_inner_hidden
#![feature(decl_macro)]
macro_rules! inner { () => { u8 } } macro dm() { macro_rules! inner { () => { *const u8 } } static P: usize = { let p: inner!() = std::ptr::null(); let _ = p; 0 }; } dm!(); static S: inner!() = 0; fn main() { }
//# g2_decl_use_hidden
#![feature(decl_macro)]
mod a { macro_rules! m { () => { u8 } } pub(crate) use m; } mod b { macro_rules! m { () => { *const u8 } } pub(crate) use m; } use a::m; macro dm() { mod z { use crate::b::m; pub fn f() { let _: m!() = std::ptr::null(); } } } dm!(); static S: m!() = 0; fn main() { }
//# g3_decl_path_def_site
#![feature(decl_macro)]
mod d { pub mod x { macro_rules! m { () => { u8 } } pub(crate) use m; } pub macro dm() { x::m!() } } mod x { macro_rules! m { () => { *const u8 } } pub(crate) use m; } static S: d::dm!() = 0; fn main() { let _: x::m!() = std::ptr::null(); }
//# g4_decl_arg_call_site
#![feature(decl_macro)]
mod d { macro_rules! m { () => { *const u8 } } pub macro dm($n:ident) { $n!() } pub fn f() { let _: m!() = std::ptr::null(); } } macro_rules! m { () => { u8 } } static S: d::dm!(m) = 0; fn main() { d::f(); }
//# g5_decl_use_in_def
#![feature(decl_macro)]
mod d { mod x { macro_rules! m { () => { u8 } } pub(crate) use m; } pub macro dm() { const _: u8 = { use x::m; let v: m!() = 0; v }; } } mod x { macro_rules! m { () => { *const u8 } } pub(crate) use m; } d::dm!(); fn main() { let _: x::m!() = std::ptr::null(); }
//# g6_raw_names
mod a { macro_rules! r#type { () => { u8 } } pub(crate) use r#type; } mod b { macro_rules! r#type { () => { *const u8 } } pub(crate) use r#type as r#dyn; } use a::*; use b::r#dyn; static S: r#type!() = 0; fn main() { let _: r#dyn!() = std::ptr::null(); }
