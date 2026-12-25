//# regions-refused-8
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-closure-regions-1225: what a closure gives back, and what its body asks
use std::collections::HashMap;
fn eat<T>(t: T) {}
fn keep(x: &'static i32) {}
fn d1() { let mut v = vec![1]; let g = |w: &mut Vec<i32>| w.len(); let f = |i: usize| &v[i]; let r = f(0); v.push(2); eat(r); } //~ E0502
fn d2() { let mut s = String::from("a"); let r = (|| &s)(); s.push('b'); eat(r); } //~ E0502
fn d3() { let mut s = String::from("a"); let r = (|| s.as_str())(); s.push('b'); eat(r); } //~ E0502
fn d4() { let r; { let x = 1; let f = || &x; r = f(); } eat(r); } //~ E0597
fn d5() { let r; { let x = 1; r = Some(1).map(|_| &x); } eat(r); } //~ E0597
fn d6() { let mut x = 1; let r = Some(1).map(|_| &x); x = 2; eat(r); } //~ E0506
fn d7() -> Option<&'static i32> { let x = 1; Some(1).map(|_| &x) } //~ E0373
fn d8() { let mut m = HashMap::new(); m.insert(1, 2); let r = Some(&1).and_then(|k| m.get(k)); m.clear(); eat(r); } //~ E0502
fn d9() { let mut v = vec![1, 2]; let i = v.iter().map(|x| &v[0]); let l: Vec<&i32> = i.collect(); v.clear(); eat(l); } //~ E0502
fn c1() { let f = |x: &i32| x; eat(f(&1)); } //~ codeless
fn c2() { let f = |x: &i32, y: &i32| -> &i32 { y }; } //~ codeless
fn c3(x: &i32) { let f = || keep(x); f(); } //~ E0521
fn c4() { let mut l: Vec<&i32> = vec![]; let mut f = |x: &i32| l.push(x); } //~ E0521
fn c5() { let mut s = String::new(); let mut f = || &mut s; f(); } //~ codeless
// more of the same: what the closure's creator must grant
fn e1<'a>(l: &mut Vec<&'a i32>, x: &i32) { let mut f = |y| l.push(y); f(x); } //~ E0621
fn e2<'a, 'b>(x: &'a str, y: &'b str) -> impl Fn() -> &'a str { move || if x.len() > 1 { x } else { y } } //~ codeless
fn e3(v: &mut Vec<i32>) { let mut f = |i| v.push(i); v.push(1); f(2); } //~ E0501
fn e4() { let mut l = vec![]; { let s = String::new(); let mut f = |x| l.push(x); f(&s); } eat(l); } //~ E0597
fn e5<'a>(x: &'a [String]) -> Vec<&'static str> { x.iter().map(|s| s.as_str()).collect() } //~ codeless
fn e6() -> Box<dyn Fn() -> usize> { let s = String::new(); let r = &s; Box::new(move || r.len()) } //~ E0515
fn e7() { let mut s = String::new(); let f = |x: &str| s.len() + x.len(); s.push('a'); f("a"); } //~ E0502
fn e8() { let f = |x: &i32| -> &i32 { x }; } //~ codeless
fn e9<T: std::fmt::Debug>(t: T) { let f = || { let b: Box<dyn std::fmt::Debug + 'static> = Box::new(t); }; } //~ E0310
fn g1() { let v = vec![String::new()]; let l: Vec<&str> = { let w = v.clone(); v.iter().map(|x| w[0].as_str()).collect() }; eat(l); } //~ E0597
fn g2(x: &i32) { let f = || { let g = || keep(x); g() }; f(); } //~ E0521
fn g3() { let mut c = None; let mut f = |x: &i32| c = Some(x); } //~ E0521
fn g4() { let mut v = vec![1]; let r = v.iter().map(|x| x).max(); v.push(1); eat(r); } //~ E0502
fn g5<'a>(m: &'a HashMap<String, i32>, d: &i32) -> impl Fn(&str) -> &'a i32 { move |k| m.get(k).unwrap_or(d) } //~ E0621
// (rust-regions-4-1225's, within a closure) a projection that must outlive a lifetime, a pointer of one lifetime for one of any
trait Mk { type O; fn mk(&self) -> Self::O; }
fn h1<T: Mk>(t: T) { let f = || { let b: Box<dyn std::any::Any> = Box::new(t.mk()); }; } //~ E0310
fn h2<'a>(f: fn(&'a u8)) { let g = || { let h: for<'x> fn(&'x u8) = f; }; } //~ E0308
// a cast to an object whose lifetime is written
fn h3(x: &i32) { let y = Box::new(x) as Box<dyn std::fmt::Debug + 'static>; } //~ codeless
fn h4<'a>(v: &'a [i32]) { let l: Vec<_> = v.iter().map(|x| Box::new(x) as Box<dyn std::fmt::Debug + 'static>).collect(); } //~ codeless
// (a29f's) an adapter whose clause has the parameter within a type, `F: FnMut(I::Item) -> Option<B>`
fn i1() { let mut s = vec![String::new()]; let l = s.iter().filter_map(|x| Some(x)).next(); s.clear(); eat(l); } //~ E0502
fn i2() { let mut s = vec![String::new()]; let l = s.iter().map_while(|x| Some(x)).next(); s.clear(); eat(l); } //~ E0502
fn i3() { let mut s = vec![String::new()]; let l = s.iter().scan(0, |n, x| { *n += 1; Some(x) }).nth(0); s.clear(); eat(l); } //~ E0502
fn i4() { let mut s = vec![String::new()]; let l = std::iter::from_fn(|| s.first()).next(); s.clear(); eat(l); } //~ E0502
// (rust-regions-3's) a function whose signature lends, given to a library's; a clause of the function's within its closure
fn first(s: &str) -> &str { s }
fn v5<'a, 'b>(v: &[&'b str], x: &'a str) -> Vec<&'a str> { v.iter().copied().map(first).collect() } //~ codeless
fn i5<'a, F: Fn(&'a str) -> bool>(f: F, s: &str) { let g = || f(s); g(); } //~ E0621
fn main() {}
