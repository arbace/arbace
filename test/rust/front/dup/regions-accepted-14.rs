//# regions-accepted-14
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: `fn` pointers of a written `for<'x>`, and a binder within a binder
fn eat<T>(t: T) {}
fn id(x: &u8) -> &u8 { x } fn fst<'a>(x: &'a u8, y: &u8) -> &'a u8 { x }
fn a(f: for<'x> fn(&'x u8) -> &'x u8) { let y = 2; let r = f(&y); eat(r); }
fn b<'a>(f: for<'x> fn(&'x u8)) -> fn(&'a u8) { f }
fn c() -> for<'x> fn(&'x u8) -> &'x u8 { id }
fn d(f: for<'x> fn(&'x u8, &u8) -> &'x u8) { let y = 2; let r; { let x = 1; r = f(&y, &x); } eat(r); }
fn e() { d(fst); let g: for<'x> fn(&'x u8, &u8) -> &'x u8 = fst; let h: for<'q, 'p> fn(&'q u8, &'p u8) -> &'q u8 = g; d(h); a(id); a(|x| x); }
fn f(f: fn(&u8) -> &u8) -> for<'x> fn(&'x u8) -> &'x u8 { f } fn g(f: for<'x> fn(&'x u8) -> &'x u8) -> fn(&u8) -> &u8 { f }
struct S { f: for<'x> fn(&'x mut u8) -> &'x mut u8, v: Vec<for<'x> fn(&'x u8)> }
fn h(s: S) { let mut x = 1; let a = (s.f)(&mut x); eat(a); let b = (s.f)(&mut x); eat(b); for f in s.v { f(&x); } }
fn i(f: for<'x> fn(&'x str) -> Option<&'x str>) -> usize { let s = String::from("a b"); let n = f(&s).map(|t| t.len()); drop(s); n.unwrap_or(0) }
type P = for<'x> unsafe extern "C" fn(&'x u8) -> i32; unsafe extern "C" fn cc(x: &u8) -> i32 { 1 } fn j() { let p: P = cc; unsafe { p(&1); } }
fn k(m: &mut std::collections::HashMap<u8, for<'x> fn(&'x u8) -> &'x u8>) { m.insert(1, id); let t = 5; let r = m[&1](&t); eat(r); }
fn l<'a>(f: for<'x> fn(&'x u8, &'a u8) -> &'a u8, y: &'a u8) -> &'a u8 { let t = 1; f(&t, y) }
fn m(f: for<'x> fn(fn(&'x u8)) , g: fn(&u8)) { f(g); }
fn n(f: for<'x> fn(Box<dyn Fn(&'x u8) + 'x>)) { f(Box::new(|x| {})); }
fn o(f: for<'x> fn(&'x u8) -> Box<dyn Fn() -> &'x u8 + 'x>) { let y = 1; eat(f(&y)()); }
fn main() { e(); j(); l(|_, y| y, &1); i(|s| s.split(' ').next()); }
