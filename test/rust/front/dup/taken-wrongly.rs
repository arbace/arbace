// rust-refuse-1223's cure: an import that brings nothing (E0432), a glob's item taken for it before; and a cycle of types; rustc 1.99.1's answers
//# e01_nothing_glob
mod z { pub fn f() {} } mod n { } use z::*; use n::f; fn main() { f(); } //~ E0432
//# e02_nothing_chain
mod z { pub fn f() {} } mod n { } mod a { pub use crate::z::*; pub use crate::b::f; } mod b { pub use crate::n::f; } fn main() { a::f(); } //~ E0432
//# e03_circle
mod a { pub use crate::b::f; } mod b { pub use crate::a::f; } fn main() { a::f(); } //~ E0432
//# m1_scc
use std::cell::Cell; struct A { b: Option<Box<B>>, p: *const u8 } struct B { a: Option<Box<A>> } static S: Option<A> = None; static T: Option<B> = None; static U: Cell<u8> = Cell::new(1); fn main() { } //~ E0277 E0277 E0277
