// rust-refuse-1223: a name two globs bring, or a glob and the prelude (E0659), and what is not ambiguous; rustc 1.99.1's answers
//# m01_two_globs_used
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; fn main() { f(); } //~ E0659
//# m02_not_used
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; fn main() { }
//# m03_same_item
mod a { pub fn f() {} } mod b { pub use crate::a::f; } use a::*; use b::*; fn main() { f(); }
//# m04_type_and_value
mod a { pub struct f { pub x: u8 } } mod b { pub fn f() {} } use a::*; use b::*; fn main() { f(); let _ = f { x: 1 }; }
//# m05_item_shadows
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; fn f() {} fn main() { f(); }
//# m06_import_shadows
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; use a::f; fn main() { f(); }
//# m07_private
mod a { pub fn f() {} } mod b { fn f() {} } use a::*; use b::*; fn main() { f(); }
//# m08_path
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } fn main() { m::f(); } //~ E0659
//# m09_glob_of_amb
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use m::*; fn main() { f(); } //~ E0659
//# m10_import_of_amb
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use m::f; fn main() { } //~ E0659
//# m11_import_of_half_amb
mod a { pub fn f() {} pub struct f { pub x: u8 } } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use m::f; fn main() { let _ = f { x: 1 }; } //~ E0659
//# m12_std
use std::fmt::*; use std::io::*; fn g() -> Result<()> { Ok(()) } fn main() { } //~ E0659
//# m13_std_unused
use std::fmt::*; use std::io::*; fn main() { let _ = stdout(); }
//# m14_std_same
use std::fmt::*; use core::fmt::*; fn g(f: &mut Formatter<'_>) -> Result { Ok(()) } fn main() { }
//# m15_let_plain_static
mod a { pub static s: u8 = 1; } mod b { pub static s: u8 = 2; } use a::*; use b::*; fn main() { let s = 1; } //~ E0659
//# m16_let_plain_fn
mod a { pub fn s() {} } mod b { pub fn s() {} } use a::*; use b::*; fn main() { let s = 1; let _ = s; } //~ E0659
//# m17_let_param
mod a { pub fn s() {} } mod b { pub fn s() {} } use a::*; use b::*; fn g(s: u8) -> u8 { s } fn main() { g(1); } //~ E0659
//# m18_local_over
mod a { pub fn s() {} } mod b { pub fn s() {} } use a::*; use b::*; fn main() { let mut s = 1; s += 1; let _ = s; }
//# m19_mod_ambiguous
mod a { pub mod n { pub fn f() {} } } mod b { pub mod n { pub fn f() {} } } use a::*; use b::*; fn main() { n::f(); } //~ E0659
//# m20_use_mod_ambiguous
mod a { pub mod n { pub fn f() {} } } mod b { pub mod n { pub fn f() {} } } use a::*; use b::*; use n::f; fn main() { f(); } //~ E0659
//# m21_generic_param_over
mod a { pub struct T; } mod b { pub struct T; } use a::*; use b::*; fn g<T>(t: T) -> T { t } fn main() { g(1); }
//# m22_enum_variants
enum A { X, Y } enum B { X, Z } use A::*; use B::*; fn main() { let _ = X; } //~ E0659
//# m23_enum_variants_unused
enum A { X, Y } enum B { X, Z } use A::*; use B::*; fn main() { let _ = (Y, Z); match A::X { A::X => {} _ => {} } }
//# m24_enum_match
enum A { X, Y } enum B { X, Z } use A::*; use B::*; fn main() { match A::X { X => {} Y => {} } } //~ E0659
//# m25_block_globs
mod a { pub fn f() {} } mod b { pub fn f() {} } fn main() { use a::*; use b::*; f(); } //~ E0659
//# m26_block_over_module
mod a { pub fn f() {} } mod b { pub fn f() {} } use b::*; fn main() { use a::*; f(); }
//# m27_prelude
mod a { pub enum Option { None } } use a::*; fn main() { let _: Option = Option::None; }
//# m28_super_glob
mod a { pub fn f() {} } fn f() {} mod c { use super::*; use super::a::*; pub fn g() { f(); } } fn main() { c::g(); } //~ E0659
//# m29_super_glob_private_ok
mod a { fn f() {} } fn f() {} mod c { use super::*; use super::a::*; pub fn g() { f(); } } fn main() { c::g(); }
//# m31_trait_named
mod a { pub trait T { fn m(&self) {} } } mod b { pub trait T { fn n(&self) {} } } use a::*; use b::*; impl T for u8 {} fn main() { } //~ E0659
//# m32_three_same_and_diff
mod a { pub fn f() {} } mod b { pub use crate::a::f; } mod c { pub fn f() {} } use a::*; use b::*; use c::*; fn main() { f(); } //~ E0659
//# m33_glob_twice
mod a { pub fn f() {} } use a::*; use a::*; fn main() { f(); }
//# m34_const_pattern
mod a { pub const K: u8 = 1; } mod b { pub const K: u8 = 2; } use a::*; use b::*; fn main() { match 1u8 { K => {} _ => {} } } //~ E0659
//# m35_glob_vis
mod a { pub fn f() {} } mod m { use crate::a::*; pub fn g() { f() } } mod b { pub fn f() {} } use m::*; use b::*; fn main() { f(); g(); }
//# m36_self_path
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; mod z { pub fn k() { crate::f(); super::f(); } } fn main() { self::f(); z::k() } //~ E0659 E0659 E0659
//# m37_import_rename
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use m::f as h; fn main() { h(); } //~ E0659 E0659
//# m38_import_shadow_item
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; pub fn f() {} } use m::f; fn main() { f(); }
//# m39_glob_std_mod
mod a { pub mod std { pub fn f() {} } } use a::*; fn main() { std::f(); }
//# m40_glob_std_mod_import
mod a { pub mod std { pub fn f() {} } } use a::*; use std::f; fn main() { f(); } //~ E0659
//# m41_glob_std_mod_unused
mod a { pub mod std { pub fn f() {} } } use a::*; fn main() { }
//# m42_glob_std_path_std
mod a { pub mod std { pub fn f() {} } } use a::*; fn main() { let _ = std::f(); let _: Vec<u8> = vec![]; println!("x"); }
//# m43_struct_lit
mod a { pub struct S { pub x: u8 } } mod b { pub struct S { pub x: u8 } } use a::*; use b::*; fn main() { let _ = S { x: 1 }; } //~ E0659
//# m44_struct_pat_type
mod a { pub struct S { pub x: u8 } } mod b { pub struct S { pub x: u8 } } use a::*; use b::*; fn g(s: &S) { let S { x } = s; } fn main() { } //~ E0659 E0659
//# m45_const_arg
mod a { pub const N: usize = 1; } mod b { pub const N: usize = 1; } use a::*; use b::*; struct Q<const K: usize>; fn main() { let _: Q<N>; let _ = [0u8; N]; } //~ E0659 E0659
//# m46_ref_ident
mod a { pub fn s() {} } mod b { pub fn s() {} } use a::*; use b::*; fn main() { let ref s = 1; let _ = s; }
//# m47_glob_std_ctor
use std::collections::*; use std::cell::*; fn main() { let _ = HashMap::<u8, Cell<u8>>::new(); }
//# m48_hash_map_entry
use std::collections::hash_map::*; use std::collections::btree_map::*; fn main() { let _: Entry<u8, u8>; } //~ E0659
//# m49_std_prelude
use std::prelude::v1::*; use std::io::prelude::*; fn main() { let _ = Some(1); let _ = Vec::<u8>::new(); }
//# m50_std_own
mod a { pub struct Vec; } use a::*; use std::vec::*; fn main() { let _ = Vec; }
//# m51_foreign_types
mod a { unsafe extern "C" { pub fn puts(p: *const u8) -> i32; } } mod b { unsafe extern "C" { pub fn puts(p: *const u8) -> i32; } } use a::*; use b::*; fn main() { unsafe { puts(core::ptr::null()); } } //~ E0659
//# m52_vis_path
mod a { pub(self) fn f() {} pub mod q { pub(super) fn f() {} } } mod b { pub fn f() {} } use a::*; use a::q::*; use b::*; fn main() { f(); }
//# m53_derive_generic
mod a { #[derive(Clone)] pub struct S; } mod b { #[derive(Clone)] pub struct S; } use a::*; use b::*; fn main() { let _ = S; } //~ E0659
//# m54_alias_same_type
mod a { pub type T = u8; } mod b { pub type T = u8; } use a::*; use b::*; fn main() { let _: T = 1; } //~ E0659
//# m55_extern_crate
mod a { pub use std::collections as c; } mod b { pub use std::collections as c; } use a::*; use b::*; fn main() { let _ = c::HashMap::<u8, u8>::new(); }
//# m56_macro_made
macro_rules! mk { ($n:ident) => { mod $n { pub fn f() {} } } } mk!(a); mk!(b); use a::*; use b::*; fn main() { f(); } //~ E0659
//# m57_macro_made_shadow
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; macro_rules! mk { () => { fn f() {} } } mk!(); fn main() { f(); }
//# m59_use_group
mod a { pub fn f() {} } mod b { pub fn f() {} } use {a::*, b::*}; fn main() { f(); } //~ E0659
//# m60_nested_unused
mod a { pub fn f() {} pub fn g() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use m::*; fn main() { g(); }
//# m61_amb_vs_clean
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use m::*; use a::*; fn main() { f(); } //~ E0659
//# m62_clean_vs_amb
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use a::*; use m::*; fn main() { f(); } //~ E0659
//# m63_cycle
mod a { pub use super::*; pub fn f() {} } mod b { pub use super::*; } use a::*; use b::*; fn main() { f(); }
//# m64_cycle2
mod a { pub use super::b::*; pub fn f() {} } mod b { pub use super::a::*; pub fn g() {} } use a::*; use b::*; fn main() { f(); g(); }
//# m65_ty_vs_mod
mod a { pub mod n {} } mod b { pub struct n; } use a::*; use b::*; fn main() { let _ = n; }
//# m66_tuple_struct_priv
mod a { pub struct n(u8); } mod b { pub fn n() {} } use a::*; use b::*; fn main() { n(); }
//# m67_tuple_struct_pub
mod a { pub struct n(pub u8); } mod b { pub fn n() {} } use a::*; use b::*; fn main() { n(); } //~ E0659
//# n01_glob_prelude_enum
mod a { pub enum Option { None } } use a::*; use Option::None; fn main() { } //~ E0659
//# n02_glob_prelude_mod_prim
mod a { pub mod u8 { pub fn f() {} } } use a::*; use u8::f; fn main() { } //~ E0659
//# n03_block_glob_outer
mod a { pub mod n { pub fn f() {} } } mod n { pub fn f() {} } fn main() { use a::*; use n::f; f(); } //~ E0659
//# n04_block_item_outer
mod a { pub mod n { pub fn f() {} } } mod n { pub fn f() {} } fn main() { use a::n; use n::f; f(); }
//# n05_own_item_std
mod std { pub fn f() {} } use std::f; fn main() { f(); }
//# n07_glob_std_self
mod a { pub mod std { pub fn f() {} } } use a::*; use self::std::f; fn main() { f(); }
//# n08_glob_std_same
mod a { pub use std; } use a::*; use std::fmt; fn main() { }
//# n09_glob_single
mod a { pub fn drop() {} } use a::*; use drop as d; fn main() { d(); } //~ E0659
//# n10_glob_single_vec
mod a { pub struct Vec; } use a::*; use Vec as V; fn main() { } //~ E0659
//# n11_glob_single_no_outer
mod a { pub struct Q; } use a::*; use Q as V; fn main() { }
//# n12_glob_std_nested_use
mod a { pub mod core { pub fn f() {} } } use a::*; use core::{f, f as g}; fn main() { f(); } //~ E0659
//# n13_glob_std_glob
mod a { pub mod std { pub fn f() {} } } use a::*; use std::*; fn main() { } //~ E0659
//# n14_vis_std
mod a { mod std { pub fn f() {} } } use a::*; use std::fmt; fn main() { }
//# n15_glob_alloc
mod a { pub mod alloc { pub fn f() {} } } use a::*; use alloc::f; fn main() { f(); }
//# n16_glob_alloc_extern
extern crate alloc as q; mod a { pub mod alloc { pub fn f() {} } } use a::*; use alloc::f; fn main() { f(); }
//# n17_macro_glob_glob
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::*; use b::*; m!(); fn main() { } //~ E0659
//# n18_macro_textual_vs_path
mod a { macro_rules! m { () => {} } pub(crate) use m; } macro_rules! m { () => { } } use a::m; m!(); fn main() { }
//# n19_macro_glob_vs_std
mod a { macro_rules! vec { () => { 1 } } pub(crate) use vec; } use a::*; fn main() { let _ = vec!(); } //~ E0659
//# n20_macro_import_vs_std
mod a { macro_rules! vec { () => { 1 } } pub(crate) use vec; } use a::vec; fn main() { let _ = vec!(); }
//# n21_macro_textual_vs_std
macro_rules! vec { () => { 1 } } fn main() { let _ = vec!(); }
//# n22_macro_textual_vs_glob
mod a { macro_rules! m { () => {} } pub(crate) use m; } use a::*; macro_rules! m { () => { } } m!(); fn main() { }
//# n23_macro_path
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } mod c { pub(crate) use crate::a::*; pub(crate) use crate::b::*; } c::m!(); fn main() { } //~ E0659
//# n24_macro_unused
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::*; use b::*; fn main() { }
//# n25_macro_glob_println
mod a { macro_rules! println { ($($t:tt)*) => { 1 } } pub(crate) use println; } use a::*; fn main() { println!("a"); } //~ E0659
//# n28_macro_expanded_item_import
mod n { pub fn f() {} } mod a { macro_rules! mk { () => { pub mod n { pub fn f() {} } } } mk!(); } use a::*; fn main() { n::f(); }
//# n30_glob_vs_expanded_use
mod a { pub fn f() {} } mod m { pub use crate::a::*; macro_rules! mk { () => { pub fn f() {} } } mk!(); } use m::f; fn main() { f(); }
//# n31_user_macro_same
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { pub(crate) use crate::a::m; } use a::*; use b::*; m!(); fn main() { }
//# n32_macro_export_vs_glob
mod a { macro_rules! m { () => {} } pub(crate) use m; } use a::*; mod z { #[macro_export] macro_rules! m { () => {} } } m!(); fn main() { }
//# n33_textual_same_as_path
macro_rules! m { () => {} } pub(crate) use m; m!(); fn main() { crate::m!(); }
//# n34_textual_child
macro_rules! m { () => {} } mod c { macro_rules! m { () => { } } m!(); } pub(crate) use m; fn main() { m!(); }
//# n35_textual_child_glob
macro_rules! m { () => {} } pub(crate) use m; mod c { use super::*; macro_rules! m { () => { } } m!(); } fn main() { m!(); }
//# n38_derive_helper
mod a { macro_rules! m { () => {} } pub(crate) use m; } use a::m; fn main() { macro_rules! m { () => {} } m!(); }
//# n39_std_macro_import
use std::println as p; macro_rules! p { ($($t:tt)*) => {} } fn main() { p!("x"); }
//# n40_std_vec_import
use std::vec; fn main() { let _ = vec![1]; }
//# n41_prelude_macro_glob_std
use std::*; fn main() { let _ = vec![1]; println!("a"); assert!(true); }
//# n42_core_glob
use core::*; fn main() { println!("a"); assert!(true); }
//# n43_core_std_globs
use core::*; use std::*; fn main() { let _ = mem::size_of::<u8>(); assert!(true); let _ = fmt::Error; } //~ E0659
//# n44_core_std_panic
use core::*; fn main() { panic!("a"); }
//# q01_allow_mix
#![allow(ambiguous_glob_imports)]
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use a::*; use m::*; fn main() { f(); } //~ E0659
//# q02_allow_mix2
#![allow(ambiguous_glob_imports)]
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; } use m::*; use a::*; fn main() { f(); } //~ E0659
//# q03_allow_plain
#![allow(ambiguous_glob_imports)]
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; fn main() { f(); } //~ E0659
//# q04_one_glob_private
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { use crate::a::*; pub use crate::b::*; } fn main() { m::f(); } //~ E0659
//# q05_one_glob_private2
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; use crate::b::*; } fn main() { m::f(); } //~ E0659
//# q08_field_shorthand
mod a { pub fn x() {} } mod b { pub fn x() {} } use a::*; use b::*; struct S { x: u8 } fn main() { let S { x } = S { x: 1 }; } //~ E0659
//# q09_closure_for
mod a { pub fn x() {} } mod b { pub fn x() {} } use a::*; use b::*; fn main() { for x in 0..1 {} let c = |x: u8| 1; } //~ E0659 E0659
//# q10_trait_param
mod a { pub fn x() {} } mod b { pub fn x() {} } use a::*; use b::*; trait T { fn f(x: u8); } fn main() { }
//# q11_vis_path
mod a { pub mod n { } } mod b { pub mod n { } } mod m { pub use crate::a::*; } use a::*; use m::*; use n as k; fn main() { }
//# q12_assoc
mod a { pub struct S; impl S { pub fn n() {} } } mod b { pub struct S; } use a::*; use b::*; fn main() { S::n(); } //~ E0659
//# q13_qself
mod a { pub trait T { fn n() {} } impl T for u8 {} } mod b { pub trait T { } } use a::*; use b::*; fn main() { <u8 as T>::n(); } //~ E0659
//# q14_bound
mod a { pub trait T { fn n() {} } impl T for u8 {} } mod b { pub trait T { } } use a::*; use b::*; fn g<X: T>(x: X) {} fn main() { } //~ E0659
//# q15_dyn
mod a { pub trait T { fn n(&self) {} } } mod b { pub trait T { } } use a::*; use b::*; fn g(x: &dyn T) {} fn main() { } //~ E0659
//# q16_macro_path
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; macro_rules! c { () => { f() } } fn main() { c!(); } //~ E0659
//# q17_macro_path_arg
mod a { pub fn f() {} } mod b { pub fn f() {} } use a::*; use b::*; macro_rules! c { ($e:expr) => { $e } } fn main() { c!(f()); println!("{:?}", f()); } //~ E0659 E0659
//# q18_fmt_inline
mod a { pub const K: u8 = 1; } mod b { pub const K: u8 = 1; } use a::*; use b::*; fn main() { println!("{K}"); } //~ E0659
//# q19_import_group
mod a { pub fn f() {} } mod b { pub fn f() {} } mod m { pub use crate::a::*; pub use crate::b::*; pub fn g() {} } use m::{g, f}; fn main() { } //~ E0659
//# q20_import_prefix_group
mod a { pub mod n { pub fn f() {} pub fn g() {} } } mod b { pub mod n { } } use a::*; use b::*; use n::{g, f}; fn main() { } //~ E0659
//# q21_reexport_std
mod a { pub use std::fmt::Error; } mod b { pub use core::fmt::Error; } use a::*; use b::*; fn main() { let _ = Error; }
//# q22_std_mods_same
use std::sync::*; use std::rc::*; fn main() { let _: Option<Weak<u8>> = None; } //~ E0659
//# q23_std_real1
use std::sync::*; use std::rc::*; use std::cell::*; use std::collections::*; use std::fmt::*; use std::time::*; use std::thread::*; use std::string::*; use std::vec::*;
fn main() { let _ = Rc::new(RefCell::new(HashMap::<u8, String>::new())); let _ = Mutex::new(Vec::<u8>::new()); let _ = Duration::from_secs(1); let _ = Arc::new(1); spawn(|| {}); }
//# q24_std_real2
use std::io::*; use std::fs::*; use std::path::*; use std::env::*; fn main() { let _ = File::open("x"); let _ = Path::new("x"); let _ = args(); let _ = stdin(); }
//# q25_std_ptr_mem
use std::ptr::*; use std::mem::*; fn main() { let mut a = 1u8; let mut b = 2u8; swap(&mut a, &mut b); } //~ E0659
//# q26_std_ptr_mem2
use std::ptr::*; use std::mem::*; fn main() { let _ = null::<u8>(); let _ = size_of::<u8>(); let _ = align_of::<u8>(); drop(1); }
//# q27_std_ops_cmp
use std::ops::*; use std::cmp::*; use std::iter::*; use std::convert::*; use std::default::*; use std::hash::*; use std::borrow::*; fn main() { let _ = 1u8.add(2); let _ = max(1, 2); let _: Ordering = Ordering::Less; let _ = repeat(1); }
//# q28_std_ordering
use std::sync::atomic::*; use std::cmp::*; fn main() { let a = AtomicU8::new(1); a.load(Ordering::SeqCst); } //~ E0659
//# q29_std_os
use std::os::raw::*; use std::ffi::*; fn main() { let _: c_int = 1; let _: c_char = 1; } //~ E0659 E0659
//# q30_std_core
use core::ptr::*; use std::ptr::*; use core::ffi::*; use std::os::raw::*; fn main() { let _: c_int = 1; let _ = null::<u8>(); let _: *const c_void = null(); } //~ E0659 E0659
//# q31_std_arch
use std::arch::x86_64::*; use std::arch::asm; fn main() { unsafe { let _ = _mm_setzero_si128(); } }
//# q32_simd
use core::num::*; use core::str::*; use core::slice::*; use core::char::*; fn main() { let _ = from_utf8(b"a"); let _ = NonZeroU8::new(1); }
//# q34_iter_slice
use core::iter::*; use core::slice::*; fn g(x: Iter<'_, u8>) {} fn main() { }
//# q35_block_let
mod a { pub const K: u8 = 1; } mod b { pub const K: u8 = 1; } fn main() { use a::*; use b::*; let K = 1; } //~ E0659
//# q36_outer_shadow_glob
mod a { pub mod n { pub fn f() {} } } fn main() { use a::*; mod n { pub fn f() {} } n::f(); }
//# q37_super_two
mod a { pub fn f() {} pub mod c { pub fn f() {} pub mod d { use super::*; use super::super::*; pub fn k() { f() } } } } fn main() { a::c::d::k(); } //~ E0659
//# q38_super_two_unused
mod a { pub fn f() {} pub mod c { pub fn f() {} pub mod d { use super::*; use super::super::*; pub fn k() { } } } } fn main() { a::c::d::k(); }
//# q39_super_super_reach
mod a { pub fn f() {} pub mod c { use super::*; pub mod d { use super::*; use super::super::*; pub fn k() { f() } } } } fn main() { a::c::d::k(); }
//# q40_mod_name_self
mod a { pub mod a { pub fn f() {} } } use a::*; fn main() { a::a::f(); }
//# q41_mod_name_self_import
mod a { pub mod a { pub fn f() {} } } mod z { use super::a::*; use a::f; pub fn k() { f() } } fn main() { z::k(); }
//# q42_cfg_dup
#[cfg(any())] mod a { pub fn f() {} } #[cfg(all())] mod a { pub fn f() {} } mod b { pub use super::a::f; } use a::*; use b::*; fn main() { f(); }
//# q43_test_item
mod a { #[test] fn f() {} pub fn g() {} } mod b { pub fn f() {} } use a::*; use b::*; fn main() { f(); }
//# q44_enum_alias
mod a { pub enum E { X } pub use self::E::*; } mod b { pub use super::a::E as F; pub use super::a::E::X; } use a::*; use b::*; fn main() { let _ = X; let _: F = E::X; }
//# w01_macro20_two
#![feature(decl_macro)]
mod a { pub macro m() {} } mod b { pub macro m() {} } use a::*; use b::*; m!(); fn main() { } //~ E0659
//# w02_macro20_fn
#![feature(decl_macro)]
mod a { pub macro m() { 1 } } mod b { pub macro m() { 2 } } use a::*; use b::*; fn main() { let _ = m!(); } //~ E0659
//# w03_one_private
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } use m; } use a::*; use b::*; m!(); fn main() { }
//# w04_block_import
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::*; use b::*; fn main() { use a::m; m!(); }
//# w05_block_glob
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::*; use b::*; fn main() { macro_rules! m { () => {} } m!(); }
//# w06_import_over
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::*; use b::*; use b::m; fn main() { m!(); }
//# w08_nested_mod
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } mod z { use super::a::*; use super::b::*; pub fn f() { m!(); } } mod y { use super::a::*; pub fn f() { m!(); } } fn main() { z::f(); y::f(); } //~ E0659
//# w09_nested_path
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::*; use b::*; mod z { pub fn f() { crate::m!(); super::m!(); } } fn main() { z::f(); } //~ E0659 E0659
//# w10_macro_use
#[macro_use] mod c { macro_rules! m { () => {} } } mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } fn main() { }
//# w13_std_reexport
mod a { pub use std::println; pub use std::vec; } use a::*; fn main() { println!("{:?}", vec![1]); }
//# w15_fn_and_macro
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { pub fn m() {} } use a::*; use b::*; fn main() { m!(); m(); }
//# w16_through_macro_arg
mod a { macro_rules! m { () => { 1 } } pub(crate) use m; } mod b { macro_rules! m { () => { 1 } } pub(crate) use m; } use a::*; use b::*; fn main() { let _ = vec![m!()]; } //~ E0659
//# w18_export
mod a { #[macro_export] macro_rules! m { () => {} } } mod b { pub use crate::m; } mod c { pub use crate::m; } mod z { use super::b::*; use super::c::*; pub fn f() { m!(); } } fn main() { z::f(); m!(); }
//# w19_no_std_vec
#![no_std]
#![no_main]
mod a { macro_rules! vec { () => { 1 } } pub(crate) use vec; } use a::*; #[panic_handler] fn p(_: &core::panic::PanicInfo) -> ! { loop {} } fn g() { let _ = vec!(); }
//# w20_no_std_assert
#![no_std]
#![no_main]
mod a { macro_rules! assert { () => { 1 } } pub(crate) use assert; } use a::*; #[panic_handler] fn p(_: &core::panic::PanicInfo) -> ! { loop {} } fn g() { let _ = assert!(); } //~ E0659
//# w21_std_glob_debug
mod a { macro_rules! debug_assert { ($e:expr) => { 1 } } pub(crate) use debug_assert; } mod z { use crate::a::debug_assert; pub fn f() { let _ = debug_assert!(1); } } fn main() { debug_assert!(true); z::f(); }
//# w22_same_name_priv_mods
mod a { macro_rules! m { () => { 1 } } pub fn f() -> u8 { m!() } } mod b { macro_rules! m { () => { 2 } } pub fn g() -> u8 { m!() } } use a::*; use b::*; fn main() { f(); g(); }
//# w25_std_asm
mod a { macro_rules! asm { () => {} } pub(crate) use asm; } use a::*; fn main() { asm!(); }
//# w26_std_matches_try
mod a { macro_rules! todo { () => {} } pub(crate) use todo; macro_rules! hello { () => {} } pub(crate) use hello; } use a::*; fn main() { hello!(); }
//# w07_renamed
mod a { macro_rules! m { () => {} } pub(crate) use m as k; } mod b { macro_rules! m { () => {} } pub(crate) use m as k; } use a::*; use b::*; fn main() { k!(); } //~ E0659
//# w12_std_vec_child
mod a { macro_rules! vec { () => { 1 } } pub(crate) use vec; } mod z { use super::a::*; pub fn f() { let _ = vec!(); } } fn main() { let _ = vec![1]; z::f(); } //~ E0659
