// rust-front-left-1223: a macro's name by its scopes, legal programs (rustc 1.99.1 accepts each); b51 of test/core/k2/probes says which macro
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
