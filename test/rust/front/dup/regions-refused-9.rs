//# regions-refused-9
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: lifetimes that a path, a cast and a struct's name write, projections that must outlive one, an object made its supertrait's, a `fn` pointer's own `for<'x>`
use std::{fmt::Debug, any::Any};
fn eat<T>(t: T) {}
struct R<'a> { x: &'a i32 }
fn e6(x: &i32) { let v = Vec::<&'static i32>::from([x]); } //~ E0521
fn e7() { let x = 1; eat::<&'static i32>(&x); } //~ E0597
fn e8(x: &i32) { let y = x as &'static i32; } //~ codeless
fn e9<'a>(x: &i32) -> R<'a> { let r = R::<'a> { x }; panic!() } //~ E0621
fn e10<'a>(x: &i32, y: &'a i32) { let v: Vec<_> = [x].into_iter().collect::<Vec<&'a i32>>(); } //~ E0621
trait Tr { type O; fn mk(&self) -> Self::O; }
fn p1<T: Tr>(t: T) -> Box<dyn Any> { let o = t.mk(); Box::new(o) } //~ E0310
fn p2<'a, T: Tr>(t: T, x: &'a u8) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(t.mk()) } //~ E0309
fn st<X: 'static>(x: X) {} fn p3<T: Tr>(t: T) { st(t.mk()); } //~ E0310
trait Ev<E> { fn g(&self) -> E; }
trait Su<E>: Ev<E> {}
fn u1<'a>(x: Box<dyn Su<&'a u8>>) -> Box<dyn Ev<&'static u8>> { x } //~ codeless
fn u2<'a>(f: fn(&'a u8)) -> for<'x> fn(&'x u8) { f } //~ E0308
fn u3(f: for<'x, 'y> fn(&'x u8, &'y u8) -> &'x u8) -> for<'x, 'y> fn(&'x u8, &'y u8) -> &'y u8 { f } //~ E0308
fn u4(f: fn(&u8) -> &u8) { let r; { let x = 1; r = f(&x); } eat(r); } //~ E0597
fn u5<'a>(g: for<'x> fn(&'x u8) -> &'a u8) -> for<'x> fn(&'x u8) -> &'x u8 { g } //~ codeless
fn v4<K: for<'x> Fn(&'x u8) -> &'x u8>(k: K) -> u8 { let r; { let z = 1; r = k(&z); } *r } //~ E0597
fn v6<K: Fn(&u8) -> &u8>(k: K) -> u8 { let r; { let z = 1; r = k(&z); } *r } //~ E0597
fn w1(f: for<'x> fn(&'x u8) -> &'x u8) { let r; { let x = 1; r = f(&x); } eat(r); } //~ E0597
fn w2(f: for<'x> fn(&'x u8, &u8) -> &'x u8) { let y = 2; let r; { let x = 1; r = f(&x, &y); } eat(r); } //~ E0597
struct S { f: for<'x> fn(&'x mut u8) -> &'x mut u8 }
fn w3(s: S) { let mut x = 1; let a = (s.f)(&mut x); let b = (s.f)(&mut x); eat(a); } //~ E0499
trait Gat { type G<'x>: Debug where Self: 'x; fn g<'x>(&'x self) -> Self::G<'x>; }
fn q2<'a, 'b, T: Gat>(t: &'b T, x: &'a u8) -> Box<dyn Debug + 'a> { Box::new(t.g()) } //~ codeless
fn q3<T: Gat + 'static>(t: &T) -> Box<dyn Debug> { Box::new(t.g()) } //~ codeless
// a type that says it of another lifetime, or of none
trait Mk { type O; fn mk(&self) -> Self::O; }
struct Hd<'a, T: Mk> { x: &'a T::O, t: T }
struct Hv<'a, T: Mk> { x: &'a u8, t: T }
fn m1<'a, 'b, T: Mk>(h: Hd<'a, T>, y: &'b u8) -> Box<dyn Debug + 'b> where T::O: Debug { Box::new(h.t.mk()) } //~ E0309
fn m2<'a, T: Mk>(h: Hv<'a, T>) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(h.t.mk()) } //~ E0309
fn main() {}
