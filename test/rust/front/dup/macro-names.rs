// rust-front-left-1223: a macro's name given twice in a module (an import, a `macro` item, #[macro_export]: E0255, E0252, E0428) and the
// injected `extern crate std` of edition 2015 (E0260, E0254, E0259), wrong and right, rustc 1.99.1's answers
//# e01_export_import
mod a { pub fn f() {} #[macro_export] macro_rules! m { () => {} } } mod b { macro_rules! q { () => {} } pub(crate) use q; } use b::q as m; fn main() {} //~ E0255
//# e02_export_twice
#[macro_export] macro_rules! m { () => {} } mod a { #[macro_export] macro_rules! m { () => {} } } fn main() {} //~ E0428
//# e03_export_macro20
#![feature(decl_macro)]
#[macro_export] macro_rules! m { () => {} } macro m() {} fn main() {} //~ E0428
//# e04_export_vs_textual_ok
#[macro_export] macro_rules! m { () => {} } mod a { macro_rules! m { () => {} } } mod b { pub fn m() {} } use b::m; fn main() {}
//# e05_export_glob_ok
mod b { macro_rules! m { () => { 1 } } pub(crate) use m; } use b::*; mod c { #[macro_export] macro_rules! m { () => { 2 } } } fn main() {}
//# e06_std2015
// rf: edition 2015
mod std {} fn main() {} //~ E0260
//# e07_std2015_use
// rf: edition 2015
mod a { pub mod x {} } use a::x as std; fn main() {} //~ E0254
//# e08_std2021_ok
// rf: edition 2021
mod std {} fn main() {}
//# e09_std2015_nested_ok
// rf: edition 2015
mod a { mod std {} } fn std() {} fn main() {}
//# e10_std2015_struct
// rf: edition 2015
struct std; fn main() {} //~ E0260
//# e20_std2015_extern
// rf: edition 2015
extern crate std; fn main() {} //~ E0259
//# e21_core2015_nostd
// rf: edition 2015
#![no_std]
mod core {} fn main() {} //~ E0260
//# e22_std2015_nostd_ok
// rf: edition 2015
#![no_std]
mod std {} #[panic_handler] fn p(_: &core::panic::PanicInfo) -> ! { loop {} } fn main() {}
//# e23_core2015_ok
// rf: edition 2015
mod core {} fn main() {}
//# e24_std2015_rename
// rf: edition 2015
extern crate core as std; fn main() {} //~ E0259
//# e25_std2015_use_self
// rf: edition 2015
use std::fmt; use std; fn main() {} //~ E0254
//# e30_export_reuse_root
#[macro_export] macro_rules! m { () => {} } pub(crate) use m; fn main() {} //~ E0255
//# e31_export_reuse_mod_ok
mod a { #[macro_export] macro_rules! m { () => {} } pub use m; } fn main() {}
//# e32_two_macro_imports
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } use a::m; use b::m; fn main() {} //~ E0252
//# e33_two_same_macro
mod a { macro_rules! m { () => {} } pub(crate) use m; } use a::m; use a::m; fn main() {} //~ E0252
//# e34_macro_vs_item_ok
mod a { macro_rules! m { () => {} } pub(crate) use m; } use a::m; fn m() {} mod n { macro_rules! k { () => {} } pub(crate) use k; pub fn k() {} } fn main() {} //~ E0255
//# e35_macro20_import
#![feature(decl_macro)]
mod a { macro_rules! m { () => {} } pub(crate) use m; } macro m() {} use a::m; fn main() {} //~ E0255
//# e36_textual_import_ok
mod a { macro_rules! m { () => {} } pub(crate) use m; } macro_rules! m { () => {} } use a::m as k; fn main() { m!(); k!(); }
//# e37_textual_same_name_ok
mod a { macro_rules! m { () => {} } pub(crate) use m; } macro_rules! m { () => {} } use a::m; fn main() {}
//# e38_std_macro_import
#[macro_export] macro_rules! vec { () => {} } use std::vec; fn main() {} //~ E0255
//# e39_std_macro_import2
mod a { macro_rules! vec { () => {} } pub(crate) use vec; } use a::vec; use std::vec; fn main() {} //~ E0252
//# e40_std_macro_ok
#[macro_export] macro_rules! println { () => {} } fn main() { println!(); }
//# e41_import_fn_vs_export_ok
mod a { pub fn m() {} } use a::m; #[macro_export] macro_rules! m { () => {} } fn main() {}
//# e42_export_path_self
mod a { #[macro_export] macro_rules! m { () => {} } } use crate::m as n; pub use crate::m; fn main() {} //~ E0255
//# e43_block
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } fn main() { use a::m; use b::m; } //~ E0252
//# e44_private_other
mod a { macro_rules! m { () => {} } use m; pub fn m() {} } use a::m; #[macro_export] macro_rules! m { () => {} } fn main() {} //~ E0255
