//# regions-accepted-5
// rf: bodies
// rf: lines
#![allow(warnings)]
mod inner {
    use std::{fmt::Debug, any::Any};
    trait Ev<E> { fn e(&self, e: E); } trait Tl<'a>: 'a { } trait Nl<'a> { } trait St: 'static {} trait Tw<'a, T: 'a> {}
    fn i1<'a, 'b>(f: fn(&'a &'b u8), y: &'b u8) -> &'a u8 { y }
    fn i2<'a, 'b>(f: fn() -> &'a &'b u8, y: &'b u8) -> &'a u8 { y }
    fn i3<'a, 'b>(f: &dyn Ev<&'a &'b u8>, y: &'b u8) -> &'a u8 { y }
    fn i4<'a, 'b>(f: &dyn Fn() -> &'a &'b u8, y: &'b u8) -> &'a u8 { y }
    fn i6<'a, 'b>(f: Box<dyn Tl<'a> + 'b>, y: &'b u8) -> &'a u8 { y }
    fn i7<'a, 'b>(f: &'a (dyn Nl<'b> + 'static), y: &'b u8) -> &'a u8 { y }
    fn i8<'a, T: Debug>(f: fn(&'a T), y: T) -> Box<dyn Debug + 'a> { Box::new(y) }
    fn i9<'a, T: Debug>(f: Box<dyn Iterator<Item = &'a T>>, y: T) -> Box<dyn Debug + 'a> { Box::new(y) }
    fn j1<'a, T>(f: Box<dyn Tw<'a, T>>, y: &'a T) -> &'a T { y }
    fn j3<'a>(f: Box<dyn St + 'a>) -> Box<dyn St> { f }
    fn j4<'a, 'b>(f: &'a [fn(&'b u8); 2], y: &'b u8) -> &'a u8 { y }
    struct F1<'a, T>(fn(&'a T)); fn j5<'a, T: Debug>(f: F1<'a, T>, y: T) -> Box<dyn Debug + 'a> { Box::new(y) }
    fn j6<'a, T: Debug>(f: for<'x> fn(&'x &'a T), y: T) -> Box<dyn Debug + 'a> { Box::new(y) }
    fn k3<T: 'static>(x: fn(T)) -> Box<dyn Any> { Box::new(x) }
    fn k5<'a, T>(x: &'a u8, y: Vec<Box<dyn Ev<T> + 'a>>) -> Box<dyn Any + 'a> where T: 'a, 'a: 'static { Box::new(y) }
}
mod spelled {
    use std::{fmt::Debug, any::Any, borrow::Cow, cell::*, collections::*, marker::PhantomData, ops::*, rc::*, slice, sync::*, iter::*};
    trait Tr { type O; fn mk(&self) -> Self::O; } trait Tl<'a> { type O: 'a; fn mk(&self) -> Self::O; } trait Ts { type O: 'static + Debug; fn mk(self) -> Self::O; } trait Id { type T: ?Sized; } impl<X: ?Sized> Id for X { type T = X; }
    fn a1<'a, 'b>(x: &'a <Vec<&'b u8> as IntoIterator>::Item) -> &'a u8 { *x }
    fn a2<'a, 'b>(x: &'a <&'b u8 as Id>::T, y: &'b u8) -> &'a u8 { y }
    fn a3<'a, 'b, T: Debug>(x: PhantomData<&'a <&'b T as Id>::T>, y: &'b T) -> Box<dyn Debug + 'a> { Box::new(y) }
    fn a4<'a, 'b>(f: &'a dyn Fn(&'b u8), y: &'b u8) -> &'a u8 { y }
    fn a5<'a, 'b>(f: &'a fn(&'b u8), y: &'b u8) -> &'a u8 { y }
    fn a6<'a, 'b>(f: &'a (dyn Debug + 'b), y: &'b u8) -> &'a u8 { y }
    fn a7<'a, 'b>(f: PhantomData<&'a mut fn() -> &'b u8>, y: &'b u8) -> &'a u8 { y }
    fn a8<'a, 'b, T: Tl<'b>>(f: &'a T, y: &'b u8) -> T::O { f.mk() }
    fn a9<T: Ts>(t: T) -> Box<dyn Any> { Box::new(t.mk()) }
    fn b1<T: Ts>(t: T) -> Box<dyn Debug> { Box::new(t.mk()) }
    fn b2<'a, 'b, T: Debug>(x: Option<Option<&'a (u8, [&'b T; 2])>>) -> Vec<&'a T> { x.into_iter().flatten().flat_map(|p| p.1.iter().map(|y| *y)).collect() }
    fn b3<'a, 'b, T: Debug>(x: Rc<Cell<&'a mut &'b T>>, y: &'b T) -> Box<dyn Debug + 'a> { Box::new(y) }
    fn b4<'a, 'b>(x: Ref<'a, &'b u8>, y: &'b u8) -> &'b u8 { y }
    fn b5<'a, 'b>(x: Ref<'b, &'a u8>, y: &'a u8) -> &'b u8 { y }
    fn b6<'a, 'b>(x: slice::Iter<'a, &'b u8>, y: &'b u8) -> &'a u8 { y }
    fn b7<'a, 'b, T>(x: hash_map::Iter<'a, &'b T, u8>, y: &'b T) -> &'a T { y }
    fn b8<'a, 'b, T: Debug + ToOwned>(x: Cow<'a, &'b T>, y: &'b T) -> &'a T { y }
    fn b9<'a, 'b, T>(x: Peekable<vec::Drain<'a, &'b T>>, y: &'b T) -> &'a T { y } mod vec { pub use std::vec::Drain; }
    fn c1<'a, 'b, T>(x: MutexGuard<'a, Vec<&'b T>>, y: &'b T) -> &'a T { y }
    fn c2<'a, T: Debug>(x: &'a T) -> impl Debug + use<'a, T> { let v = vec![x]; v }
    fn c3<'a, 'b>(x: std::str::Split<'a, &'b str>, y: &'a str) -> impl Iterator<Item = &'a str> + use<'a, 'b> { x.chain(once(y)) }
    trait Ha<'a> { type P: Debug + 'a; fn p(&self) -> Self::P; } fn c4<'a, T>(t: &T) -> Box<dyn Debug + 'a> where T: Ha<'a> { Box::new(t.p()) }
    fn c5<'a, T>(t: T) -> Box<dyn Debug + 'a> where T: Ha<'a, P = &'a str> { Box::new(t.p()) }
    fn c6<'a, T: Iterator>(t: T) -> Box<dyn Iterator<Item = T::Item> + 'a> where T: 'a, T::Item: 'a { Box::new(t.filter(|_| true).step_by(2)) }
    fn c7<T>(t: Vec<T>) -> Box<dyn Iterator<Item = T>> where Vec<T>: 'static { Box::new(t.into_iter()) }
    fn c8<T>(t: T) -> Box<dyn Any> where (T, u8): 'static { Box::new(t) }
    fn c9<'a, 'b, T: Debug + 'b>(t: T, y: &'b u8) -> Box<dyn Debug + 'a> where &'b T: 'a, 'b: 'a { Box::new(t) }
    fn d1<'a, 'b>(y: &'b u8) -> &'a u8 where &'b u8: 'a { y }
    fn d2<'a, 'b>(y: &'b u8) -> &'a u8 where Vec<&'b u8>: 'a { y }
    struct Dd<'a, T: Deref>(&'a T::Target, T) where T::Target: 'a; impl<'a, T: Deref<Target = str>> Dd<'a, T> { fn g(&self) -> &'a str { self.0 } fn h(self) -> Box<dyn Debug + 'a> { Box::new(self.0) } }
    struct Bo<'k, 'v, M>(M, PhantomData<(&'k (), &'v ())>); impl<'k: 'v, 'v, M: Index<&'k str, Output = &'k str>> Bo<'k, 'v, M> { fn g(&self, k: &'k str) -> &'v str { self.0[k] } fn s<'s>(&'s self, k: &'k str) -> &'s str { &self.0[k] } }
    trait Vi { type R<'x> where Self: 'x; fn v<'x>(&'x mut self) -> Self::R<'x>; fn tw<'x>(&'x mut self) -> Self::R<'x> { self.v() } fn ln(&mut self) -> usize { let _ = self.v(); let _ = self.v(); 1 } } impl<'b, T> Vi for &'b mut [T] { type R<'x> = slice::IterMut<'x, T> where Self: 'x; fn v<'x>(&'x mut self) -> slice::IterMut<'x, T> { self.iter_mut() } } fn d3<'a, V: Vi>(v: &'a mut V) -> V::R<'a> { v.tw() }
    trait Sy: Sized { fn go<'a>(self, x: &'a u8) -> Box<dyn Fn() -> &'a u8 + 'a> where Self: 'a { Box::new(move || { let _ = &self; x }) } fn sb<'a>(&'a self) -> Box<dyn Debug + 'a> where Self: Debug { Box::new(self) } fn st(self) -> Box<dyn Any> where Self: 'static { Box::new(self) } } impl<'z> Sy for &'z str { fn go<'a>(self, x: &'a u8) -> Box<dyn Fn() -> &'a u8 + 'a> where 'z: 'a { Box::new(move || { let _ = self; x }) } }
    impl<'a> dyn Ga<'a> + 'a { fn q(&self) -> &'a str { self.n() } } trait Ga<'a> { fn n(&self) -> &'a str; } impl<'a> Ga<'a> for Box<dyn Ga<'a> + 'a> { fn n(&self) -> &'a str { (**self).q() } } fn d4<'a>(v: Vec<Box<dyn Ga<'a> + 'a>>) -> Vec<&'a str> { v.iter().map(|g| g.n()).collect() }
    macro_rules! mk { ($n:ident, $l:lifetime) => { fn $n<$l>(x: &$l [u8], y: &$l u8) -> &$l u8 { x.first().unwrap_or(y) } } } mk!(d5, 'q); mk!(d6, 'a);
    fn d7<const N: usize>(x: &[&str; N]) -> [usize; N] { x.map(|s| s.len()) } fn d8<'a, const N: usize>(x: &'a [[u8; N]]) -> &'a [u8; N] { x.last().unwrap() } fn d9<'a, 'b>(x: &'a mut [&'b str], y: &'b str) -> &'a mut &'b str { x[0] = y; &mut x[0] }
}
mod objects {
    use std::{thread::{self, Scope, ScopedJoinHandle}, cell::*, fmt::Debug, rc::Rc, collections::*, marker::PhantomData};
    fn s1<'s, 'e>(s: &'s Scope<'s, 'e>, v: &'e [u8]) -> ScopedJoinHandle<'s, usize> { s.spawn(move || v.len()) }
    fn s2<'s, 'e>(s: &'s Scope<'s, 'e>, v: &'e u8) -> &'s u8 { v }
    fn s3<'s, 'e: 's>(s: &'s Scope<'s, 'e>, v: &'e [u8]) { s.spawn(move || v.len()); }
    fn s4(v: &[u8]) -> usize { thread::scope(|s| { let h = s.spawn(|| v.len()); h.join().unwrap() }) }
    fn s5(v: &[u8]) -> usize { thread::scope(|s| s1(s, v).join().unwrap()) }
    fn c1<'b, T: Debug>(x: Ref<'b, T>) -> Box<dyn Debug + 'b> { Box::new(x) }
    fn c2<'b, T: Debug>(x: Ref<'b, Vec<T>>, y: T) -> Box<dyn Debug + 'b> { Box::new(y) }
    fn c3<'b, T: Debug>(x: RefMut<'b, T>, y: T) -> Box<dyn Debug + 'b> { Box::new(y) }
    fn c4<'b, T>(c: &'b RefCell<Vec<T>>) -> Ref<'b, [T]> { Ref::map(c.borrow(), |v| &v[..]) }
    fn d1<'a, T: Debug>(f: &'a dyn Fn(&T), x: T) -> Box<dyn Debug + 'a> { f(&x); Box::new(x) }
    fn d2<'a, T: Debug>(f: &'a fn(T), x: T) -> Box<dyn Debug + 'a> { Box::new(x) }
    fn d3<'a, T>(f: &'a dyn Fn(T) -> T, x: Vec<T>) -> Box<dyn Iterator<Item = T> + 'a> { Box::new(x.into_iter().map(move |y| f(y))) }
    struct Vs<'a, T> { f: &'a dyn Fn(&T) -> bool, p: PhantomData<T> } impl<'a, T: Debug> Vs<'a, T> { fn bx(&self, t: T) -> Box<dyn Debug + 'a> { Box::new(t) } }
    struct Hn<'a, 'b> { f: &'a mut dyn FnMut(&'b str), s: &'b str } impl<'a, 'b> Hn<'a, 'b> { fn go(&mut self) -> &'a str { (self.f)(self.s); self.s } }
    struct Tb<'a, C> { t: &'a [(&'static str, fn(&mut C) -> u8)] } impl<'a, C> Tb<'a, C> { fn it(&self) -> Box<dyn Iterator<Item = fn(&mut C) -> u8> + 'a> { Box::new(self.t.iter().map(|x| x.1)) } fn b(&self, c: C) -> Box<dyn FnMut() -> u8 + 'a> { let (t, mut c) = (self.t, c); Box::new(move || (t[0].1)(&mut c)) } }
    trait Ev<E> { fn e(&self, e: E); } fn e1<'a, 'b>(l: &'a [Box<dyn Ev<&'b str> + 'a>], s: &'b str) -> impl Iterator<Item = (&'a str, usize)> { l.iter().enumerate().map(move |(i, x)| { x.e(s); (s, i) }) }
}
mod tails {
    use std::{fmt::Debug, cell::*, rc::Rc, sync::*, pin::Pin, any::Any, borrow::Cow, ops::Deref};
    fn a1<'a>(c: Cell<&'static dyn Debug>) -> Cell<&'a dyn Debug> { c }
    fn a2<'a>(c: RefCell<Box<dyn Debug + 'static>>) -> RefCell<Box<dyn Debug + 'a>> { c }
    fn a3<'a>(p: Pin<Box<dyn Debug>>) -> Pin<Box<dyn Debug + 'a>> { p }
    fn a4<'a>(x: Rc<RefCell<dyn Debug + 'static>>) -> Rc<RefCell<dyn Debug + 'a>> { x }
    fn a5<'a>(x: &'a RefCell<u8>) -> &'a RefCell<dyn Debug + 'a> { x }
    fn a6<'a, T: Debug + 'a>(x: Rc<Cell<T>>, y: Arc<T>) -> (Rc<dyn Any>, Arc<dyn Debug + 'a>) { (Rc::new(1), y) }
    fn a7<'a>(v: Vec<Box<dyn Fn(&u8) -> u8>>) -> Vec<Box<dyn Fn(&u8) -> u8 + 'a>> { v.into_iter().map(|f| f as Box<dyn Fn(&u8) -> u8 + 'a>).collect() }
    fn a8<'a>(x: *const (dyn Debug + 'static)) -> *const (dyn Debug + 'a) { x }
    fn b1<'a>(x: &'a Mutex<dyn Debug + 'static>) -> &'a Mutex<dyn Debug + 'a> { x }
    fn b2<'a>(x: Arc<Mutex<dyn Debug>>) -> Arc<Mutex<dyn Debug + 'a>> { x }
    fn b3<'a>(x: &'a mut (dyn Debug + 'static)) -> &'a mut (dyn Debug + 'a) { x }
    fn b4<'a>(x: Box<RefCell<dyn FnMut(&u8) + 'static>>) -> Box<RefCell<dyn FnMut(&u8) + 'a>> { x }
    struct St<T: ?Sized> { n: Cell<u8>, t: T } fn b5<'a>(x: &'a St<Cell<&'a u8>>) -> &'a St<dyn Any> where 'a: 'static { x }
    fn b6<'a>(x: Rc<St<dyn Debug>>) -> Rc<St<dyn Debug + 'a>> { x }
    fn b7<'a>(x: Rc<RefCell<Vec<&'a u8>>>) -> Rc<RefCell<dyn Debug + 'a>> { x }
    fn b8<'a>(x: &'a mut Box<dyn Debug>) -> &'a mut (dyn Debug + 'a) { &mut **x }
    fn b9<'a>(x: Vec<Rc<RefCell<dyn Debug>>>) -> Vec<Rc<RefCell<dyn Debug + 'a>>> { x.into_iter().map(|r| r as Rc<RefCell<dyn Debug + 'a>>).collect() }
}
mod guards {
    use std::{sync::*, thread::{self, LocalKey, Scope}, cell::*, any::Any, fmt::Debug};
    fn a1<'a, 'b>(x: RwLockReadGuard<'a, &'b u8>, y: &'b u8) -> &'a u8 { y }
    fn a2<'a, T: Debug>(x: RwLockReadGuard<'a, Vec<T>>, y: T) -> Box<dyn Debug + 'a> { Box::new(y) }
    fn a3<T>(k: &LocalKey<Cell<T>>, y: T) -> Box<dyn Any> { Box::new(y) }
    fn a4<'s, 'e>(s: &Scope<'s, 'e>, y: &'e u8) -> &'s u8 { y }
    fn a5<'a, 'b>(f: &mut std::fmt::DebugStruct<'a, 'b>) { f.finish(); }
}
mod upcasts {
    use std::{fmt::Debug, cell::*, rc::Rc, sync::{Arc, Mutex}, any::Any};
    trait Ev<E> { fn e(&self, e: E); } trait Su<E>: Ev<E> + Debug {}
    fn a1<'a, T>(x: Rc<RefCell<dyn Ev<T>>>) -> Rc<RefCell<dyn Ev<T> + 'a>> { x }
    fn a2<'a, T>(x: &'a mut (dyn Ev<T> + 'static)) -> &'a mut (dyn Ev<T> + 'a) { x }
    fn a3<T>(x: Box<dyn Su<T>>) -> Box<dyn Ev<T>> { x }
    fn a4<T>(x: Box<dyn Su<T>>) -> Box<dyn Debug> { x }
    fn a5<'a, T>(x: Arc<Mutex<dyn FnMut(T) + Send>>) -> Arc<Mutex<dyn FnMut(T) + 'a>> { x }
    fn a6<'a, 'b>(x: Rc<RefCell<dyn Ev<&'b u8>>>) -> Rc<RefCell<dyn Ev<&'b u8> + 'a>> { x }
    fn a7<'b>(x: Rc<dyn Su<&'b u8>>) -> Rc<dyn Ev<&'b u8>> { x }
    fn a8<T>(x: Box<dyn Ev<T> + Send>) -> Box<dyn Ev<T>> { x }
    fn a9<'a, T>(x: Vec<Box<dyn Fn(&T) -> bool + Send + Sync>>) -> Vec<Box<dyn Fn(&T) -> bool + 'a>> { let mut v: Vec<Box<dyn Fn(&T) -> bool + 'a>> = Vec::new(); for f in x { v.push(f) } v }
}
mod dyn_to_dyn {
    use std::{fmt::Debug, cell::*, rc::Rc, sync::*};
    trait Ev<E> { fn e(&self, e: E); } trait Ga<'a>: Debug { fn n(&self) -> &'a str; }
    fn a1<'a, 'b>(x: Box<dyn Ev<&'b str>>) -> Box<dyn Ev<&'b str> + 'a> { x }
    fn a2<'a, 'b>(x: Box<dyn Fn(&'b str) -> u8>) -> Box<dyn Fn(&'b str) -> u8 + 'a> { x }
    fn a3<'a, 'b>(x: Rc<dyn Ga<'b>>) -> Rc<dyn Ga<'b> + 'a> { x }
    fn a4<'a, T>(x: Box<dyn Fn(T) -> T>) -> Box<dyn Fn(T) -> T + 'a> { x }
    fn a5<'a, T>(x: Vec<Box<dyn Ev<T>>>, y: Box<dyn Ev<T> + 'a>) -> Vec<Box<dyn Ev<T> + 'a>> { let mut v: Vec<Box<dyn Ev<T> + 'a>> = vec![y]; for i in x { v.push(i); } v }
    fn a6<'b>(x: Box<dyn Ga<'b>>) -> Box<dyn Debug> { x }
    fn a7<'a, 'b>(x: &'a (dyn Ga<'b> + 'a)) -> &'a dyn Ga<'b> { x }
    fn a8<T>(x: &'static dyn Fn(T)) -> Arc<dyn Fn(T)> { Arc::new(x) }
    fn a9<T>(x: fn(T)) -> Box<dyn Fn(T)> where T: 'static { Box::new(x) }
    struct Bus<E> { l: RefCell<Vec<Rc<dyn Fn(&E)>>> } impl<E> Bus<E> { fn get(&self, i: usize) -> Option<Rc<dyn Fn(&E)>> { self.l.borrow().get(i).cloned() } fn on(&self, f: Rc<dyn Fn(&E)>) { self.l.borrow_mut().push(f) } fn bx(&self, f: Box<dyn Fn(&E)>) -> Box<dyn Fn(&E) + '_> { f } }
}
mod members {
    use std::{fmt::Debug, any::Any, borrow::*, collections::*, future::Future, iter::*, marker::PhantomData, ops::*, pin::Pin, slice, rc::Rc, str::FromStr};
    trait Tl<'a> { type O: 'a; } trait Ts { type O: 'static; } trait Tr { type O; } trait Tg { type G<'x> where Self: 'x; } trait Tb<T> { type O: Deref<Target = T>; } trait Li { type I<'x>: Iterator<Item = &'x Self::T> where Self: 'x; type T; } trait Tw<'a> { type W: 'a where Self: 'a; } struct Rq<'a, T: 'a>(&'a T); struct Qs<T: 'static>(T); struct Wh<'a, T>(PhantomData<&'a T>) where T: 'a;
    impl<'a, T: 'a> Tl<'a> for Vec<T> { type O = T; }
    impl<'a, 'b: 'a> Tl<'a> for &'b str { type O = &'b str; }
    impl<'a, T> Tl<'a> for &'a [T] { type O = &'a T; }
    impl<'a, T: 'a> Tl<'a> for (T,) { type O = Box<dyn Fn(&'a T) -> T + 'a>; }
    impl<'a> Tl<'a> for u8 { type O = fn(&u8) -> &u8; }
    impl<'a, T> Tl<'a> for Option<Rq<'a, T>> { type O = Rq<'a, T>; }
    impl<'a, 'b, T> Tl<'a> for Rq<'a, &'b T> { type O = &'b T; }
    impl<T: 'static> Ts for Vec<T> { type O = T; } impl<T> Ts for Qs<T> { type O = Vec<T>; } impl<T: Any> Ts for Option<T> { type O = Rc<T>; } impl Ts for str { type O = Box<dyn for<'x> Fn(&'x str) -> &'x str>; } impl<T> Ts for [T] { type O = usize; } impl<T: Ts> Ts for (T,) { type O = T::O; } impl<T: Tr> Ts for (T, u8) where T::O: 'static { type O = T::O; }
    impl<'a, T> Tr for &'a T { type O = &'a T; } impl<'a, T: ?Sized> Tr for &'a mut T { type O = &'a mut T; } impl<'a, T> Tr for Rq<'a, T> { type O = &'a T; } impl<'a, 'b, T> Tr for (&'a &'b T,) { type O = &'a T; } impl<'a, 'b, T> Tr for (&'a [&'b T], u8) { type O = Rq<'a, &'b T>; } impl<'a, T: Tr> Tr for (&'a T, u16) { type O = Wh<'a, T>; } impl<'a, T> Tr for Wh<'a, T> { type O = slice::Iter<'a, T>; } impl<T: Tr> Tr for Vec<T> { type O = Vec<T::O>; } impl<'a, T: ToOwned + ?Sized> Tr for Cow<'a, T> { type O = Cow<'a, T>; } impl<'a, T> Tr for (&'a dyn Fn(T), T) { type O = &'a T; }
    impl<T> Tg for Vec<T> { type G<'x> = &'x T where T: 'x; } impl<T, const N: usize> Tg for [T; N] { type G<'x> = slice::Iter<'x, T> where Self: 'x; } impl<'b, T> Tg for &'b mut [T] { type G<'x> = &'x mut [T] where Self: 'x; } impl<K, V> Tg for HashMap<K, V> { type G<'x> = (&'x K, &'x mut V) where Self: 'x; } impl<'b> Tg for Cow<'b, str> { type G<'x> = &'x Cow<'b, str> where 'b: 'x; } impl<T: Tg> Tg for Box<T> { type G<'x> = T::G<'x> where T: 'x; } impl<A: Tg, B: Tg> Tg for (A, B) { type G<'x> = (A::G<'x>, &'x B) where Self: 'x; }
    impl<T> Tb<T> for Vec<T> { type O = Box<T>; } impl<'a, T> Tb<T> for &'a [T] { type O = &'a T; } impl<T: 'static> Tb<T> for u8 { type O = &'static T; }
    impl<T> Li for Vec<T> { type I<'x> = slice::Iter<'x, T> where Self: 'x; type T = T; } impl<T> Li for [T] { type I<'x> = Rev<slice::Iter<'x, T>> where T: 'x; type T = T; } impl<T> Li for Option<T> { type I<'x> = Box<dyn Iterator<Item = &'x T> + 'x> where Self: 'x; type T = T; }
    impl<'a, T> Tw<'a> for Vec<T> { type W = &'a T where Self: 'a; } impl<'a, 'b> Tw<'a> for &'b u8 { type W = &'a &'b u8 where 'b: 'a; }
    struct Ch<'a, T> { v: &'a [T], n: usize } impl<'a, T> Iterator for Ch<'a, T> { type Item = &'a [T]; fn next(&mut self) -> Option<&'a [T]> { if self.v.is_empty() { return None; } let (a, b) = self.v.split_at(self.n.min(self.v.len())); self.v = b; Some(a) } } impl<'a, T: 'a> IntoIterator for &'a Ch<'a, T> { type Item = &'a T; type IntoIter = slice::Iter<'a, T>; fn into_iter(self) -> slice::Iter<'a, T> { self.v.iter() } }
    struct My<T>(Vec<T>); impl<T> Deref for My<T> { type Target = [T]; fn deref(&self) -> &[T] { &self.0 } } impl<T> Index<usize> for My<T> { type Output = T; fn index(&self, i: usize) -> &T { &self.0[i] } } impl<'s, T> IntoIterator for &'s My<T> { type Item = &'s T; type IntoIter = slice::Iter<'s, T>; fn into_iter(self) -> slice::Iter<'s, T> { self.0.iter() } } impl<'s, T> IntoIterator for &'s mut My<T> { type Item = &'s mut T; type IntoIter = slice::IterMut<'s, T>; fn into_iter(self) -> slice::IterMut<'s, T> { self.0.iter_mut() } } impl<T> IntoIterator for My<T> { type Item = T; type IntoIter = std::vec::IntoIter<T>; fn into_iter(self) -> std::vec::IntoIter<T> { self.0.into_iter() } } impl<'a, T: Clone> Add<&'a My<T>> for &'a My<T> { type Output = My<T>; fn add(self, o: &'a My<T>) -> My<T> { My(self.0.iter().chain(&o.0).cloned().collect()) } } impl<'a, 'b, T: Clone> Mul<&'b My<T>> for &'a My<T> { type Output = (&'a T, &'b T); fn mul(self, o: &'b My<T>) -> (&'a T, &'b T) { (&self.0[0], &o.0[0]) } } impl<A: 'static> FromIterator<A> for My<A> { fn from_iter<I: IntoIterator<Item = A>>(i: I) -> Self { My(i.into_iter().collect()) } }
    trait Sv<R> { type Rs; type Er: Debug + Send + 'static; type Fu: Future<Output = Result<Self::Rs, Self::Er>>; fn call(&mut self, r: R) -> Self::Fu; } struct Lg<S>(S); impl<S: Sv<R>, R> Sv<R> for Lg<S> where S::Fu: 'static { type Rs = S::Rs; type Er = S::Er; type Fu = Pin<Box<dyn Future<Output = Result<S::Rs, S::Er>>>>; fn call(&mut self, r: R) -> Self::Fu { Box::pin(self.0.call(r)) } }
    trait Pt: Sized { type A: Any; type B: 'static + Clone; const N: usize; } impl<X: Clone + 'static, Y: Pt> Pt for (X, PhantomData<Y>) { type A = (X, Y::A); type B = Y::B; const N: usize = 1 + Y::N; } mod m { pub trait Q<'q> { type Z: ?Sized + 'q; } impl<'q, 'r: 'q, T: ?Sized + 'r> Q<'q> for &'r T { type Z = T; } impl<'q> Q<'q> for () { type Z = dyn Fn(&'q u8) + 'q; } }
}
mod closures_boxed {
    use std::{fmt::Debug, any::Any, rc::Rc, cell::*, collections::*, sync::mpsc, thread};
    fn a1<T>(x: &T, n: u8) -> Box<dyn Fn() -> u8> { Box::new(move || n) }
    fn a2<'a, T: Debug>(x: &'a T) -> Box<dyn Fn() -> String + 'a> { Box::new(move || format!("{x:?}")) }
    fn a3<T: Debug>(x: &T) -> Box<dyn Fn() -> String> { let s = format!("{x:?}"); Box::new(move || s.clone()) }
    fn a4<T: Debug>(x: T) -> thread::JoinHandle<usize> { let n = format!("{x:?}"); thread::spawn(move || n.len()) }
    fn a5<T, F: FnOnce(T) -> u8>(x: T, f: F) -> Rc<dyn Fn(u8) -> u8> { let n = f(x); Rc::new(move |y| y + n) }
    fn a6<'a, T>(v: &'a [T]) -> Box<dyn Fn(usize) -> bool> { let n = v.len(); let g = move |i| i < n; Box::new(move |i| g(i)) }
    fn a7<'a, T: Clone>(v: &'a [T]) -> impl Iterator<Item = T> + 'a { (0..v.len()).map(move |i| v[i].clone()) }
    fn a8<T>(v: Vec<T>) -> usize { let c = Rc::new(Cell::new(0)); let d = c.clone(); let f: Box<dyn Fn()> = Box::new(move || d.set(d.get() + 1)); for _ in v { f() } c.get() }
    struct Rg<T> { v: Vec<T>, l: Vec<Box<dyn Fn(&str) -> bool>> } impl<T: Debug> Rg<T> { fn w(&mut self, s: &str) -> &mut Self { let s = s.to_string(); self.l.push(Box::new(move |x| x == s)); self } fn m<'s>(&'s self) -> Box<dyn Fn(usize) -> &'s T + 's> { Box::new(move |i| &self.v[i]) } fn k(&self) -> Box<dyn FnMut() -> usize> { let mut n = self.v.len(); Box::new(move || { n += 1; n }) } }
    fn b1<T: Sync>(v: Vec<T>) -> usize { let (t, r) = mpsc::channel(); let n = v.len(); thread::spawn(move || t.send(n).unwrap()); thread::scope(|s| { s.spawn(|| v.len()).join().unwrap() }) + r.recv().unwrap() }
    fn mk<T: Default>() -> T { T::default() }
    fn b2<T: Default + 'static>() -> Box<dyn Fn() -> T> { Box::new(mk::<T>) }
    fn b3<'a, T: Default + 'a>() -> Box<dyn Fn() -> T + 'a> { Box::new(|| mk::<T>()) }
    fn b4<T: Default>() -> Box<dyn Fn() -> T> { Box::new(|| mk::<T>()) }
    fn b5<T: Default>() -> Box<dyn Fn() -> T> { Box::new(|| T::default()) }
    fn b6() -> Box<dyn Fn() -> u8> { Box::new(mk::<u8>) }
}
mod boxed_filters {
    use std::{fmt::Debug, rc::Rc, cell::*, thread};
    struct Fl<T> { p: Vec<Box<dyn Fn(&T) -> bool>> }
    impl<T> Default for Fl<T> { fn default() -> Self { Fl { p: vec![Box::new(|_| true)] } } }
    impl<T: PartialOrd> Fl<T> { fn min(&mut self, n: usize) { self.p.push(Box::new(move |x| std::mem::size_of_val(x) > n)) } }
    fn c1<T>() -> Rc<dyn Fn(T) -> T> { Rc::new(|x| x) }
    fn c2<T: Clone>(n: usize) -> Box<dyn Fn(&T) -> Vec<T>> { Box::new(move |x| vec![x.clone(); n]) }
    fn c3<'b, T: 'static>(s: &'b str) -> Box<dyn Fn(&'b str) -> usize> { Box::new(|x| x.len()) }
    fn c4<T>(f: impl Fn(&T) -> u8 + 'static) -> Box<dyn Fn(&T) -> u8> { Box::new(f) }
    fn c5<T: Debug, F: Fn(&T) + 'static>(f: F) -> Box<dyn Fn(&T)> { Box::new(move |x| f(x)) }
    fn c6<'a, T: 'a>(f: &'a dyn Fn(&T) -> u8) -> Box<dyn Fn(&T) -> u8 + 'a> { Box::new(move |x| f(x)) }
}
mod kinds {
    use std::{any::Any, fmt::Debug, rc::Rc};
    trait Tk { fn t(&self) {} } impl<X> Tk for X {}
    fn mk<T>() {} fn ml<'a>(x: &'a u8) {} struct Me<T>(T); impl<T> Me<T> { fn m() {} }
    fn l2<'a>(f: fn(&'a u8)) -> Box<dyn Tk> { Box::new(f) }
    fn r2<T: 'static>() -> Box<dyn Fn()> { Box::new(mk::<T>) }
    fn r3<T>() -> Box<dyn Tk> { Box::new((|x: T| x, 1)) }
    fn r4<T>() -> Box<dyn Tk> { Box::new(Some(|x: &T| ())) }
    fn r5<T: 'static>(f: fn(T)) -> Box<dyn Fn(T)> { Box::new(f) }
    fn r6<T: 'static>(x: Box<dyn Iterator<Item = T>>) -> Box<dyn Tk> { Box::new(x) }
    fn r7<'a>(s: &'a u8) -> Box<dyn Fn(&'a u8) -> &'a u8> { Box::new(|x| x) }
    fn r8<T>() -> Box<dyn Tk> { let f = |x: T| x; Box::new(move || { let g = &f; }) }
    fn r9<'a>() -> Box<dyn Fn(&'a u8)> { Box::new(ml) }
    fn s1<T>() -> Box<dyn Tk> { let f = |x: T| { mk::<T>() }; Box::new([f, f]) }
}
mod opaque_dropped {
    fn pipe<'a>(v: &'a [String]) -> impl Iterator<Item = &'a str> + 'a { v.iter().map(String::as_str).skip_while(|s| s.is_empty()).take_while(|s| s.len() < 9) }
    fn o1() -> usize { let v = vec![String::from("a")]; let mut p = pipe(&v).peekable(); let n = p.peek().map_or(0, |s| s.len()); n + p.count() }
    fn o2(v: &[String]) -> Vec<&str> { let mut a = Some(Box::new(pipe(v))); let b = pipe(v).chain(a.take().unwrap()); b.fuse().collect() }
}
// a generic associated type's own arguments in a bound, `Parse<Out<'s> = Vec<&'s str>>` (the four modules after it are adb464's)
mod gat {
    pub trait Parse { type Out<'s>; fn parse<'s>(&self, s: &'s str) -> Self::Out<'s>; }
    pub fn count<P>(p: &P) -> usize where P: for<'s> Parse<Out<'s> = Vec<&'s str>> { p.parse("a b").len() }
    trait Fam { type Of<T>: Clone; fn mk<T: Clone>(t: T) -> Self::Of<T>; }
    fn two<F: Fam<Of<u8> = Vec<u8>> + Fam<Of<u16> = Option<u16>>>() -> usize { F::mk(1u8).len() + F::mk(2u16).map_or(0, |x| x as usize) }
    trait Len { type It<'a>: Iterator where Self: 'a; fn it<'a>(&'a self) -> Self::It<'a>; }
    fn sum<L: for<'x> Len<It<'x> = std::slice::Iter<'x, u8>>>(l: &L) -> u8 { let mut s = 0; for x in l.it() { s += *x; } l.it().as_slice().len() as u8 + s }
    struct W; impl Parse for W { type Out<'s> = Vec<&'s str>; fn parse<'s>(&self, s: &'s str) -> Vec<&'s str> { s.split(' ').collect() } }
    struct V(Vec<u8>); impl Len for V { type It<'a> = std::slice::Iter<'a, u8>; fn it<'a>(&'a self) -> Self::It<'a> { self.0.iter() } }
    fn all() { count(&W); sum(&V(vec![1])); }
}
mod s036 { pub trait Parse { type Out<'s>; fn parse<'s>(&self, s: &'s str) -> Self::Out<'s>; } pub struct Word; impl Parse for Word { type Out<'s> = Vec<&'s str>; fn parse<'s>(&self, s: &'s str) -> Vec<&'s str> { s.split_whitespace().collect() } } pub fn count<P>(p: &P) -> usize where P: for<'s> Parse<Out<'s> = Vec<&'s str>> { let owned = String::from("a b"); p.parse(&owned).len() } pub fn f() -> usize { count(&Word) } }
mod t01 { pub trait L { type I<'a> where Self: 'a; fn get<'a>(&'a self) -> Self::I<'a>; } pub struct S(u32); impl L for S { type I<'a> = &'a u32; fn get<'a>(&'a self) -> &'a u32 { &self.0 } } pub fn g<T>(t: &T) -> u32 where T: for<'x> L<I<'x> = &'x u32> { *t.get() } pub fn f() -> u32 { g(&S(1)) } }
mod t02 { pub trait L { type I<'a>; fn get<'a>(&self, x: &'a u32) -> Self::I<'a>; } pub struct S; impl L for S { type I<'a> = Option<&'a u32>; fn get<'a>(&self, x: &'a u32) -> Option<&'a u32> { Some(x) } } pub fn g<T: for<'x> L<I<'x> = Option<&'x u32>>>(t: T) -> u32 { let v = 3; t.get(&v).copied().unwrap_or(0) } pub fn f() -> u32 { g(S) } }
mod t08 { pub trait K { type V<'a> where Self: 'a; fn view<'a>(&'a self) -> Self::V<'a>; } pub struct S(Vec<u32>); impl K for S { type V<'a> = std::slice::Iter<'a, u32>; fn view<'a>(&'a self) -> Self::V<'a> { self.0.iter() } } pub fn total<T>(t: &T) -> u32 where T: for<'a> K<V<'a> = std::slice::Iter<'a, u32>> { t.view().sum() } pub fn f() -> u32 { total(&S(vec![1, 2])) } }
// two opaque types compared: one's bound names a lifetime of its function's own arguments
mod shift {
    fn both<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T]) -> impl Iterator<Item = (&'a str, &'b T)> { v.iter().map(String::as_str).zip(w) }
    fn o1<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T]) -> impl Iterator<Item = (&'a str, &'b T)> { both(v, w) }
    fn o2<'a, 'b>(v: &'a [String], w: &'b [u8]) -> impl Iterator<Item = (&'a str, &'b u8)> { let x = both(v, w); x }
    struct Hold<I>(I);
    fn o3<'a, 'b>(v: &'a [String], w: &'b [u8]) -> Hold<impl Iterator<Item = (&'a str, &'b u8)>> { Hold(both(v, w)) }
    fn o4<'a, 'b>(v: &'a [String], w: &'b [u8]) -> Vec<Box<dyn Iterator<Item = (&'a str, &'b u8)> + 'b>> where 'a: 'b { vec![Box::new(both(v, w))] }
    fn o5(w: &[u8]) -> usize { let mut s = vec![String::from("a")]; let mut keep = Vec::new(); let n = both(&s, w).map(|x| { keep.push(x.1); 1 }).count(); s.push(String::new()); n + keep.len() }
    fn three<'a, 'b, 'c, T: 'b + 'c>(v: &'a [String], w: &'b [T], z: &'c [T]) -> impl Iterator<Item = (&'c T, &'a str, &'b T)> + use<'a, 'b, 'c, T> { z.iter().zip(v).zip(w).map(|((a, b), c)| (a, b.as_str(), c)) }
    fn o6<'a, 'b, 'c>(v: &'a [String], w: &'b [u8], z: &'c [u8]) -> impl Iterator<Item = (&'c u8, &'a str, &'b u8)> { three(v, w, z) }
    fn o7(w: &[u8]) -> usize { let mut t = vec![1u8]; let mut s = vec![String::new()]; let a = three(&s, w, &t).count(); t.push(1); s.clear(); a }
}
fn main() {}
