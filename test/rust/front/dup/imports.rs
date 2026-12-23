// rust-dup-1222: an import against an import (E0252), an item (E0255) and an extern crate (E0254); an extern crate against an
// extern crate (E0259) and an item (E0260)
#![allow(dead_code, unused_imports)]
extern crate alloc;
extern crate core as alloc; //~ E0259
extern crate core as kore;
struct kore; //~ E0260
mod a { pub struct baz; pub fn f() {} pub trait alloc {} pub mod n {} }
mod b { pub mod baz {} pub fn f() {} }
use a::alloc; //~ E0254
use a::baz;
use b::baz; //~ E0252
use a::f;
use b::f; //~ E0252
use a::{n, n as other};
use b::baz as n; //~ E0252
mod c {
    use super::a::f;
    pub fn f() {} //~ E0255
    use core::fmt;
    use core::{cell::Cell, fmt::{self, Debug}}; //~ E0252
    struct Debug; //~ E0255
}
mod d {
    pub fn f() {}
    use super::a::f; //~ E0255
    type Z = u8;
    use super::a::baz as Z; //~ E0255
}
fn main() {
    use a::f;
    use b::f; //~ E0252
    use a::n as q;
    mod q {} //~ E0255
}
