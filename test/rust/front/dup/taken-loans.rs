//# taken-loans
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
use std::{cell::Cell, collections::HashMap, fmt::Debug};
fn eat<T>(t: T) {}
fn keep(x: &'static i32) {}
struct R<'a> { x: &'a i32 }
// what a closure gives back holds a loan
fn d1() { let mut v = vec![1]; let g = |w: &mut Vec<i32>| w.len(); let f = |i: usize| &v[i]; let r = f(0); v.push(2); eat(r); } //~ E0502
fn d2() { let mut s = String::from("a"); let r = (|| &s)(); s.push('b'); eat(r); } //~ E0502
fn d3() { let mut s = String::from("a"); let r = (|| s.as_str())(); s.push('b'); eat(r); } //~ E0502
fn d4() { let r; { let x = 1; let f = || &x; r = f(); } eat(r); } //~ E0597
fn d5() { let r; { let x = 1; r = Some(1).map(|_| &x); } eat(r); } //~ E0597
fn d6() { let mut x = 1; let r = Some(1).map(|_| &x); x = 2; eat(r); } //~ E0506
fn d7() -> Option<&'static i32> { let x = 1; Some(1).map(|_| &x) } //~ E0373
fn d8() { let mut m = HashMap::new(); m.insert(1, 2); let r = Some(&1).and_then(|k| m.get(k)); m.clear(); eat(r); } //~ E0502
fn d9() { let mut v = vec![1, 2]; let i = v.iter().map(|x| &v[0]); let l: Vec<&i32> = i.collect(); v.clear(); eat(l); } //~ E0502
// what a closure's own body asks
fn c1() { let f = |x: &i32| x; eat(f(&1)); } //~ codeless
fn c2() { let f = |x: &i32, y: &i32| -> &i32 { y }; } //~ codeless
fn c3(x: &i32) { let f = || keep(x); f(); } //~ E0521
fn c4() { let mut l: Vec<&i32> = vec![]; let mut f = |x: &i32| l.push(x); } //~ E0521
fn c5() { let mut s = String::new(); let mut f = || &mut s; f(); } //~ codeless
// a lifetime written inside a body
fn e1(x: &i32) { let y: &'static i32 = x; } //~ codeless
fn e2() { let x = 1; let y: &'static i32 = &x; } //~ E0597
fn e3<'a, 'b>(x: &'a i32, y: &'b i32) { let z: &'a i32 = y; } //~ codeless
fn e4<'a>(x: &i32) { let r: R<'a> = R { x }; } //~ E0621
fn e5() { let x = 1; let v: Vec<&'static i32> = vec![&x]; } //~ E0597
fn e6(x: &i32) { let v = Vec::<&'static i32>::from([x]); } //~ E0521
fn e7() { let x = 1; eat::<&'static i32>(&x); } //~ E0597
fn e8(x: &i32) { let y = x as &'static i32; } //~ codeless
fn e9<'a>(x: &i32) -> R<'a> { let r = R::<'a> { x }; panic!() } //~ E0621
fn main() {}
// a projection that must outlive a lifetime, the lifetimes in a `fn` pointer's type
trait Tr { type O; fn mk(&self) -> Self::O; }
fn p1<T: Tr>(t: T) -> Box<dyn std::any::Any> { let o = t.mk(); Box::new(o) } //~ E0310
fn p2<'a, T: Tr>(t: T, x: &'a u8) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(t.mk()) } //~ E0309
fn q1<'a, 'b>(x: fn(&'a u8), y: &'b u8) -> fn(&'b u8) { x } //~ codeless
fn q2<'a>(x: fn() -> &'a u8) -> fn() -> &'static u8 { x } //~ codeless
// the lifetimes in a trait object's arguments
mod dyn_args {
    use std::fmt::Debug;
    trait Ga<'a> { fn n(&self) -> &'a str; } trait Ev<E> { fn e(&self, e: E); fn g(&self) -> E; }
    fn a1<'a, 'b>(x: Box<dyn Ga<'a>>) -> Box<dyn Ga<'b>> { x } //~ codeless codeless
    fn a2<'a>(x: &'a dyn Ga<'a>) -> &'a dyn Ga<'static> { x } //~ codeless
    fn a3<'a>(x: Box<dyn Ev<&'a str>>) -> Box<dyn Ev<&'static str>> { x } //~ codeless
    fn a4<'a>(x: &dyn Ga<'a>) -> &'static str { x.n() } //~ codeless
    fn a5<'a>(x: &dyn Ev<&'static str>, s: &'a str) { x.e(s) } //~ E0521
    fn a7(f: &mut dyn FnMut(&'static str), s: &str) { f(s) } //~ E0521
    fn a8<'a>(f: Box<dyn Fn(&'static str) + 'a>, s: &'a str) { f(s) } //~ E0521
}
// what only a bound says: an iterator's item by an opaque type's, or by a function item that is an argument; the result of a type parameter's own clause
fn pipe<'a>(v: &'a [String]) -> impl Iterator<Item = &'a str> + 'a { v.iter().map(String::as_str) }
fn v1() -> Option<&'static str> { let v = vec![String::from("a")]; pipe(&v).next() } //~ E0515
fn v2() -> Option<&'static str> { let v = vec![String::from("a")]; v.iter().map(String::as_str).next() } //~ E0515
fn v3<'b>(v: &[String]) -> Option<&'b str> { pipe(v).next() } //~ E0621
fn v4<K: for<'x> Fn(&'x u8) -> &'x u8>(k: K) -> u8 { let r; { let z = 1; r = k(&z); } *r } //~ E0597
