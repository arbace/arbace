//# taken-loans
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
use std::{cell::Cell, collections::HashMap, fmt::Debug};
fn eat<T>(t: T) {}
fn keep(x: &'static i32) {}
struct R<'a> { x: &'a i32 }
// a closure's tail given to a known type: whether it borrows the variable or what the variable points to
fn d1<'a>(b: &'a str) -> Box<dyn Fn() -> &'a str + 'a> { Box::new(|| b) } //~ E0373
// a lifetime written inside a body
fn e6(x: &i32) { let v = Vec::<&'static i32>::from([x]); } //~ E0521
fn e7() { let x = 1; eat::<&'static i32>(&x); } //~ E0597
fn e8(x: &i32) { let y = x as &'static i32; } //~ codeless
fn e9<'a>(x: &i32) -> R<'a> { let r = R::<'a> { x }; panic!() } //~ E0621
fn main() {}
// a projection that must outlive a lifetime
trait Tr { type O; fn mk(&self) -> Self::O; }
fn p1<T: Tr>(t: T) -> Box<dyn std::any::Any> { let o = t.mk(); Box::new(o) } //~ E0310
fn p2<'a, T: Tr>(t: T, x: &'a u8) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(t.mk()) } //~ E0309
// an object made one of its trait's own trait; a `fn` pointer whose own binder must hold
trait Ev<E> { fn g(&self) -> E; }
trait Su<E>: Ev<E> {}
fn u1<'a>(x: Box<dyn Su<&'a u8>>) -> Box<dyn Ev<&'static u8>> { x } //~ codeless
fn u2<'a>(f: fn(&'a u8)) -> for<'x> fn(&'x u8) { f } //~ E0308
fn u3(f: for<'x, 'y> fn(&'x u8, &'y u8) -> &'x u8) -> for<'x, 'y> fn(&'x u8, &'y u8) -> &'y u8 { f } //~ E0308
// what a `fn` pointer with a binder of its own gives back
fn u4(f: fn(&u8) -> &u8) { let r; { let x = 1; r = f(&x); } eat(r); } //~ E0597
// the result of a type parameter's own clause
fn v4<K: for<'x> Fn(&'x u8) -> &'x u8>(k: K) -> u8 { let r; { let z = 1; r = k(&z); } *r } //~ E0597
// a function whose signature lends, given to a library's: what it gives back is known by a projection of its type
fn first(s: &str) -> &str { s }
fn v5<'a, 'b>(v: &[&'b str], x: &'a str) -> Vec<&'a str> { v.iter().copied().map(first).collect() } //~ codeless
//# taken-elided-object
// rf: lines
// rf: taken
trait Ga<'a, T> { fn g(&self) -> &'a str; }
fn b(x: Box<dyn Ga<'_, i32> + '_>) -> &str { x.g() } //~ E0106
fn c(x: &dyn Ga<'_, i32>) -> &str { x.g() } //~ E0106
fn main() {}
