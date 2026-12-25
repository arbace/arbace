//# regions-refused-3
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::cell::{Cell, RefCell};
use std::collections::HashMap;
use std::fmt::Debug;
struct R<'a> { x: &'a i32 }
struct P<'a, 'b> { x: &'a i32, y: &'b i32 }
struct W<'a> { v: Vec<&'a str> }
struct H<'a, T> { x: &'a T }
trait Tr { fn go(&self, x: &i32) -> i32; fn give<'a>(&'a self, x: &'a i32) -> &'a i32; }
fn keep(x: &'static i32) {}
fn same<'a>(x: &'a i32, y: &'a i32) -> &'a i32 { x }
fn stat<T: 'static>(x: T) {}
fn long<'a, T: 'a>(x: T, y: &'a i32) {}
// a name against none
fn a1<'a>(x: &'a i32, y: &i32) -> &'a i32 { y } //~ E0621
fn a2<'a>(x: &'a i32, y: &i32) -> &'a i32 { if *x > 1 { x } else { y } } //~ E0621
fn a3<'a>(v: &mut Vec<&'a i32>, x: &i32) { v.push(x); } //~ E0621
fn a4<'a>(x: &'a i32, y: &i32) -> &'a i32 { same(x, y) } //~ E0621
fn a5<'a>(x: &mut R<'a>, y: &i32) { x.x = y; } //~ E0621
fn a6<'a>(x: &'a i32, y: &i32) -> R<'a> { R { x: y } } //~ E0621
fn a7<'a>(x: &'a i32, y: &i32) -> Option<&'a i32> { Some(y) } //~ E0621
fn a8<'a>(x: &'a i32, y: &i32) -> Box<dyn Fn() -> i32 + 'a> { Box::new(move || *y) } //~ E0621
fn a9<'a>(x: &'a str, y: &str) -> &'a str { y.trim() } //~ E0621
fn b1<'a>(x: &'a i32, y: R) -> &'a i32 { y.x } //~ E0621
fn b2<'a>(x: &'a i32, y: &R<'a>) -> &'a R<'a> { y } //~ E0621
// two names
fn b3<'a, 'b>(x: &'a i32, y: &'b i32) -> &'a i32 { y } //~ codeless
fn b4<'a, 'b>(x: &'a i32, y: &'b i32) -> &'b i32 { same(x, y) } //~ codeless
fn b5<'a, 'b>(p: P<'a, 'b>) -> &'a i32 { p.y } //~ codeless
fn b6<'a, 'b>(p: P<'a, 'b>) -> P<'b, 'b> { P { x: p.x, y: p.y } } //~ codeless
fn b7<'a, 'b>(v: &mut Vec<&'a i32>, x: &'b i32) { v.push(x); } //~ codeless
fn b8<'a, 'b>(x: &'a mut &'b i32) -> &'a mut &'a i32 { x } //~ codeless
fn b9<'a, 'b>(x: &'a mut &'b mut i32) -> &'b i32 { &**x } //~ codeless
fn c1<'a, 'b>(x: &'a mut &'b mut i32) -> &'b mut i32 { *x } //~ codeless
fn c2<'a, 'b>(x: &'a &'b mut i32) -> &'b i32 { &**x } //~ codeless
fn c3<'a, 'b>(x: Cell<&'a i32>) -> Cell<&'b i32> where 'a: 'b { x } //~ codeless
fn c4<'a, 'b: 'a>(x: &'a i32) -> &'b i32 { x } //~ codeless
fn c5<'a, 'b>(x: &'a RefCell<Vec<&'b i32>>, y: &'a i32) { x.borrow_mut().push(y); } //~ codeless
fn c6<'a, 'b>(m: &mut HashMap<i32, &'a str>, s: &'b str) { m.insert(1, s); } //~ codeless
fn c7<'a, 'b>(x: &'a i32, y: &'b i32) { let mut v: Vec<&'a i32> = vec![x]; let w: &mut Vec<&'a i32> = &mut v; c7b(w, y); } fn c7b<'a, 'b>(v: &mut Vec<&'a i32>, y: &'b i32) { *v = vec![y]; } //~ codeless
fn c8<'a, 'b>(mut x: R<'a>, y: R<'b>) -> R<'a> { x = y; x } //~ codeless
// none named
fn d1(x: &mut Vec<&i32>, y: &i32) { x.push(y); } //~ codeless
fn d2(x: &mut &i32, y: &i32) { *x = y; } //~ codeless
fn d3(x: &mut R, y: &i32) { x.x = y; } //~ codeless
fn d4(x: &mut Vec<&str>, y: &str) { for w in y.split(' ') { x.push(w); } } //~ codeless
// 'static
fn e1(x: &i32) -> &'static i32 { x } //~ codeless
fn e2(x: &i32) { keep(x); } //~ E0521
fn e3(x: &i32) { stat(x); } //~ E0521
fn e4(x: &i32) { std::thread::spawn(move || println!("{x}")); } //~ E0521
fn e5<'a>(x: &'a i32) { keep(x); } //~ E0521
fn e6(x: R) { stat(x); } //~ E0521
fn e7(x: &i32) -> Box<dyn Fn() -> i32> { Box::new(move || *x) } //~ codeless
fn e8(x: &i32) -> Box<dyn Debug> { Box::new(x) } //~ codeless
fn e9<'a>(x: &'a i32) -> &'static i32 { let y = x; y } //~ codeless
fn f1(x: &str) -> String { let l: String = x.to_string(); let s: &'static str = f1b(x); l } fn f1b(x: &str) -> &'static str { x } //~ codeless
fn f2(x: R) { let y = x.x; keep(y); } //~ E0521
// methods
impl<'a> W<'a> {
    fn g1(&mut self, s: &str) { self.v.push(s); } //~ E0621
    fn g2(&self) -> &'a String { todo!() }
    fn g3(&'a self, s: &'a str, t: &str) -> &'a str { t } //~ E0621
    fn g4(&self) -> &'a [&'a str] { &self.v } //~ codeless
    fn g5<'b>(&'b self, x: &'b str) -> &'a str { x } //~ codeless
    fn g6(&self, x: &str) -> &str { x } //~ codeless
    fn g8(&'a self) { stat(self); } //~ E0521
}
impl Tr for i32 {
    fn go(&self, x: &i32) -> i32 { *x }
    fn give<'a>(&'a self, x: &'a i32) -> &'a i32 { x }
}
mod ts { trait Ts { fn g9(&self, x: &i32) -> i32; } impl Ts for super::R<'_> { fn g9(&self, x: &i32) -> i32 { super::keep(x); 1 } } } //~ E0521
// a type parameter
fn h1<T>(x: T) { stat(x); } //~ E0310
fn h2<T: Debug>(x: T) -> Box<dyn Debug> { Box::new(x) } //~ E0310
fn h3<'a, T: Debug>(x: T, y: &'a i32) -> Box<dyn Debug + 'a> { Box::new(x) } //~ E0309
fn h5<'a, 'b, T: Debug + 'a>(x: T, y: &'b i32) -> Box<dyn Debug + 'b> { Box::new(x) } //~ E0309
fn h6<T: Debug>(x: Vec<T>) -> Box<dyn Debug> { Box::new(x) } //~ E0310
fn h7<T: Debug>(x: T, y: &i32) -> Box<dyn Debug + '_> { Box::new(x) } //~ E0311
fn h8<T: Fn() + Send>(f: T) { std::thread::spawn(f); } //~ E0310
fn main() {}
// what an opaque type or a projection holds, its bounds saying no more
mod aliases {
    fn eat<T>(t: T) {}
    fn o1<'a>(x: &'a u8) -> impl Fn() -> u8 + 'a { move || *x }
    fn o2(x: &u8) -> impl Fn() -> u8 + '_ { move || *x }
    fn o3(x: &u8) -> impl Fn() -> u8 { move || *x }
    struct It { v: Vec<u8> }
    impl It { fn i(&self) -> impl Iterator<Item = &u8> + '_ { self.v.iter() } }
    fn k1() { let mut x = 1u8; let g = o1(&x); x = 3; g(); } //~ E0506
    fn k2() { let mut x = 1u8; let g = o2(&x); x = 3; g(); } //~ E0506
    fn k3() { let mut x = 1u8; let g = o3(&x); x = 3; g(); } //~ E0506
    fn k4() { let mut i = It { v: vec![1] }; let mut j = i.i(); i.v.clear(); j.next(); } //~ E0502
    trait Tg { type G<'a>: Copy; fn g<'a>(&self, x: &'a u8) -> Self::G<'a>; }
    fn k5<T: Tg>(t: T) { let mut x = 1u8; let o = t.g(&x); x = 2; eat(o); } //~ E0506
    fn us<'a, 'b>(x: &'a u8, y: &'b u8) -> impl Fn() -> u8 + use<'b> { move || *y }
    fn k8() { let mut x = 1u8; let y = 2u8; let g = us(&y, &x); x = 3; g(); } //~ E0506
    fn k6(x: &u8) -> Box<dyn Fn() -> u8> { Box::new(o2(x)) } //~ codeless
    struct Dm<'a>(std::cell::Cell<&'a (dyn std::fmt::Debug + 'a)>);
    fn dm<'a>(a: &Dm<'a>, b: &Dm<'a>) {}
    fn k7() { let x = 1u8; let a = Dm(std::cell::Cell::new(&x)); { let y = 2u8; let b = Dm(std::cell::Cell::new(&y)); dm(&a, &b); } eat(a.0.get()); } //~ E0597
}
fn mb1<'a>(x: &'a i32) -> impl std::fmt::Debug + use<> { x } //~ E0700
fn mb2<'a, 'b>(x: &'a i32, y: &'b i32) -> impl std::fmt::Debug + use<'a> { (*x, y) } //~ E0700
mod cells {
    use std::{cell::*, fmt::Debug, pin::Pin, rc::Rc};
    fn h1<'a>(c: Cell<&'a dyn Debug>) -> Cell<&'static dyn Debug> { c } //~ codeless
    fn h2<'a>(c: Cell<&'static u8>) -> Cell<&'a u8> { c } //~ codeless
    fn h3<'a>(c: Pin<&'a mut (dyn Debug + 'a)>) -> Pin<&'a mut (dyn Debug + 'static)> { c } //~ codeless
    fn h4<'a>(c: &Cell<&'static dyn Debug>, d: &'a dyn Debug) { c.set(d) } //~ E0521
}
mod inner {
    use std::{fmt::Debug, any::Any};
    trait Ev<E> { fn e(&self, e: E); } trait Tl<'a>: 'a { } trait Nl<'a> { } trait St: 'static {} trait Tw<'a, T: 'a> {}
    fn i5<'a, 'b>(f: Box<dyn Tl<'a> + 'b>, y: &'a u8) -> &'b u8 { y } //~ codeless
    fn j2<'a, T: Debug>(f: Box<dyn Tw<'a, T>>, y: T) -> Box<dyn Debug + 'a> { Box::new(y) } //~ E0309
    fn k1<T>(x: fn(T)) -> Box<dyn Any> { Box::new(x) } //~ E0310
    fn k2<'a, T>(x: fn(T)) -> Box<dyn Fn(T) + 'a> { Box::new(x) } //~ E0309
    fn k4<T>(x: Box<dyn Ev<T>>) -> Box<dyn Any> { Box::new(x) } //~ E0310
    fn k6<'a, T>(y: Box<dyn Ev<T> + 'a>) -> Box<dyn Ev<T> + 'a> { Box::new(y) } impl<T, U: Ev<T> + ?Sized> Ev<T> for Box<U> { fn e(&self, e: T) {} } //~ E0309
}
mod upcasts {
    trait Ev<E> { fn e(&self, e: E); }
    trait Su<E>: Ev<E> {}
    fn u1<'a, T>(x: Box<dyn Ev<T> + 'a>) -> Box<dyn Ev<T>> { x } //~ codeless
    fn u2<'a, T>(x: Box<dyn Su<T> + 'a>) -> Box<dyn Ev<T>> { x } //~ codeless
    fn u3<'a, 'b, T>(x: &'a (dyn Su<T> + 'a), y: &'b u8) -> &'a (dyn Ev<T> + 'b) { x } //~ codeless
}
// each kind of type that holds a signature or a list of its own
mod kinds {
    use std::{any::Any, fmt::Debug, rc::Rc};
    trait Tk { fn t(&self) {} } impl<X> Tk for X {}
    fn mk<T>() {} fn ml<'a>(x: &'a u8) {} struct Me<T>(T); impl<T> Me<T> { fn m() {} }
    fn k1<T>(t: T) -> Box<dyn Fn()> { Box::new(move || { let r = &t; }) } //~ E0310
    fn k2<T>() -> Box<dyn Fn()> { Box::new(mk::<T>) } //~ E0310
    fn k3<T>(f: fn(T)) -> Box<dyn Fn(T)> { Box::new(f) } //~ E0310
    fn k4<T>(x: Box<dyn Iterator<Item = T>>) -> Box<dyn Tk> { Box::new(x) } //~ E0310
    fn k5<T: Clone>(t: T) -> Box<dyn Tk> { Box::new((move || t.clone(), 1u8)) } //~ E0310
    fn k6<'a>(s: &'a u8) -> Box<dyn Fn()> { Box::new(move || { let r = s; }) } //~ codeless
    fn k8<T>() -> Box<dyn Fn()> { Box::new(Me::<T>::m) } //~ E0310
    fn k9<T>(f: fn() -> T) -> Rc<dyn Tk> { Rc::new((f, 1)) } //~ E0310
    fn l1<T: Debug>(t: T) -> Box<dyn Tk> { let f = move || t; Box::new(Some(f)) } //~ E0310
    fn l4<T>() -> Box<dyn Tk> { Box::new(mk::<fn(T)>) } //~ E0310
    fn l5<T: Clone>(t: T) -> Box<dyn Tk> { let f = move || t.clone(); Box::new(move || { let g = &f; }) } //~ E0310
}
