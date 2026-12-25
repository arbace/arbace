//# regions-accepted-16
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: a binder within a binder: such a crate's pointers are not asked
fn eat<T>(t: T) {}
fn m(f: for<'x> fn(fn(&'x u8)) , g: fn(&u8)) { f(g); }
fn n(f: for<'x> fn(Box<dyn Fn(&'x u8) + 'x>)) { f(Box::new(|x| {})); }
fn o(f: for<'x> fn(&'x u8) -> Box<dyn Fn() -> &'x u8 + 'x>) { let y = 1; eat(f(&y)()); }
fn main() {}
