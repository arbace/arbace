// rf: edition 2015
// rust-dup-1222: edition 2015's nameless parameters, and a name given twice there too
#![allow(dead_code)]
mod b { pub fn f() {} pub fn f() {} } //~ E0428
trait T { fn m(u8, u8); fn n(&self, _: u8, _: u8) {} }
fn main() {}
