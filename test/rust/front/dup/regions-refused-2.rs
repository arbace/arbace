//# regions-refused-2
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::collections::*; use std::cell::*; use std::rc::Rc; use std::sync::*;
struct P { x: i32, s: String } impl P { fn m(&mut self) -> &mut i32 { &mut self.x } fn r(&self) -> &str { &self.s } fn two(&mut self, k: &str) {} }
struct It<'a> { v: &'a [i32], i: usize } impl<'a> Iterator for It<'a> { type Item = &'a i32; fn next(&mut self) -> Option<&'a i32> { self.i += 1; self.v.get(self.i - 1) } }
trait T { fn g(&self) -> &i32; fn b<'a>(&'a self) -> Box<dyn Fn() -> i32 + 'a>; } struct H<'a, X>(&'a X); struct C<X>(Cell<Option<X>>); union U { a: u32, b: u32 }
fn a1() { let mut p = P { x: 1, s: String::new() }; let k = p.r(); p.two(k); } //~ E0502
fn a2() { let mut p = P { x: 1, s: String::new() }; let k = p.m(); p.x = 3; *k = 1; } //~ E0506
fn a3() { let s = String::from("a"); let r = &s; std::thread::spawn(move || r.len()); } //~ E0597
fn a4() { let s = String::from("a"); std::thread::spawn(|| s.len()); } //~ E0373
fn a5() { let mut v = vec![1]; let i = It { v: &v, i: 0 }; v.push(1); for x in i {} } //~ E0502
fn a6() { let mut v = vec![1]; let mut i = It { v: &v, i: 0 }; let f = i.next(); drop(v); println!("{f:?}"); } //~ E0505
fn a7<X: T>(mut x: X, y: X) { let r = x.g(); x = y; println!("{r}"); } //~ E0506
fn a8<X: T>(x: X) -> Box<dyn Fn() -> i32> where X: 'static { x.b() } //~ E0515
fn a9() { let c = C(Cell::new(None)); { let y = 1; c.0.set(Some(&y)); } c.0.take(); } //~ E0597
fn b1() { let mut u = U { a: 1 }; let r = unsafe { &mut u.a }; u.b = 2; *r = 1; } //~ E0506
fn b2() { let mut v = vec![1, 2]; for i in 0..2 { let r = &mut v; r.push(i); } let mut h: Vec<&mut i32> = vec![]; let mut x = 1; for _ in 0..2 { h.push(&mut x); } } //~ E0499
fn b3() { let mut a = [[1; 2]; 2]; let r = &mut a[1][0]; let q = a[0]; *r = q[0]; } //~ E0503
fn b4() { let mut s = String::from("x"); let r = &mut s; let q = &*r; r.push('a'); println!("{q}"); } //~ E0502
fn b5() { let mut m = HashMap::new(); { let k = String::from("k"); m.insert(k.as_str(), 1); } println!("{}", m.len()); } //~ E0597
fn b6() { let mut m: HashMap<String, i32> = HashMap::new(); for (k, v) in &m { m.remove(k); } } //~ E0502
fn b7() { let mut x = vec![1]; let y = x.iter_mut().map(|e| { *e += 1; e }); x.push(2); for z in y {} } //~ E0499
fn b8() { let r: &RefCell<i32> = &RefCell::new(1); let b; { let c = RefCell::new(3); b = c.borrow_mut(); } drop(b); } //~ E0597
fn b9(v: &mut Vec<i32>) -> &i32 { let r = &v[0]; if *r > 1 { return r; } v.push(1); &v[0] } //~ E0502
fn c1() { let mut o = Some(String::from("a")); let r = o.as_ref().unwrap(); o.take(); println!("{r}"); } //~ E0502
fn c2() { let mut s = [1, 2, 3]; if let [a, .., c] = &mut s { s[1] = 4; *a = *c; } } //~ E0506
fn c3() { let f; { let k = 2; f = |x: i32| x + k; } println!("{}", f(1)); } //~ E0597
fn c4() { let mut x = 1; let c = &mut || x += 1; let d = &x; c(); } //~ E0502
fn c5() { let mut b = Box::new(1); let r = &mut *b; let c = b; *r = 2; } //~ E0505
fn c6(x: &mut (i32, String)) { let (a, b) = &mut *x; x.0 = 1; *a = 2; } //~ E0506
fn c7<'a>(h: &mut H<'a, i32>) { let z = 3; h.0 = &z; } //~ E0597
fn c8() -> std::slice::Iter<'static, i32> { let v = vec![1]; v.iter() } //~ E0515
fn c9() { let mut d = VecDeque::from([1, 2]); let f = d.front_mut(); let g = d.back_mut(); *f.unwrap() = 1; } //~ E0499
fn d2() { let mut n = String::new(); let mut p = Some(&n); n.push('a'); while let Some(q) = p { p = None; println!("{q}"); } } //~ E0502
fn d3() { let v: &mut Vec<i32> = &mut vec![1]; let s = &mut v[..]; v.push(1); s[0] = 1; } //~ E0499
fn d4() { let mut x = 1; let y = &mut x; let z = &mut *y; *y = 2; *z = 3; } //~ E0506
fn d5() { let mut a = vec![1, 2]; let mx = a.iter_mut().max().unwrap(); a[0] = 1; *mx = 2; } //~ E0499
fn d6() { std::thread::scope(|s| { let y = 1; s.spawn(|| y + 1); }); } //~ E0373
fn main() {}
// rust-regions-1224 (doc/core/SPEC.md §15.5): programs wrong by a loan alone, one a line (bin/rust-front dup-check; its loans: nll-check)
