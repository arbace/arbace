//# regions-accepted-4
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::cell::{Cell, RefCell};
use std::collections::HashMap;
use std::fmt::Debug;
struct R<'a> { x: &'a i32 }
struct P<'a, 'b> { x: &'a i32, y: &'b i32 }
struct N<'a, 'b> { x: &'a &'b i32 }
struct O<'a, 'b: 'a> { x: &'a i32, y: &'b i32 }
struct W<'a> { v: Vec<&'a str> }
struct H<'a, T> { x: &'a T }
trait Tr<'a> { type A; fn at(&'a self) -> Self::A; fn set(&mut self, x: &'a i32) {} }
fn keep(x: &'static i32) {}
fn same<'a>(x: &'a i32, y: &'a i32) -> &'a i32 { x }
fn stat<T: 'static>(x: T) {}
fn long<'a, T: 'a>(x: T, y: &'a i32) {}
// said by the signature
fn a1<'a, 'b: 'a>(x: &'a i32, y: &'b i32) -> &'a i32 { if *x > 1 { x } else { y } }
fn a2<'a, 'b>(x: &'a i32, y: &'b i32) -> &'a i32 where 'b: 'a { same(x, y) }
fn a3<'a, 'b: 'a, 'c: 'b>(x: &'c i32, y: &'b i32, z: &'a i32) -> &'a i32 { same(same(x, y), z) }
fn a4<'a>(x: &'a i32, y: &i32) -> &'a i32 { let z = same(x, y); println!("{z}"); x }
fn a5(x: &i32) -> &i32 { let y = x; same(y, y) }
fn a6<'a>(x: &'static i32, y: &'a i32) -> &'a i32 { if *y > 0 { x } else { y } }
fn a7<'a, T: 'a>(x: &'a [T], i: usize) -> Option<&'a T> { x.get(i) }
// implied by its types
fn b1<'a, 'b>(x: &'a &'b i32) -> &'a i32 { *x }
fn b2<'a, 'b>(x: &'a &'b i32, y: &'b i32) -> &'a i32 { y }
fn b3<'a, 'b>(x: &'a mut &'b mut i32) -> &'a mut i32 { *x }
fn b4<'a, 'b>(n: N<'a, 'b>, y: &'b i32) -> &'a i32 { y }
fn b5<'a, 'b>(o: O<'a, 'b>) -> &'a i32 { o.y }
fn b6<'a, 'b>(x: &'a Vec<R<'b>>) -> &'a i32 { x[0].x }
fn b7<'a, 'b>(x: &'a R<'b>, y: &'b i32) -> [&'a i32; 2] { [y, x.x] }
fn b8<'a, 'b>(x: &'b i32) -> impl Fn(&'a &'b i32) -> i32 { move |y| *x + **y }
fn b9<'a, 'b, 'c>(x: &'a &'b &'c i32, y: &'c i32) -> &'a i32 { y }
fn c1<'a>(x: &'a mut Vec<&'a i32>, y: &'a i32) { x.push(y); }
fn c2<'a>(x: &mut Vec<&'a i32>, y: &'a i32) { x.push(y); let z = x[0]; x.push(z); }
fn c3<'a>(m: &mut HashMap<i32, &'a str>, s: &'a str) -> Option<&'a str> { m.insert(1, s) }
fn c4<'a>(x: &RefCell<Vec<&'a i32>>, y: &'a i32) { x.borrow_mut().push(y); }
fn c5<'a>(x: R<'a>) -> R<'a> { let y = 1; let z = R { x: &y }; println!("{}", z.x); x }
fn c6<'a, 'b>(p: P<'a, 'b>) -> P<'a, 'b> { let q = P { x: p.y, y: p.x }; println!("{}", q.x); p }
// 'static
fn d1() -> &'static i32 { &7 }
fn d2(x: i32) { stat(x); keep(&5); stat(vec![x]); }
fn d3(x: &i32) { let y = *x; std::thread::spawn(move || println!("{y}")); }
fn d4(x: &str) -> Box<dyn Fn() -> usize> { let s = x.to_string(); Box::new(move || s.len()) }
fn d5(x: &i32) -> Box<dyn Fn() -> i32 + '_> { Box::new(move || *x) }
fn d6<'a>(x: &'a i32) -> Box<dyn Debug + 'a> { Box::new(x) }
fn d7(x: &'static i32) -> Box<dyn Debug> { keep(x); Box::new(x) }
// methods
impl<'a> W<'a> {
    fn e1(&mut self, s: &'a str) { self.v.push(s); }
    fn e2(&self) -> &'a str { self.v[0] }
    fn e3(&self) -> &[&'a str] { &self.v }
    fn e4(&self, i: usize) -> Option<&&'a str> { self.v.get(i) }
    fn e5<'b>(&'b self, x: &'a str) -> &'b str { x }
    fn e6(self) -> Vec<&'a str> { self.v }
    fn e7(&mut self) -> impl Iterator<Item = &mut &'a str> { self.v.iter_mut() }
}
impl<'a, 'b> P<'a, 'b> where 'a: 'b { fn f1(&self) -> &'b i32 { if *self.x > 0 { self.x } else { self.y } } }
impl<'a, 'b> N<'a, 'b> { fn f2(&self, y: &'b i32) -> &'a i32 { y } }
impl<'a, 'b> Tr<'a> for R<'b> { type A = &'a i32; fn at(&'a self) -> &'a i32 { self.x } }
impl<'a, 'b: 'a> Tr<'a> for P<'a, 'b> { type A = &'a i32; fn at(&'a self) -> Self::A { self.y } fn set(&mut self, x: &'a i32) { self.x = x; } }
fn g1<'a, T: Tr<'a>>(x: &'a T) -> T::A { x.at() }
fn g2<'a, 'b>(x: &'a R<'b>) -> <R<'b> as Tr<'a>>::A { x.at() }
fn g3<'a, 'b>(x: &'a mut &'b i32) -> &'b i32 { x }
// a type parameter
fn i2<'a, T>(x: T, y: &'a i32) { long::<T>(x, y); }
fn h1<T: 'static>(x: T) { stat(x); }
fn h2<T: Debug + 'static>(x: T) -> Box<dyn Debug> { Box::new(x) }
fn h3<'a, T: Debug + 'a>(x: T, y: &'a i32) -> Box<dyn Debug + 'a> { Box::new(x) }
fn h4<T>(x: T, y: &i32) { long(x, &*y); }
fn h5<'a, 'b, T: Debug + 'a>(x: T, y: &'b i32) -> Box<dyn Debug + 'b> where 'a: 'b { Box::new(x) }
fn h6<'a, T: Debug>(x: &'a T) -> Box<dyn Debug + 'a> { Box::new(x) }
fn h7<'a, T: Debug>(x: H<'a, T>) -> &'a dyn Debug { x.x }
fn h8<T: Debug>(x: T) { let b: Box<dyn Debug + '_> = Box::new(x); println!("{b:?}"); }
fn h9<'a, T: Clone>(x: &'a [T]) -> impl Iterator<Item = T> + 'a { x.iter().cloned() }
fn i1<T: Send + Fn() -> i32>(f: T) -> i32 { std::thread::scope(|s| s.spawn(f).join().unwrap_or(0)) }
fn main() {}
// a receiver written out
mod receivers {
    use std::pin::Pin;
    pub struct A<'a> { x: &'a i32 }
    impl<'a> A<'a> {
        fn j1(self: &Self, x: &'a i32) -> &i32 { x }
        fn j2(self: &A<'a>, y: &i32) -> &i32 { self.x }
        fn j3(self: Pin<&mut Self>, y: &i32) -> &i32 { self.x }
        fn j4(self: Box<Self>, y: &i32) -> &i32 { y }
        fn j5(self: &'a Box<Self>, y: &i32) -> &'a i32 { self.x }
    }
}
// an object's lifetime in a field is covariant; what a projection or an opaque type is known to outlive
mod aliases {
    use std::{cell::Cell, fmt::Debug, rc::Rc};
    fn eat<T>(t: T) {}
    struct Dy<'a>(Box<dyn Fn() -> u8 + 'a>);
    fn dc<'a>(s: &'a Dy<'a>) -> &'a u8 { &7 }
    fn k1() { let x = 1u8; let s = Dy(Box::new(|| x)); eat(*dc(&s)); let t = s; (t.0)(); }
    struct Dn<'a> { s: Dy<'a>, n: u8 }
    fn dn<'a>(s: &'a Dn<'a>) {}
    fn k2() { let x = 1u8; let mut s = Dn { s: Dy(Box::new(|| x)), n: 1 }; dn(&s); s.n = 2; dn(&s); }
    struct Dw<'a>(&'a (dyn Debug + 'a));
    fn dj<'a>(a: &Dw<'a>, b: &Dw<'a>) {}
    fn k3() { let x = 1u8; let a = Dw(&x); { let y = 2u8; let b = Dw(&y); dj(&a, &b); } eat(a.0); }
    struct Cb<'a>(Vec<Box<dyn FnMut(u8) + 'a>>);
    fn cs<'a>(a: &Cb<'a>, b: &Cb<'a>) {}
    fn k4() { let c = Cell::new(1); let mut a = Cb(vec![Box::new(|x| c.set(x))]); { let d = Cell::new(2); let b = Cb(vec![Box::new(|x| d.set(x))]); cs(&a, &b); } (a.0[0])(1); }
    trait Tr<'a> { type O: 'static + Copy; type P: Copy; fn get(&self, x: &'a u8) -> Self::O; fn gp(&self, x: &'a u8) -> Self::P; }
    fn k5<T: for<'a> Tr<'a>>(t: T) { let mut x = 1u8; let o = t.get(&x); x = 2; eat(o); }
    fn k6<T>(t: T) where T: for<'a> Tr<'a>, for<'a> <T as Tr<'a>>::P: 'static { let mut x = 1u8; let o = t.gp(&x); x = 2; eat(o); }
    trait Tg { type G<'a>: 'static + Copy; fn g<'a>(&self, x: &'a u8) -> Self::G<'a>; }
    fn k7<T: Tg>(t: T) { let mut x = 1u8; let o = t.g(&x); x = 2; eat(o); }
    trait Tb<'b> { type G<'a>: 'b + Copy; fn g<'a>(&self, x: &'a u8) -> Self::G<'a>; }
    fn k8<'b, T: Tb<'b>>(t: T) { let mut x = 1u8; let o = t.g(&x); x = 2; eat(o); }
    fn st<'a>(x: &'a u8) -> impl Fn() -> u8 + 'static { let y = *x; move || y }
    fn k9() { let mut x = 1u8; let g = st(&x); let h = &g; x = 3; h(); }
    fn l1() -> Box<dyn Fn() -> u8> { let x = 1u8; Box::new(st(&x)) }
    fn l2<T: Tg>(t: T) -> T::G<'static> { let x = 1u8; let o = t.g(&5); let p = t.g(&x); eat(p); o }
}
// what a trait promises of the types that have it, and a trait's own lifetimes
mod supers {
    use std::{any::Any, collections::HashMap, fmt::Debug, sync::Arc};
    trait Ta: 'static {}
    trait Sub: Ta + Debug {}
    trait Tl<'a>: 'a + Debug {}
    fn m1<T: Ta>(x: T) -> Box<dyn Any> { Box::new(x) }
    fn m2<T: Any>(x: T) -> Box<dyn Any> { Box::new(x) }
    fn m3<T: Sub>(x: T) -> Box<dyn Debug> { Box::new(x) }
    fn m4<'a, T: Tl<'a>>(x: T) -> Box<dyn Debug + 'a> { Box::new(x) }
    struct S<T>(T);
    impl<T: 'static> S<T> { fn m5(self) -> Box<dyn Any> { Box::new(self.0) } fn m6(self) -> Box<dyn Any> { Box::new(self) } }
    trait Q<'a, 'b: 'a> { fn m7(&self, x: &'b i32) -> &'a i32 { x } }
    trait Z: Sized + 'static { fn m8(self) -> Box<dyn Any> { Box::new(self) } }
    trait Y { fn m9(self) -> Box<dyn Any> where Self: Sized + 'static { Box::new(self) } fn n0(&self) -> &dyn Any where Self: Sized + 'static { self } }
    fn n1<I: Iterator + 'static>(i: I) -> Box<dyn Iterator<Item = I::Item>> { Box::new(i) }
    struct G<'a, T>(&'a T);
    impl<'a, T: Debug> G<'a, T> { fn n2(&self) -> Box<dyn Debug + 'a> { Box::new(self.0) } }
    impl<'a, T: Debug> Debug for G<'a, T> { fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result { f.debug_tuple("G").field(&self.0).field(self.0).finish() } }
    fn n3<T: Debug + Clone>(x: &T, f: impl Fn(&dyn Debug)) { f(x); let y = x.clone(); f(&y); }
    fn n4<T: Send + Sync + 'static>(x: Arc<T>) { std::thread::spawn(move || drop(x)); }
    fn n5<K: Ord + Clone, V>(m: &mut HashMap<String, Vec<(K, V)>>, k: K, v: V) { m.entry(String::new()).or_insert_with(Vec::new).push((k, v)); }
    fn n6<T>(v: Vec<T>) -> impl Iterator<Item = T> { v.into_iter().rev() }
    fn n7<T: AsRef<str>>(v: &[T]) -> Vec<&str> { v.iter().map(|x| x.as_ref()).collect() }
    fn n8<'a, T: Ord + 'a, I: IntoIterator<Item = &'a T>>(i: I) -> Option<&'a T> { i.into_iter().max() }
    fn n9<E: std::error::Error + 'static>(e: E) -> Box<dyn std::error::Error> { e.into() }
    fn o1<E: std::error::Error + 'static>(e: E) -> Result<(), Box<dyn std::error::Error>> { Err(e)? }
    fn o2<F: FnMut(&str) -> bool>(s: &str, mut f: F) -> Vec<&str> { s.split(' ').filter(|x| f(x)).collect() }
}
fn mb3<'a, 'b>(x: &'a i32, y: &'b i32) -> impl std::fmt::Debug + use<'a> { (x, *y) }
fn mb4<'a, 'b: 'a>(x: &'a i32, y: &'b i32) -> impl std::fmt::Debug + use<'a> { [x, y] }
mod cells {
    use std::{cell::*, fmt::Debug, pin::Pin, rc::Rc};
    fn g1<'a>(c: Cell<&'static dyn Debug>) -> Cell<&'a dyn Debug> { c }
    fn g2<'a>(c: RefCell<&'static dyn Debug>) -> RefCell<&'a dyn Debug> { c }
    fn g3<'a>(c: Pin<&'a mut (dyn Debug + 'static)>) -> Pin<&'a mut (dyn Debug + 'a)> { c }
    fn g4<'a>(c: Cell<Rc<dyn Debug + 'static>>) -> Cell<Rc<dyn Debug + 'a>> { c }
    fn g5<'a, 'b>(c: UnsafeCell<&'a (dyn Debug + 'b)>) -> UnsafeCell<&'a (dyn Debug + 'a)> { c }
    fn g6<'a>(c: Cell<Box<dyn Debug>>) -> Cell<Box<dyn Debug + 'a>> { c }
}
mod headers {
    use std::{any::Any, fmt::Debug};
    struct Ow<T: 'static>(T);
    struct Lw<'a, T>(T, &'a u8) where T: 'a;
    struct Sw<'a>(&'a u8) where 'a: 'static;
    fn w1<T>(o: Ow<T>) -> Box<dyn Any> { Box::new(o.0) }
    fn w2<'a, T: Debug>(o: Lw<'a, T>) -> Box<dyn Debug + 'a> { Box::new(o.0) }
    fn w3<'a>(o: Sw<'a>) -> &'static u8 { o.0 }
}
