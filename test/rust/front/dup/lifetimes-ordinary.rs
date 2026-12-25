//# lifetimes-ordinary
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: ordinary right programs near regions-refused-9's rules: associated types boxed, written lifetimes in paths, tables of `fn` pointers
use std::{any::Any, borrow::Cow, collections::{BTreeMap, HashMap}, fmt::{self, Debug, Display}, marker::PhantomData, rc::Rc, sync::{Arc, Mutex}};
fn eat<T>(t: T) {}
trait Tr { type O; fn mk(&self) -> Self::O; }
trait Sup: 'static { type O: Send; fn mk(&self) -> Self::O; }
fn a1<T: Sup>(t: T) -> Box<dyn Any> { Box::new(t.mk()) }
trait Own where Self: 'static { type O; fn mk(&self) -> Self::O; fn bx(&self) -> Box<dyn Any> { Box::new(self.mk()) } }
trait Gat { type G<'x>: Debug where Self: 'x; fn g<'x>(&'x self) -> Self::G<'x>; }
fn a2<'a, T: Gat>(t: &'a T) -> Box<dyn Debug + 'a> { Box::new(t.g()) }
fn a3<T: Gat + 'static>(t: &'static T) -> Box<dyn Debug> { Box::new(t.g()) }
struct Ad<I: Iterator> { i: I, p: Option<I::Item> }
impl<I: Iterator> Iterator for Ad<I> { type Item = I::Item; fn next(&mut self) -> Option<I::Item> { self.p.take().or_else(|| self.i.next()) } }
fn a4<'a, I: Iterator + 'a>(i: I) -> Box<dyn Iterator<Item = I::Item> + 'a> { Box::new(Ad { i, p: None }) }
fn a5<'a, I>(i: I) -> Box<dyn Iterator<Item = Vec<I::Item>> + 'a> where I: Iterator + 'a { let mut i = i; Box::new(std::iter::from_fn(move || i.next().map(|x| vec![x]))) }
fn a6<T: Tr>(t: T) -> std::thread::JoinHandle<()> where T::O: Send + 'static { let o = t.mk(); std::thread::spawn(move || eat(o)) }
fn a7<'a, T>(t: &'a T) -> Rc<dyn Fn() -> T::O + 'a> where T: Tr { Rc::new(move || t.mk()) }
fn a8<'a, T: Tr>(m: &'a HashMap<u8, T::O>) -> impl Iterator<Item = &'a T::O> + 'a { m.values() }
fn a9<'a, T: Tr<O = X>, X: 'a>(t: T) -> Box<dyn Fn(X) + 'a> { let o = t.mk(); eat(o); Box::new(|x| eat(x)) }
struct Pa<'a, T: Tr> { x: &'a T::O, t: PhantomData<T> } impl<'a, T: Tr> Pa<'a, T> { fn new(x: &'a T::O) -> Self { Pa::<'a, T> { x, t: PhantomData } } fn b(self) -> Box<dyn FnOnce() -> &'a T::O + 'a> where T: 'a { Box::new(move || self.x) } }
struct W<'a> { s: &'a str, n: Vec<&'a str> }
impl<'a> W<'a> { fn new(s: &'a str) -> Self { W { s, n: Vec::new() } } fn mk<'b: 'a>(s: &'b str) -> W<'a> { W::<'a>::new(s) } fn se(s: &'a str) -> Self { let w = Self { s, n: Vec::<&'a str>::with_capacity(1) }; w } fn wi(&self) -> W<'_> { W::<'_> { s: self.s, n: self.n.clone() } } fn sh<'b>(self, x: &'b str) -> W<'b> where 'a: 'b { let mut w: W<'b> = self; w.n.push(x); w } }
fn b1<'a>(s: &'a str) -> Vec<Cow<'a, str>> { s.split(' ').map(Cow::<'a, str>::Borrowed).collect::<Vec<Cow<'a, str>>>() }
fn b2<'a>(s: &'a str) { let l = String::from("x"); let v = [s, &l].iter().map(|x| x.len()).sum::<usize>(); let c = Cow::<'_, str>::Borrowed(&l); let d = <Cow<'_, str>>::from(&l); let p = &l as &dyn Display; let q = &l as *const String as *const u8; let e = &s as &(dyn Debug + '_); let r = "a" as &'static str; let z = r as &str; eat((c, d, p, q, e, z)); }
fn b3<'a>(x: &'a mut [u8]) -> (&'a mut [u8], &'a mut [u8]) { let n = x.len(); <[u8]>::split_at_mut(x, n / 2) }
fn b4<'a, 'b>(x: &'a str, y: &'b str) -> Option<(&'a str, &'b str)> { Some::<(&'a str, &'b str)>((x, y)).filter(|_| Option::<&'static str>::None.is_none()) }
enum En<'a, T> { A(&'a T), B { t: T, r: Option<&'a T> } } fn b5<'a, T: Copy>(t: &'a T) -> [En<'a, T>; 3] { let k = *t; let l = En::<'_, T>::B { t: k, r: Some(&k) }; eat(l); [En::<'a, T>::A(t), En::A::<T>(t), En::<'a, T>::B { t: k, r: Some(t) }] }
fn b6() -> Result<(), Box<dyn std::error::Error + 'static>> { let n = "1".parse::<u8>().map_err(|e| Box::new(e) as Box<dyn std::error::Error + 'static>)?; Err(Box::<dyn std::error::Error + 'static>::from("x")) }
static T: &[(&str, fn(&str) -> &str)] = &[("t", tr), ("u", |s| s), ("v", str::trim)]; fn tr(s: &str) -> &str { s.trim() }
fn c1(s: &str) -> Option<&str> { T.iter().find(|(n, _)| *n == s).map(|(_, f)| f(s)) }
fn c2<'a>(fs: &[fn(&'a str) -> &'a str], s: &'a str) -> &'a str { fs.iter().fold(s, |s, f| f(s)) }
struct Reg { h: BTreeMap<String, fn(&mut Ctx<'_>, &[&str]) -> Result<(), String>> } struct Ctx<'c> { o: &'c mut String }
fn c4(c: &mut Ctx, a: &[&str]) -> Result<(), String> { c.o.push_str(a[0]); Ok(()) } fn c5<'x>(c: &mut Ctx<'x>, a: &[&str]) -> Result<(), String> { Ok(()) }
impl Reg { fn new() -> Reg { let mut h = BTreeMap::new(); h.insert("a".into(), c4 as fn(&mut Ctx<'_>, &[&str]) -> Result<(), String>); h.insert("b".into(), c5); h.insert("c".to_string(), |c, a| c4(c, a)); Reg { h } } fn run(&self, n: &str, a: &[&str]) -> Result<String, String> { let mut o = String::new(); let mut c = Ctx { o: &mut o }; for f in self.h.get(n) { f(&mut c, a)?; f(&mut c, a)?; } Ok(o) } }
fn c6(f: Option<fn(&u8) -> u8>) -> fn(&u8) -> u8 { f.unwrap_or(|x| *x) } fn c7<F>(f: F) -> F where F: Fn(&str) -> &str { f } fn c8() -> usize { let g = c7(|s| &s[1..]); let s = String::from("abc"); g(g(&s)).len() }
fn c9<S: AsRef<str>, F: for<'x> Fn(&'x str) -> Cow<'x, str>>(v: &[S], f: F) -> Vec<String> { v.iter().map(|s| f(s.as_ref()).into_owned()).collect() }
fn d1<T, U, F: Fn(&T) -> Option<&U>>(t: &T, f: F) -> Option<&U> { f(t) } fn d2<'a, T, U, F: Fn(&'a T) -> &'a U>(v: &'a [T], f: F) -> Vec<&'a U> { v.iter().map(|x| f(x)).collect() } fn d3<K: Ord, T, F: Fn(&T) -> K>(v: &mut [T], f: F) { v.sort_by(|a, b| f(a).cmp(&f(b))); }
struct Pr<'a, O> { p: Box<dyn Fn(&'a str) -> Option<(O, &'a str)> + 'a> } impl<'a, O: 'a> Pr<'a, O> { fn map<N: 'a, F: Fn(O) -> N + 'a>(self, f: F) -> Pr<'a, N> { Pr { p: Box::new(move |s| (self.p)(s).map(|(o, r)| (f(o), r))) } } fn then<N: 'a>(self, n: Pr<'a, N>) -> Pr<'a, (O, N)> { Pr::<'a, (O, N)> { p: Box::new(move |s| { let (a, s) = (self.p)(s)?; let (b, s) = (n.p)(s)?; Some(((a, b), s)) }) } } }
trait An: Debug { fn an(&self) -> &dyn Any; } trait Sub<E>: An + Tr2<E> { } trait Tr2<E> { fn e(&self) -> E; } fn e1<'a, E>(x: &'a dyn Sub<E>) -> (&'a dyn An, &'a dyn Tr2<E>, &'a dyn Debug) { (x, x, x) } fn e2<'a>(x: Arc<dyn Sub<&'a str> + 'a>) -> Arc<dyn Tr2<&'a str> + 'a> { x }
// (rust-closure-objects-1225: beside regions-accepted-18's; the variables `b` and `k` are borrowed here where rustc borrows what they point to)
mod captured { trait Tr { fn n(&self) -> u8; } fn hm<'a>(d: &mut (dyn Tr + 'a), l: &mut Vec<&'a str>) {}
fn e6<F>(f: F) where F: Fn(&str) -> &str {} fn v8<'a>(f: &mut dyn FnMut(&mut (dyn Tr + 'a), &mut Vec<&'a str>)) {} fn v9<'a>(f: impl FnMut(&mut (dyn Tr + 'a), &mut Vec<&'a str>)) {}
fn p1(o: Option<&'static str>) { e6(|b| o.map_or(b, |x| b)); }
fn x6<'a>(k: &'a str) { v8(&mut |d, l| { l.push(k); hm(d, l) }); v9(|d, l| { l.push(k); hm(d, l) }); } }
fn main() {}
