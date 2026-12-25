//# regions-accepted-11
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-let-types-1225: right programs that write a lifetime in a `let`'s type
use std::{borrow::Cow, cell::RefCell, collections::HashMap, fmt::Debug, marker::PhantomData, sync::{Mutex, OnceLock}};
struct R<'a> { x: &'a i32 }
struct P<'a> { v: Vec<&'a str>, n: &'static str }
static G: Mutex<i32> = Mutex::new(1);
static N: [&str; 2] = ["a", "b"];
const K: &[u8] = &[1, 2];
fn g1(x: &'static i32) { let y: &'static i32 = x; let z: &'static [i32] = &[1, 2]; let s: &'static str = "a"; let t: &i32 = y; }
fn g2<'a>(x: &'a i32) -> &'a i32 { let y: &'a i32 = x; let t = 1; let w: &i32 = &t; y }
fn g3<'a>(x: &'a i32) { let t = 1; let r: R<'a> = R { x }; let q: R<'_> = R { x: &t }; let u: R = R { x: &t }; }
fn g4<'a>(p: &mut P<'a>, s: &'a str) -> &'static str { let q: &mut P<'a> = p; q.v.push(s); let n: &'static str = q.n; n }
fn g5() -> usize { let g: &'static Mutex<i32> = &G; let n: &'static str = N[1]; let k: &'static [u8] = K; let a: &'static [&'static str; 2] = &N; n.len() + k.len() + *g.lock().unwrap() as usize }
fn g6() -> &'static mut Vec<i32> { let b: &'static mut Vec<i32> = Box::leak(Box::new(vec![1])); b.push(2); b }
fn g7<'a, 'b: 'a>(x: &'a str, y: &'b str) -> &'a str { let z: &'a str = y; if x.len() > 1 { x } else { z } }
fn g8<'a>(m: &HashMap<&'a str, i32>, k: &'a str) -> Vec<&'a str> { let mut v: Vec<&'a str> = Vec::new(); for (n, _) in m { let s: &'a str = *n; v.push(s); } v.push(k); v }
fn g9<'a>(x: &'a [i32]) -> impl Iterator<Item = &'a i32> { let i: std::slice::Iter<'a, i32> = x.iter(); i.filter(|n| { let m: &'static i32 = &3; **n > *m }) }
fn h1<'a, T: Debug + 'a>(t: T) -> Box<dyn Debug + 'a> { let b: Box<dyn Debug + 'a> = Box::new(t); b }
fn h2<'a>(s: &'a str) -> Cow<'a, str> { let c: Cow<'a, str> = Cow::Borrowed(s); let d: Cow<'static, str> = Cow::Owned(c.to_string()); c }
fn h3() -> &'static str { static C: OnceLock<String> = OnceLock::new(); let s: &'static String = C.get_or_init(|| String::from("x")); s }
fn h4<'a>(x: &'a mut Vec<i32>) -> &'a mut i32 { let v: &'a mut Vec<i32> = x; let l: &'a mut i32 = v.last_mut().unwrap(); l }
fn h5() { let f: for<'x> fn(&'x mut i32) = |n| *n += 1; let mut v = 1; f(&mut v); f(&mut v); let g: &dyn for<'x> Fn(&'x mut i32) = &|n: &mut i32| *n += 1; g(&mut v); g(&mut v); let h: fn(&'static str) -> usize = str::len; h("a"); }
fn h6<'a>(x: &'a RefCell<Vec<&'a str>>, s: &'a str) { let r: std::cell::RefMut<'a, Vec<&'a str>> = x.borrow_mut(); let mut r = r; r.push(s); }
fn h7<'a>(s: &'a str) { let (h, t): (&'a str, &'a str) = s.split_at(1); let o: Option<&'a str> = s.lines().next(); let Some(l): Option<&'a str> = o else { return }; let p: PhantomData<&'a ()> = PhantomData; }
fn h8(x: *const i32) -> i32 { let r: &'static i32 = unsafe { &*x }; let q: &'static i32 = unsafe { std::mem::transmute::<&i32, &'static i32>(&*x) }; *r + *q }
impl<'a> P<'a> { fn h9(&self) -> &'a str { let f: &'a str = self.v[0]; let g: &Vec<&'a str> = &self.v; let c = |i: usize| { let s: &'a str = g[i]; s.len() }; c(0); f } }
fn k1<'a>(x: &'a i32) { let c = move || { let y: &'a i32 = x; *y }; c(); let d = |z: &'a i32| { let w: &'a i32 = z; w }; d(x); }
fn k2() { let a: &'static str; let b: &'static i32; if N.len() > 1 { a = "x"; } else { a = N[0]; } b = &7; let _: &'static str = a; let _x: Result<&'static str, i32> = Ok(a); }
fn main() {}
