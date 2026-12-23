// rust-refuse-1223's cure: right programs that each a changed rule refuses, which the other files do not see; rustc 1.99.1's answers
//# h05_ext_other_mod
mod q { extern crate alloc; } mod a { pub mod alloc { pub fn f() {} } } use a::*; use alloc::f; fn main() { f(); }
//# h07_nested_home
mod a { macro_rules! m { () => {} } pub(crate) use m; } mod b { macro_rules! m { () => {} } pub(crate) use m; } mod o { use crate::a::*; use crate::b::*; pub mod i { use crate::a::*; pub fn f() { m!(); } } } fn main() { o::i::f(); }
//# k02_private_glob
mod a { pub fn f() {} } mod b { pub fn f() {} } mod n { use crate::a::*; pub fn g() { f(); } } use n::*; use b::*; fn main() { f(); g(); }
//# k03_private_item
mod n { fn f() {} pub fn g() { f(); } } mod b { pub fn f() {} } use n::*; use b::*; fn main() { f(); g(); }
//# k03b_private_import
mod a { pub fn f() {} } mod n { use crate::a::f; pub fn g() { f(); } } mod b { pub fn f() {} } use n::*; use b::*; fn main() { f(); g(); }
//# k25_unknown_types
#![feature(pin_ergonomics)]
#![allow(incomplete_features)]
struct S<T>(T); impl S<&'static pin const u8> { fn f() {} } impl S<&'static pin mut u8> { fn f() {} } fn main() { }
//# k28_proj_not
trait Tr { type A; } impl Tr for u8 { type A = u16; } struct S<T>(T); impl<T: Tr<A = u32>> S<T> { fn f() {} } impl S<u8> { fn f() {} } fn main() { }
