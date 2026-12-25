//# regions-refused-7
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-let-types-1225: a lifetime written in a `let`'s type
use std::{collections::HashMap, fmt::Debug};
struct R<'a> { x: &'a i32 }
struct P<'a> { v: Vec<&'a str> }
fn e1(x: &i32) { let y: &'static i32 = x; } //~ codeless
fn e2() { let x = 1; let y: &'static i32 = &x; } //~ E0597
fn e3<'a, 'b>(x: &'a i32, y: &'b i32) { let z: &'a i32 = y; } //~ codeless
fn e4<'a>(x: &i32) { let r: R<'a> = R { x }; } //~ E0621
fn e5() { let x = 1; let v: Vec<&'static i32> = vec![&x]; } //~ E0597
fn a1(x: &i32) { let (a, b): (&'static i32, i32) = (x, 1); } //~ codeless
fn a2() { let f = || { let t = 1; let y: &'static i32 = &t; }; } //~ E0597
fn a3<'a>(p: &mut P<'a>, s: &str) { let q: &mut P<'a> = p; q.v.push(s); } //~ E0621
fn a4<'a>() { let t = String::new(); let mut m: HashMap<&'a str, i32> = HashMap::new(); m.insert(&t, 1); } //~ E0597
fn a5() { let t = 1; let b: Box<dyn Debug + 'static> = Box::new(&t); } //~ E0597
fn a6<'a>(x: &'a mut i32) { let r: &'a mut i32 = &mut *x; *x = 1; let s = r; } //~ E0506
impl<'a> P<'a> { fn a7(&self, s: &'a str) { let r: &'a P<'a> = self; } } //~ codeless
fn a8() { let y: &'static str; let t = String::new(); y = &t; } //~ E0597
fn main() {}
