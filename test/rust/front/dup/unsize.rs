//# unsize-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::rc::Rc; use std::marker::PhantomData;
trait Tr {} impl Tr for i32 {} struct Two<T, U: ?Sized>(T, U); struct N<const K: usize, U: ?Sized>([u8; K], U); struct Ph<T: ?Sized>(PhantomData<T>, T);
fn e1(n: Rc<Two<i32, i32>>) -> Rc<Two<u8, dyn Tr>> { n } //~ E0308
fn e3(n: &Two<i32, [u8; 2]>) -> &Two<u8, [u8]> { n } //~ E0308
fn e4(n: *mut Two<i32, i32>) -> *const Two<u8, dyn Tr> { n } //~ E0308
fn e5(n: &Ph<[u8; 2]>) -> &Ph<[u8]> { n } //~ E0308
fn main() {}
//# unsize-accepted
// rf: bodies
#![allow(warnings)]
use std::rc::Rc; use std::marker::PhantomData;
trait Tr {} impl Tr for i32 {} struct Two<T, U: ?Sized>(T, U); struct N<const K: usize, U: ?Sized>([u8; K], U); struct Pt<T, U: ?Sized>(PhantomData<T>, U); struct In<T: ?Sized>(u8, Two<u8, T>);
fn a1(n: Rc<Two<i32, i32>>) -> Rc<Two<i32, dyn Tr>> { n } fn a2(n: Box<N<2, i32>>) -> Box<N<2, dyn Tr>> { n } fn a3(n: &Two<i32, [u8; 2]>) -> &Two<i32, [u8]> { n }
fn a4(n: *mut Two<i32, i32>) -> *const Two<i32, dyn Tr> { n } fn a5(n: &Pt<u8, [u8; 2]>) -> &Pt<u8, [u8]> { n } fn a6(n: &In<i32>) -> &In<dyn Tr> { n } fn a7(n: Box<In<[u16; 3]>>) -> Box<In<[u16]>> { n }
fn a8() { let t: &Two<u8, [i32]> = &Two(1, [1, 2]); let v: Rc<Two<u8, dyn Tr>> = Rc::new(Two(1, 2)); let c: &std::cell::Cell<[u8]> = &std::cell::Cell::new([1, 2]); }
fn main() {}
