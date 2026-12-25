//# regions-accepted-6
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{any::Any, collections::HashMap, error::Error, fmt::Debug, rc::Rc};
// what a trait object's arguments ask, right programs: its trait's own are the same on both sides, its binder's are nobody's
trait Ev<E> { fn e(&self, e: E); fn g(&self) -> E; }
trait Ga<'a> { fn n(&self) -> &'a str; }
trait Su<E>: Ev<E> { fn s(&self) -> E; }
struct W<'w>(&'w u8);
impl<'w> Ev<&'w u8> for W<'w> { fn e(&self, e: &'w u8) {} fn g(&self) -> &'w u8 { self.0 } }
impl<'w> Su<&'w u8> for W<'w> { fn s(&self) -> &'w u8 { self.0 } }
impl<'w> Ga<'w> for W<'w> { fn n(&self) -> &'w str { "" } }
struct Nul;
impl<E: Default> Ev<E> for Nul { fn e(&self, e: E) {} fn g(&self) -> E { E::default() } }
struct Hs<'a> { m: HashMap<&'a str, Box<dyn Fn(&'a str) -> usize + 'a>>, o: Option<Box<dyn FnOnce(&'a u8) -> &'a u8 + 'a>> }
fn eat<T>(t: T) {}
fn a1<'a>(v: &'a [u8]) -> Box<dyn Iterator<Item = &'a u8> + 'a> { Box::new(v.iter()) }
fn a2<'a>(v: &'a [u8]) -> Vec<&'a u8> { let mut r = vec![]; for x in a1(v) { r.push(x) } r.extend(a1(v)); let mut i = a1(v); if let Some(x) = i.next() { r.push(x) } r }
fn a3<'a: 'b, 'b>(x: Box<dyn Iterator<Item = &'a u8> + 'a>) -> Box<dyn Iterator<Item = &'b u8> + 'b> { Box::new(x.map(|r| r)) }
fn a4<'a>(i: &mut dyn Iterator<Item = &'a str>) -> Option<&'a str> { let a = i.next()?; let b = i.next(); b.or(Some(a)) }
fn a5(s: &str) -> usize { let mut i = s.split(' '); a4(&mut i).map_or(0, |x| x.len()) }
fn b1(f: &dyn Fn(&u8) -> &u8) -> u8 { let a = 1; let r = *f(&a); { let b = 2; r + *f(&b) } }
fn b2<'a>(f: &dyn for<'x> Fn(&'x u8, &'a u8) -> &'a u8, y: &'a u8) -> &'a u8 { let r = { let t = 3; f(&t, y) }; r }
fn b3<'a>(f: &mut dyn FnMut(&mut Vec<&'a str>), v: &mut Vec<&'a str>, s: &'a str) { f(v); v.push(s); f(v) }
fn b4(f: &dyn Fn(&dyn Fn(&u8) -> bool, &u8) -> bool) -> bool { let x = 1; f(&|y| *y == x, &x) }
fn b5<'a>(h: &mut Hs<'a>, k: &'a str, y: &'a u8) -> Option<&'a u8> { let n = h.m.get(k)?(k); let f = h.o.take()?; Some(f(y)) }
fn b6<'a>(k: &'a str) -> Hs<'a> { let mut h = Hs { m: HashMap::new(), o: None }; h.m.insert(k, Box::new(move |s| s.len() + k.len())); h.o = Some(Box::new(|x| x)); h }
fn c1<'b>(y: &'b u8) -> Box<dyn Ev<&'b u8> + 'b> { Box::new(W(y)) }
fn c2<'b>(y: &'b u8) -> Rc<dyn Ga<'b> + 'b> { Rc::new(W(y)) }
fn c3<'b>(y: &'b u8) -> &'b u8 { let x = c1(y); x.e(y); let r = x.g(); r }
fn c4<'a, 'b>(x: &'a dyn Ev<&'b u8>, y: &'b u8) -> &'b u8 { let w = x; w.e(y); let v = [w, x]; v[0].g() }
fn c5<'b>(x: Box<dyn Su<&'b u8> + 'b>, y: &'b u8) -> Box<dyn Ev<&'b u8> + 'b> { x.e(y); eat(x.g()); eat(x.s()); x }
fn c6<'b>(y: &'b u8) -> &'b u8 { let s: &dyn Su<&u8> = &W(y); let e: &dyn Ev<&u8> = s; e.g() }
fn c7(x: &dyn Ev<&'static str>) -> &'static str { x.e("a"); x.g() }
fn c8<'b>(y: &'b str) -> Box<dyn Ev<&'b str>> { let n: Box<dyn Ev<&'b str>> = Box::new(Nul); n.e(y); n }
fn c9(x: &dyn for<'q> Ga<'q>) -> usize { x.n().len() }
fn d0<'a>(x: &W<'static>, y: &'a u8) { x.e(y) }
fn d1(x: Box<dyn Any>) -> Option<Box<String>> { x.downcast::<String>().ok() }
fn d2<'a>(s: &'a str) -> Result<u8, Box<dyn Error + 'a>> { if s.is_empty() { return Err("no".into()); } if s.len() > 3 { Err(Box::<dyn Error>::from(s))? } Ok(s.parse::<u8>()?) }
fn d3<'a, T: Debug + 'a>(v: &'a [T]) -> Vec<&'a dyn Debug> { let mut r: Vec<&dyn Debug> = vec![]; for x in v { r.push(x) } r.push(&v[0]); r }
fn d4<'a, E: 'a>(x: Vec<Box<dyn Ev<E> + 'a>>, e: Vec<E>) -> Vec<E> { for (a, b) in x.iter().zip(e) { a.e(b) } x.iter().map(|a| a.g()).collect() }
fn d5(n: u8) -> u8 { let mut v: Vec<Box<dyn Fn(&u8) -> u8>> = vec![Box::new(move |x| x + n)]; v.push(Box::new(|x| *x)); let l = 4; v.iter().map(|f| f(&l)).sum() }
// what a `fn` pointer's lifetimes ask: the parameters' outlive the other way
fn id(x: &u8) -> &u8 { x }
fn two<'x>(a: &'x u8, b: &'x u8) -> &'x u8 { a }
fn st(x: &'static u8) -> &'static u8 { x }
struct Op<'a> { n: &'a str, f: fn(&'a u8) -> &'a u8, g: fn(&u8) -> &u8 }
fn p1<'a>(f: fn(&'a u8)) -> fn(&'static u8) { f }
fn p2<'a>(f: fn() -> &'static u8) -> fn() -> &'a u8 { f }
fn p4<'a>() -> fn(&'a u8) -> &'a u8 { id }
fn p5<'a>() -> (fn(&'a u8, &'a u8) -> &'a u8, fn(&'static u8) -> &'a u8) { (two, st) }
fn p6(f: fn(&u8) -> &u8) -> u8 { let a = 1; let r = *f(&a); { let b = 2; r + *f(&b) } }
fn p7<'a>(o: &Op<'a>, y: &'a u8) -> &'a u8 { let t = 1; let z = *(o.g)(&t); (o.f)(y) }
fn p8<'a>(n: &'a str) -> [Op<'a>; 2] { [Op { n, f: id, g: id }, Op { n, f: |x| x, g: |x| x }] }
fn p9<'a>(v: &[&'a u8]) -> Vec<Option<&'a u8>> { let f: fn(&'a u8) -> Option<&'a u8> = Some; v.iter().map(|x| f(x)).collect() }
fn q1<'a>(c: bool, f: fn(&'a u8) -> &'a u8, y: &'a u8) -> &'a u8 { let k: fn(&'a u8) -> &'a u8 = id; let g = if c { f } else { k }; let l = [f, k, g]; let mut m = HashMap::new(); m.insert(1, f); m.insert(2, id); l[0](m[&1](g(y))) }
fn q2(f: fn(fn(&u8) -> &u8, &u8) -> u8) -> u8 { let x = 3; f(id, &x) + f(|y| y, &x) }
fn q3<'a, T>(f: fn(&'a T) -> &'a str, t: &'a T) -> &'a str { let g = f; g(t) }
fn q4<'a>(f: unsafe fn(&'a u8) -> &'a u8, y: &'a u8) -> &'a u8 { unsafe { f(y) } }
fn q5(s: &str) -> usize { let f: fn(&str) -> &str = str::trim; let t = String::from("b"); f(s).len() + f(&t).len() }
fn q6<'a>(v: &'a [String], f: fn(&'a String) -> &'a str) -> Vec<&'a str> { let a: Vec<&'a str> = v.iter().map(String::as_str).collect(); let b = v.iter().map(f); a.into_iter().chain(b).filter(|x| !str::is_empty(x)).collect() }
fn q7<'a>(v: Option<&'a u8>) -> Option<&'a u8> { let b = Box::new(id) as Box<dyn Fn(&'a u8) -> &'a u8>; let c: &dyn Fn(&u8) -> &u8 = &id; { let t = 1; c(&t); } v.map(id).map(b).map(c) }
fn q8<'a>(v: Vec<&'a str>) -> Vec<String> { let mut r: Vec<String> = v.iter().copied().map(str::to_owned).collect(); r.extend(v.into_iter().map(String::from)); r.sort_by(Ord::cmp); r.sort_by_key(String::len); r }
mod chains {
    use std::{fmt::{self, Debug, Display}, any::{Any, TypeId}, error::Error, rc::Rc, sync::Arc, cell::*, collections::*, marker::PhantomData, ops::*, iter::*, borrow::Borrow, hash::Hash};
    fn a1<T: Default>(n: u8) -> Box<dyn Iterator<Item = u8>> { Box::new((0..n).filter(|_| { let t = T::default(); std::mem::needs_drop::<T>() }).map(|x| x + 1)) }
    fn a2<'a, T: Clone + 'a>(v: &'a [T], f: impl Fn(&T) -> bool + 'a) -> Box<dyn Iterator<Item = (usize, T)> + 'a> { Box::new(v.iter().enumerate().filter(move |(_, x)| f(x)).map(|(i, x)| (i, x.clone()))) }
    fn a3<T, U, V>(f: impl Fn(T) -> U + 'static, g: impl Fn(U) -> V + 'static) -> Box<dyn Fn(T) -> V> { Box::new(move |x| g(f(x))) }
    type Nx<R> = Rc<dyn Fn(&R) -> String>; fn a4<R>(m: Vec<Box<dyn Fn(&R, Nx<R>) -> String>>, e: Nx<R>) -> Nx<R> where R: 'static { m.into_iter().rev().fold(e, |n, w| Rc::new(move |r| w(r, n.clone()))) }
    struct Bl<S> { s: S, t: Vec<Box<dyn Fn(&mut S)>> } impl<S: Default> Bl<S> { fn new() -> Self { Bl { s: S::default(), t: vec![] } } fn set<V: Clone + 'static>(mut self, v: V, f: fn(&mut S, V)) -> Self where S: 'static { self.t.push(Box::new(move |s| f(s, v.clone()))); self } fn go(mut self) -> S { for t in &self.t { t(&mut self.s) } self.s } fn id(mut self) -> Self { self.t.push(Box::new(|_| {})); self } }
    trait Vi<'t> { type R; fn n(&mut self, x: &'t Ex) -> Self::R; } enum Ex { N(i64), A(Box<Ex>, Box<Ex>) } impl Ex { fn ac<'t, V: Vi<'t> + ?Sized>(&'t self, v: &mut V) -> V::R { v.n(self) } fn wk<'t>(&'t self, f: &mut dyn FnMut(&'t Ex)) { f(self); if let Ex::A(a, b) = self { a.wk(f); b.wk(f) } } fn lv(&self) -> Vec<&i64> { let mut o = vec![]; self.wk(&mut |e| if let Ex::N(n) = e { o.push(n) }); o } } struct Dp<'t>(Vec<&'t Ex>); impl<'t> Vi<'t> for Dp<'t> { type R = Option<&'t i64>; fn n(&mut self, x: &'t Ex) -> Self::R { self.0.push(x); match x { Ex::N(n) => Some(n), Ex::A(a, b) => a.ac(self).or_else(|| b.ac(self)) } } }
    #[derive(Debug)] struct Er<'e> { s: &'e str, c: Option<Box<dyn Error + 'e>> } impl<'e> Display for Er<'e> { fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result { f.write_str(self.s) } } impl<'e> Error for Er<'e> {} fn a5<'e>(s: &'e str) -> Result<i64, Box<dyn Error + 'e>> { s.parse::<i64>().map_err(|e| Box::new(Er { s, c: Some(Box::new(e)) }) as Box<dyn Error + 'e>) } fn a6(s: &str) -> Result<i64, Box<dyn Error + '_>> { let n = a5(s)?; if n < 0 { Err("neg")? } Ok(n) } fn a7<'a>(e: &'a (dyn Error + 'static)) -> Option<&'a fmt::Error> { let mut c = Some(e); while let Some(e) = c { if let Some(f) = e.downcast_ref() { return Some(f); } c = e.source(); } None }
    #[derive(Default)] struct Wd { r: HashMap<TypeId, Box<dyn Any>>, h: HashMap<TypeId, Vec<Box<dyn Fn(&dyn Any)>>> } impl Wd { fn ins<T: Any>(&mut self, t: T) -> Option<Box<T>> { self.r.insert(TypeId::of::<T>(), Box::new(t)).and_then(|b| b.downcast().ok()) } fn get<T: Any>(&self) -> Option<&T> { self.r.get(&TypeId::of::<T>())?.downcast_ref() } fn on<E: Any>(&mut self, f: impl Fn(&E) + 'static) { self.h.entry(TypeId::of::<E>()).or_default().push(Box::new(move |a| if let Some(e) = a.downcast_ref::<E>() { f(e) })) } fn em<E: Any>(&self, e: &E) { self.h.get(&TypeId::of::<E>()).into_iter().flatten().for_each(|h| h(e)) } }
    struct Mm<K, V, F: Fn(&K) -> V> { f: F, m: RefCell<HashMap<K, Rc<V>>> } impl<K: Hash + Eq + Clone, V, F: Fn(&K) -> V> Mm<K, V, F> { fn g(&self, k: &K) -> Rc<V> { if let Some(v) = self.m.borrow().get(k) { return v.clone(); } let v = Rc::new((self.f)(k)); self.m.borrow_mut().insert(k.clone(), v.clone()); v } } fn a8<'a, K: Hash + Eq + Clone + 'a, V: 'a>(f: impl Fn(&K) -> V + 'a) -> Box<dyn Fn(&K) -> Rc<V> + 'a> { let m = Mm { f, m: RefCell::default() }; Box::new(move |k| m.g(k)) }
    struct Sg<'s, T> { d: &'s mut Vec<T>, u: Option<Box<dyn FnOnce(&mut Vec<T>) + 's>> } impl<'s, T> Drop for Sg<'s, T> { fn drop(&mut self) { if let Some(u) = self.u.take() { u(self.d) } } } fn a9<'s, T: Clone + 's>(d: &'s mut Vec<T>) -> Sg<'s, T> { let o = d.clone(); Sg { d, u: Some(Box::new(move |v| *v = o)) } } fn b1<'s, T>(d: &'s mut Vec<T>) -> Sg<'s, T> { let n = d.len(); Sg { d, u: Some(Box::new(move |v| v.truncate(n))) } }
}
// a type parameter's trait, by the function's clauses
fn e1<'a, E: Ev<&'a u8>>(x: &E, y: &'a u8) -> &'a u8 { x.e(y); x.g() }
fn e2<'a, 'b, E: Ev<&'a u8> + Ev<&'b str>>(x: &E, y: &'a u8, z: &'b str) { x.e(y); x.e(z) }
fn e3<E: for<'x> Ev<&'x u8>>(x: &E) { { let t = 1; x.e(&t); } x.e(&2) }
fn e4<'a, F: Fn(&u8, &'a u8) -> &'a u8>(f: F, y: &'a u8) -> &'a u8 { let r = { let t = 1; f(&t, y) }; r }
fn e5<'a, E: Su<&'a u8>>(x: E, y: &'a u8) -> &'a u8 { x.e(y); { let z = x.s(); x.e(z); } x.g() }
fn e6<'a, 'b, E>(x: E, y: &'b u8) where E: Ev<&'b u8>, &'a u8: PartialEq { x.e(y) }
impl<'z, E: Ev<&'z u8>> Hz<'z, E> { fn m(&self) -> &'z u8 { self.0.e(self.1); self.0.g() } fn n<'k>(&'k self) -> &'k u8 { self.0.g() } }
struct Hz<'z, E>(E, &'z u8);
// what an iterator gives, by an opaque type's bound or by a function that is an argument
mod items {
    use std::{collections::*, iter::*, future::Future, ops::Deref};
    fn pipe<'a>(v: &'a [String]) -> impl Iterator<Item = &'a str> + 'a { v.iter().map(String::as_str) }
    fn left(v: &[String]) -> impl Iterator<Item = &str> { v.iter().map(String::as_str) }
    fn nest<'a>(v: &'a [String]) -> impl Iterator<Item = impl Iterator<Item = &'a str> + 'a> + 'a { v.iter().map(|s| s.split(' ')) }
    fn both<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T]) -> impl Iterator<Item = (&'a str, &'b T)> { v.iter().map(String::as_str).zip(w) }
    fn i1<'a>(v: &'a [String]) -> Option<&'a str> { let mut p = pipe(v).peekable(); p.peek().copied()?; p.next() }
    fn i2(v: &[String]) -> Vec<&str> { pipe(v).chain(left(v)).chain(v.iter().map(String::as_str)).fuse().skip(1).collect() }
    fn i3(v: &[String]) -> Option<&str> { nest(v).next()?.next().or(nest(v).flatten().last()) }
    fn i4<'a, 'b, T>(v: &'a [String], w: &'b [T]) -> (Option<&'a str>, Option<&'b T>) { (both(v, w).next().map(|x| x.0), both(v, w).next().map(|x| x.1)) }
    fn i5<'s>() -> Option<&'s str> { let r: Option<&'static str> = ["a", "b"].iter().copied().map(str::trim).next(); r }
    fn i6<T: Clone, I: Iterator<Item = T>>(i: I) -> impl Iterator<Item = (T, usize)> { i.map(|t| (t.clone(), 1)).chain(empty()) }
    fn i7<'a>(v: &'a [String]) -> Option<&'a str> { let w = vec![3u8]; let r = i6(pipe(v)).next().map(|p| p.0); let n = i6(w.iter()).count(); if n > 0 { r } else { None } }
    fn i8(v: &[String]) -> BTreeMap<&str, usize> { let mut m = BTreeMap::new(); for s in left(v) { *m.entry(s).or_insert(0) += 1; } m.into_iter().map(|(a, b)| (a, b)).collect() }
    fn i9<'a>(v: &'a mut Vec<String>) -> impl Iterator<Item = &'a mut String> { v.iter_mut().filter(|s| !s.is_empty()) }
    fn ia(v: &mut Vec<String>) -> usize { for s in i9(v) { s.push('a'); } let n = i9(v).next().map(|s| s.len()); v.push(String::new()); n.unwrap_or(0) }
    struct Ow { v: Vec<String> } impl Ow { fn it(&self) -> impl Iterator<Item = &str> + '_ { self.v.iter().map(|s| s.as_str()) } fn de<'k>(&'k self) -> impl Deref<Target = [String]> + 'k { &self.v[..] } }
    fn ib(o: &Ow) -> (Vec<&str>, usize) { let n = o.de().len(); (o.it().rev_all(), n) }
    trait Ra: Iterator + Sized { fn rev_all(self) -> Vec<Self::Item> { let mut v: Vec<_> = self.collect(); v.reverse(); v } } impl<I: Iterator> Ra for I {}
    fn ic<'a, F: Fn(&'a str) -> bool + 'a>(v: &'a [String], f: F) -> impl Iterator<Item = &'a str> + 'a { pipe(v).filter(move |s| f(s)) }
    fn id<'a>(v: &'a [String], k: &str) -> Option<&'a str> { let n = k.len(); let r = ic(v, move |s| s.len() > n).max(); r }
    fn ie(v: &[Vec<u8>]) -> Vec<&u8> { v.iter().flat_map(IntoIterator::into_iter).chain(v.iter().filter_map(|x| x.first())).chain(v.iter().filter_map(Vec::<u8>::last_of)).collect() }
    trait La { fn last_of(&self) -> Option<&u8>; } impl La for Vec<u8> { fn last_of(&self) -> Option<&u8> { self.last() } }
    fn ig<'a>(v: &'a [&'a str]) -> Vec<String> { let mut o: Vec<String> = v.iter().copied().map(String::from).collect(); let t = String::from("b"); o.extend(once(t.as_str()).map(str::to_string)); o }
    fn ih<'a>(v: &'a [Option<String>]) -> Option<Vec<&'a str>> { v.iter().map(Option::as_deref).collect() }
}
// an object under a binder's reference has the binder's lifetime for its bound; a lifetime left out is the only one that the inputs name
mod inner_bounds {
    use std::fmt::Display;
    trait Ga<'a> { fn n(&self) -> &'a str; }
    fn k1(f: &dyn Fn(&dyn Fn(&u8) -> bool)) { let mut x = 1; f(&|y| *y == x); x = 2; f(&|y| *y == x); }
    fn k2(f: fn(&dyn Display) -> usize) -> usize { let mut s = String::from("a"); let n = f(&s); s.push('b'); n + f(&s) }
    fn k3(f: impl Fn(&mut dyn FnMut(u8))) -> u8 { let mut n = 0; f(&mut |x| n += x); n += 1; f(&mut |x| n += x); n }
    fn k4<'a>((x, y): (&'a str, &'a str), n: usize) -> &str { if x.len() > n { x } else { y } }
    fn k5<'a>(x: Box<dyn Ga<'a>>) -> &str { let r = x.n(); r }
    fn k6(x: Box<dyn Ga<'_>>) -> &str { let r = x.n(); drop(x); r }
    fn k7<'a>(x: Box<dyn Iterator<Item = &'a str> + 'a>) -> Option<&str> { x.last() }
}
// a function whose result is an opaque type with a lifetime of its bound, given as a value (adb464)
mod as_value {
    trait Sh { fn area(&self) -> u32; } struct Sq<'a>(&'a u32); impl<'a> Sh for Sq<'a> { fn area(&self) -> u32 { self.0 * self.0 } }
    fn mk<'a>(n: &'a u32) -> impl Sh + 'a { Sq(n) }
    fn all<'b>(v: &'b [u32]) -> u32 { let shapes: Vec<_> = v.iter().map(mk).collect(); shapes.iter().map(|s| s.area()).sum() }
    fn boxed<'b>(n: &'b u32) -> Box<dyn Sh + 'b> { Box::new(mk(n)) }
    fn two<'b>(v: &'b [u32]) -> Vec<impl Sh + 'b> { v.iter().map(mk).collect() }
    fn ap<T, R>(f: fn(T) -> R, t: T) -> R { f(t) }
    fn thr<'b>(v: &'b u32) -> impl Sh + 'b { ap(mk, v) }
}
fn main() {}
