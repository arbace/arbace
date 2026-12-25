//# regions-refused-11
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: a projection that holds a local's lifetime within what an `impl` type hides, and its neighbours that hold
trait Tr<'x> { type O; fn g(&self, x: &'x u8) -> Self::O; }
fn w1<T: for<'x> Tr<'x>>(t: T) -> impl Sized { let l = 1u8; t.g(&l) } //~ E0597
fn w3<T: for<'x> Tr<'x>>(t: T) -> Option<impl Sized> { let l = 1u8; Some((t.g(&l), 1)) } //~ E0597
fn r1<'x, T: Tr<'x>>(t: T, a: &'x u8) -> impl Sized { t.g(a) }
fn r2<'x, T: Tr<'x>>(t: T, a: &'x u8) -> impl Sized + use<'x, T> { let l = 1u8; let o = Some(t.g(a)); o }
fn r3<T: for<'x> Tr<'x, O = u8>>(t: T) -> impl Sized { let l = 1u8; t.g(&l) }
fn r5<I: Iterator<Item = &'static u8>>(i: I) -> impl Iterator<Item = u8> { i.map(|x| *x) }
fn r6<'a, I: Iterator + 'a>(i: &'a mut I) -> impl Iterator<Item = I::Item> + 'a { i.take(3) }
fn r7<'a, I: Iterator>(i: I) -> impl Iterator<Item = (usize, I::Item)> + use<I> { let l = String::new(); let k = l.len(); i.enumerate().skip(k) }
fn main() {}
