//# regions-accepted-17
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: a type whose fields say that a projection outlives a lifetime (abe5's reading)
use std::fmt::Debug;
trait Mk { type O; fn mk(&self) -> Self::O; }
struct Hd<'a, T: Mk> { x: &'a T::O }
fn pi<'a, T: Mk>(h: Hd<'a, T>) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(h.x) }
impl<'a, T: Mk> Hd<'a, T> { fn go(&self) -> impl Fn() -> &'a T::O + 'a { let x = self.x; move || x } }
struct Hf<'a, T: Mk> { h: Hd<'a, T> } enum Hg<'a, T: Mk> { A(Hf<'a, T>), B(&'a [T::O]), C }
fn n1<'a, T: Mk>(h: Hf<'a, T>) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(h.h.x) }
fn n2<'a, T: Mk>(h: Hg<'a, T>) -> Box<dyn Debug + 'a> where T::O: Debug { match h { Hg::A(f) => Box::new(f.h.x), Hg::B(s) => Box::new(s), Hg::C => Box::new(1) } }
struct He<'a, T: Mk> where T::O: 'a { p: Option<(&'a u8, T)> }
fn n3<'a, T: Mk>(h: &'a He<'a, T>, o: T::O) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(o) }
trait Us<'a> { type I: Mk; fn h(&self) -> Hd<'a, Self::I>; fn d(&self) -> &'a <Self::I as Mk>::O { self.h().x } }
fn n4<'a, U: Us<'a> + 'a>(u: &U) -> Box<dyn Debug + 'a> where <U::I as Mk>::O: Debug { let h: Hd<'a, U::I> = u.h(); Box::new(h.x) }
struct Rc2<'a, T: Mk> { x: &'a T::O, n: Option<Box<Rc2<'a, T>>> }
fn n5<'a, T: Mk>(h: Rc2<'a, T>) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(h.x) }
struct Pe<'a, I: Iterator> { i: I, p: Option<&'a I::Item>, q: &'a [Option<I::Item>] }
impl<'a, I: Iterator> Pe<'a, I> where I::Item: Debug { fn d(self) -> Box<dyn Debug + 'a> { Box::new(self.p) } fn e(&self) -> Vec<Box<dyn Debug + 'a>> { self.q.iter().map(|x| Box::new(x) as Box<dyn Debug + 'a>).collect() } }
fn main() {}
