//# regions-accepted-7
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::collections::HashMap;
// a crate that writes `fn` pointers with a `for<'x>` of their own: a local's type has lost it
type Fh = for<'a> fn(&'a u8) -> &'a u8;
struct Op<'a> { n: &'a str, g: for<'x> fn(&'x u8), f: fn(&'a u8) }
fn id(x: &u8) -> &u8 { x }
fn no(x: &u8) {}
fn w1(h: for<'x> fn(&'x u8)) { let r = h; { let t = 1; r(&t); } r(&2); }
fn w2<'a>(o: &Op<'a>, y: &'a u8) { let r = o.g; { let t = 1; r(&t); } r(y); (o.f)(y); let k = o.f; k(y); }
fn w3<'a>(y: &'a u8) -> &'a u8 { let f: Fh = id; { let t = 1; f(&t); } f(y) }
fn w4<'a>(y: &'a u8) -> Vec<Fh> { let mut v: Vec<Fh> = vec![id]; for f in &v { let t = 1; f(&t); f(y); } v.push(id); v }
fn w5<'a>(m: &mut HashMap<&'a str, Fh>, k: &'a str) -> u8 { m.insert(k, id); let mut s = 0; for f in m.values() { let t = 4; s += *f(&t); } s }
fn p3<'a>(f: for<'x> fn(&'x u8) -> &'x u8) -> fn(&'a u8) -> &'a u8 { f }
mod named_inside {
    use std::{fmt::Debug, rc::Rc, cell::*, marker::PhantomData, collections::*};
    trait Ga<'a> { fn n(&self) -> &'a str; } trait Ev<E> { fn e(&self, e: E); } trait Pp<'a, 'b> { fn p(&self, x: &'a str) -> &'b str; }
    struct Hs<'h, 'c> { g: Box<dyn Ga<'h> + 'c>, f: fn(&'h str) -> &'h str, c: &'c Cell<u8> }
    impl<'h, 'c> Hs<'h, 'c> { fn nw(g: Box<dyn Ga<'h> + 'c>, c: &'c Cell<u8>) -> Self { Hs { g, f: |x| x, c } } fn go(&self) -> &'h str { (self.f)(self.g.n()) } fn tk(self) -> Box<dyn Ga<'h> + 'c> { self.g } fn mx<'x>(&'x self, o: &'x dyn Ga<'x>, k: bool) -> &'x str { if k { o.n() } else { self.g.n() } } fn sw(&mut self, g: Box<dyn Ga<'h> + 'c>) -> Box<dyn Ga<'h> + 'c> { std::mem::replace(&mut self.g, g) } }
    fn a1(x: Box<dyn Ga<'_>>) -> usize { x.n().len() } fn a2(x: Box<dyn Ga<'_>>) -> &str { let r = x.n(); r } fn a3<'a>(x: &dyn Ga<'a>) -> &'a str { x.n() } fn a4<'a>(x: &'a dyn Ga<'_>) -> &'a str { x.n() }
    fn a5<'a, 'b>(x: &'a (dyn Pp<'a, 'b> + 'a), s: &'a str) -> &'b str { x.p(s) } fn a6<'a, 'b>(f: Rc<dyn Fn(&'a u8, &'b u8) -> &'a u8>, x: &'a u8, y: &'b u8) -> &'a u8 { f(x, y) }
    fn a7(f: for<'x> fn(&'x u8) -> &'x u8, y: &u8) -> u8 { *f(y) } fn a8<'x>(f: for<'y> fn(&'y u8) -> &'y u8, y: &'x u8) -> &'x u8 { f(y) } fn a9<'a>(f: &dyn for<'q> Fn(&'q str, &'a str) -> &'a str, a: &'a str) -> &'a str { let s = String::from("a"); f(&s, a) }
    fn b1<'a>(f: fn(&'a u8, &u8) -> &'a u8, x: &'a u8) -> &'a u8 { let y = 1; f(x, &y) } fn b2<'a, 'b>(l: &mut Vec<Box<dyn Ev<&'b str> + 'a>>, x: Box<dyn Ev<&'b str> + 'a>) { l.push(x) } fn b3<'b>(l: &[Rc<dyn Ev<&'b str>>], s: &'b str) { for x in l { x.e(s) } }
    fn b4<'a>(x: PhantomData<fn(&'a u8)>, y: PhantomData<fn() -> &'a u8>) -> PhantomData<fn(&'a u8) -> &'a u8> { PhantomData } fn b5<'a, T: 'a>(m: HashMap<&'a str, Box<dyn Fn(&T) -> &'a str + 'a>>, k: &str, t: &T) -> Option<&'a str> { m.get(k).map(|f| f(t)) } fn b6<'a, T>(x: Box<dyn Iterator<Item = &'a T> + 'a>) -> Vec<&'a T> { x.collect() } fn b7<'a>(x: impl Iterator<Item = Box<dyn Ga<'a>>>) -> Vec<&'a str> { x.map(|g| g.n()).collect() }
    trait Rg<'r> { fn ad(&mut self, g: Rc<dyn Ga<'r> + 'r>) -> &mut Self; fn al(&self) -> Vec<&'r str>; } impl<'r> Rg<'r> for Vec<Rc<dyn Ga<'r> + 'r>> { fn ad(&mut self, g: Rc<dyn Ga<'r> + 'r>) -> &mut Self { self.push(g); self } fn al(&self) -> Vec<&'r str> { self.iter().map(|g| g.n()).collect() } } impl<'g> Ga<'g> for Vec<Box<dyn Ga<'g>>> { fn n(&self) -> &'g str { self.first().map_or("", |g| g.n()) } }
}
fn main() {}
