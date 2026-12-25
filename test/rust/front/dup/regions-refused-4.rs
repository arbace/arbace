//# regions-refused-4
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt::Debug;
trait Ga<'a> { fn n(&self) -> &'a str; }
trait Ev<E> { fn e(&self, e: E); fn g(&self) -> E; }
struct W<'w>(&'w u8);
impl<'w> Ev<&'w u8> for W<'w> { fn e(&self, e: &'w u8) {} fn g(&self) -> &'w u8 { self.0 } }
fn eat<T>(t: T) {}
// a trait object's arguments are the same on both sides
fn a1<'a: 'b, 'b>(x: Box<dyn Ga<'a>>) -> Box<dyn Ga<'b>> { x } //~ codeless
fn a2<'a>(x: &'a dyn Ga<'a>) -> &'a dyn Ga<'static> { x } //~ codeless
fn a3<'a>(x: Box<dyn Ev<&'a str>>) -> Box<dyn Ev<&'static str>> { x } //~ codeless
fn a4<'a>(x: &dyn Ga<'a>) -> &'static str { x.n() } //~ codeless
fn a5<'a>(x: &dyn Ev<&'static str>, s: &'a str) { x.e(s) } //~ E0521
fn a6<'a>(x: Box<dyn Ev<&'a u8> + Send>) -> Box<dyn Ev<&'static u8>> { x } //~ codeless
fn a7(f: &mut dyn FnMut(&'static str), s: &str) { f(s) } //~ E0521
fn a8<'a>(f: Box<dyn Fn(&'static str) + 'a>, s: &'a str) { f(s) } //~ E0521
fn a9<'a: 'b, 'b>(f: &dyn Fn(&'a u8) -> &'a u8, y: &'b u8) -> &'b u8 { f(y) } //~ codeless
fn b1<'a, 'b>(x: &dyn Fn(&u8) -> &'a u8, y: &'b u8) -> &'b u8 { x(y) } //~ codeless
fn b2<'a>(x: Box<dyn Iterator<Item = &'a u8> + 'a>) -> Box<dyn Iterator<Item = &'static u8> + 'a> { x } //~ codeless
// a call of a trait's function, by the impl
fn b3<'a>(y: &'a u8) -> &'static u8 { W(y).g() } //~ codeless
fn b4<'a, E: Ev<&'a u8>>(x: E) -> &'static u8 { x.g() } //~ codeless
// the impl by which a type becomes an object
fn c1<'a>(y: &'a u8) -> Box<dyn Ev<&'static u8> + 'a> { Box::new(W(y)) } //~ codeless
fn c2<'a>(v: &'a [u8]) -> Box<dyn Iterator<Item = &'static u8> + 'a> { Box::new(v.iter()) } //~ codeless
fn c3<'a>(x: Box<dyn Iterator<Item = &'a u8>>) -> Box<dyn std::any::Any> { Box::new(x) } //~ codeless
// what an object gives back holds a loan
fn d1() { let mut v = vec![1u8]; let r; { let mut i: Box<dyn Iterator<Item = &u8>> = Box::new(v.iter()); r = i.next(); } v.push(2); eat(r); } //~ E0502
fn d2(f: &dyn Fn(&u8) -> &u8) { let r; { let x = 1; r = f(&x); } eat(r); } //~ E0597
fn d3() { let mut x = 1u8; let r; { let e: &dyn Ev<&u8> = &W(&x); r = e.g(); } x = 2; eat(r); } //~ E0506
// a `fn` pointer's parameters outlive the other way
fn id(x: &u8) -> &u8 { x }
fn st(x: &'static u8) {}
fn p1<'a, 'b>(x: fn(&'a u8), y: &'b u8) -> fn(&'b u8) { x } //~ codeless
fn p2<'a>(x: fn() -> &'a u8) -> fn() -> &'static u8 { x } //~ codeless
fn p3<'a>(f: fn(&'static u8), y: &'a u8) { f(y) } //~ E0521
fn p4<'a>(f: fn(&'a u8) -> &'a u8) -> fn(&'a u8) -> &'static u8 { f } //~ codeless
fn p5<'a>(y: &'a u8) -> fn(&'a u8) { st } //~ codeless
fn p6<'a>(y: &'a u8) -> fn(&'a u8) -> &'static u8 { id } //~ codeless
fn p8<'a, 'b>(f: &mut fn(&'a u8), g: fn(&'b u8)) { *f = g; } //~ codeless
// a function or a `fn` pointer that is an argument
fn q1<'a>(f: fn(&'static u8), v: Vec<&'a u8>) { v.into_iter().for_each(f) } //~ E0521
fn q2<'a>(f: fn(&'static u8) -> u8, v: Option<&'a u8>) -> Option<u8> { v.map(f) } //~ E0521
fn q3<'a>(v: Option<&'a u8>) -> Option<()> { v.map(st) } //~ E0521
fn q4<'a>(y: &'a u8) -> Box<dyn Fn(&'a u8) + 'a> { Box::new(st) } //~ codeless
// what an iterator gives, by an opaque type's bound or by a function that is an argument
fn pipe<'a>(v: &'a [String]) -> impl Iterator<Item = &'a str> + 'a { v.iter().map(String::as_str) }
fn left(v: &[String]) -> impl Iterator<Item = &str> { v.iter().map(String::as_str) }
fn nest<'a>(v: &'a [String]) -> impl Iterator<Item = impl Iterator<Item = &'a str> + 'a> + 'a { v.iter().map(|s| s.split(' ')) }
fn both<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T]) -> impl Iterator<Item = (&'a str, &'b T)> { v.iter().map(String::as_str).zip(w) }
fn t1() -> Option<&'static str> { let v = vec![String::from("a")]; let mut p = pipe(&v).peekable(); p.next() } //~ E0515
fn t2() -> Option<&'static str> { let v = vec![String::from("a")]; pipe(&v).next() } //~ E0515
fn t3() -> Option<&'static str> { let v = vec![String::from("a")]; let mut p = v.iter().map(String::as_str).peekable(); p.next() } //~ E0515
fn t4() -> Option<&'static str> { let v = vec![String::from("a")]; v.iter().map(String::as_str).next() } //~ E0515
fn t5<'b>(v: &[String]) -> Option<&'b str> { pipe(v).next() } //~ E0621
fn t6<'b>(v: &[String]) -> Option<&'b str> { let mut p = pipe(v).peekable(); p.next() } //~ E0621
fn t7() -> Option<&'static str> { let v = vec![String::from("a")]; let mut p = pipe(&v).fuse(); let r = p.next(); r } //~ E0515
fn t8() -> Option<&'static str> { let v = vec![String::from("a")]; left(&v).next() } //~ E0515
fn t9<'b>(v: &[String]) -> Option<&'b str> { nest(v).next()?.next() } //~ E0621
fn ta<'a, 'b>(v: &'a [String], w: &'b [u8]) -> Option<&'b str> { let x = both(v, w).next()?; Some(x.0) } //~ codeless
fn tb<'a, 'b>(v: &'a [String], w: &'b [u8]) -> Option<(&'a str, &'a u8)> { both(v, w).next() } //~ codeless
// a lifetime left out is the only one that the inputs name, a trait object's argument too
fn sole(x: Box<dyn Ga<'_>>) -> &str { let r = x.n(); r }
fn twice<'a>(x: (&'a str, &'a str)) -> &str { x.0 }
fn ua<'a>(x: Box<dyn Ga<'a>>) -> &'static str { sole(x) } //~ codeless
fn ub<'a>(x: &'a str) -> &'static str { twice((x, x)) } //~ codeless
fn main() {}
