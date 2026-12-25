//# regions-refused-1
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::collections::HashMap; use std::cell::RefCell;
struct S { a: i32, b: String, v: Vec<i32> } struct W<'a>(&'a mut S); struct D<'a>(&'a i32); impl<'a> Drop for D<'a> { fn drop(&mut self) {} }
struct O { s: String } impl Drop for O { fn drop(&mut self) {} } struct L { next: Option<Box<L>>, v: i32 }
fn id<'a>(x: &'a str) -> &'a str { x } fn two<'a>(x: &'a i32, y: &'a i32) -> &'a i32 { if *x > *y { x } else { y } }
fn a1() { let mut s = String::from("a"); let r = &s; let m = &mut s; m.push('b'); println!("{r}"); } //~ E0502
fn a2() { let mut s = String::from("a"); let m = &mut s; let n = &mut s; m.push('b'); n.push('c'); } //~ E0499
fn a3() { let mut v = vec![1, 2]; for x in &v { v.push(*x); } } //~ E0502
fn a4() { let mut v = vec![1, 2]; let f = &v[0]; v.push(3); println!("{f}"); } //~ E0502
fn a5() { let mut v = vec![1, 2]; let f = v.iter(); v.clear(); println!("{}", f.count()); } //~ E0502
fn a6() { let mut x = 1; let r = &x; x = 2; println!("{r}"); } //~ E0506
fn a7() { let mut x = 1; let r = &mut x; let y = x; *r = 2; println!("{y}"); } //~ E0503
fn a8() { let s = String::from("a"); let r = &s; drop(s); println!("{r}"); } //~ E0505
fn a9() { let s = String::from("a"); let r = id(&s); let t = s; println!("{r}{t}"); } //~ E0505
fn b1() { let r; { let x = 1; r = &x; } println!("{r}"); } //~ E0597
fn b2() -> &'static str { let s = String::from("a"); &s } //~ E0515
fn b3<'a>() -> &'a i32 { let x = 1; &x } //~ E0515
fn b4<'a>() -> Vec<&'a i32> { let x = 1; vec![&x] } //~ E0515
fn b5(x: i32) -> &'static i32 { &x } //~ E0515
fn b6() { let r: &String = { &String::from("a") }; let q = String::from("x").as_str().len(); let t = String::from("b").as_str(); println!("{t}{q}"); } //~ E0716
fn b7<'a>(s: &'a mut S) -> &'a mut i32 { let r = &mut s.a; let q = &mut s.a; *r = 1; q } //~ E0499
fn b8() { let mut s = S { a: 1, b: String::new(), v: vec![] }; let w = W(&mut s); s.a = 2; w.0.a = 3; } //~ E0506
fn b9() { let mut m: HashMap<i32, String> = HashMap::new(); let e = m.get(&1); m.insert(1, String::new()); println!("{e:?}"); } //~ E0502
fn c1(m: &mut HashMap<i32, String>) -> &mut String { match m.get_mut(&1) { Some(x) => x, None => { m.insert(1, String::new()); panic!() } } } //~ E0499
fn c2() { let mut n = 0; let mut f = || n += 1; n = 2; f(); } //~ E0506
fn c3() { let mut n = 0; let mut f = || n += 1; let mut g = || n += 2; f(); g(); } //~ E0499
fn c4() { let mut n = 0; let mut f = || n += 1; println!("{n}"); f(); } //~ E0502
fn c5() { let d; let x = 1; d = D(&x); } //~ E0597
fn c6(o: O) -> &'static str { let r = &o.s; let _q = r; "" }
fn c7<'a>(o: O, s: &'a mut Vec<&'a str>) { } fn c8() { let mut v: Vec<&i32> = vec![]; { let x = 1; v.push(&x); } println!("{v:?}"); } //~ E0597
fn c9() { let c = RefCell::new(vec![1]); let r = { let b = c.borrow(); &b[0] }; println!("{r}"); } //~ E0597
fn d1(l: &mut L) { let mut c = &mut *l; let r = &mut l.v; while let Some(ref mut n) = c.next { c = n; } *r = 1; } //~ E0499
fn d2() { let mut a = [1, 2, 3]; let x = &mut a[0]; let y = &mut a[1]; *x = 1; *y = 2; } //~ E0499
fn d3() { let mut t = (1, 2); let r = &mut t; t.0 = 3; r.1 = 4; } //~ E0506
fn d4(s: &mut S) { let r = &s.v; s.v.push(1); println!("{}", r.len()); } //~ E0502
fn d5() { let x = 1; let y; { let z = 2; y = two(&x, &z); } println!("{y}"); } //~ E0597
fn d6() { let mut s = String::from("ab"); let t = s.trim(); s.push('c'); println!("{t}"); } //~ E0502
fn d7() { let v = vec![String::new()]; let r = &v[0]; let w = v; println!("{r}"); } //~ E0505
fn d8() { let mut o = Some(1); if let Some(x) = &o { o = None; println!("{x}"); } } //~ E0506
fn d9(mut o: Option<i32>) { match o { Some(x) if { o = None; true } => {} _ => {} } } //~ E0506
fn e1() { let mut v = vec![1]; let c = || v.len(); v.push(2); println!("{}", c()); } //~ E0502
fn e2() -> impl Fn() -> i32 { let x = 1; || x } //~ E0373
fn e3() -> Box<dyn Fn() -> i32> { let x = 1; Box::new(|| x) } //~ E0373
fn e4() { let mut s = String::new(); let b: Box<dyn Fn() -> usize + '_> = Box::new(|| s.len()); s.push('a'); println!("{}", b()); } //~ E0502
fn e5<'a>(x: &'a mut &'a str) { let s = String::new(); *x = &s; } //~ E0597
fn e6() { let mut it = { let v = vec![1, 2]; v.iter().map(|x| x + 1) }; it.next(); } //~ E0597
fn e7() { let mut v = vec![1, 2]; let (a, b) = v.split_at_mut(1); v[0] = 1; a[0] = b[0]; } //~ E0499
fn e8() { let mut v = vec![3]; let m = v.iter().max(); v.sort(); println!("{m:?}"); } //~ E0502
fn e9() { let mut v = vec![1]; let c: Vec<&i32> = v.iter().collect(); v.clear(); println!("{c:?}"); } //~ E0502
fn main() {}
// rust-regions-1224 (doc/core/SPEC.md §15.5): programs wrong by a loan alone, one a line (bin/rust-front dup-check; its loans: nll-check)
