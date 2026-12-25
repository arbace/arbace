//# taken-loans
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
use std::{cell::Cell, collections::HashMap};
fn eat<T>(t: T) {}
fn keep(x: &'static i32) {}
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
fn main() {}
// a function whose signature lends, given to a library's: what it gives back is known by a projection of its type
fn first(s: &str) -> &str { s }
fn v5<'a, 'b>(v: &[&'b str], x: &'a str) -> Vec<&'a str> { v.iter().copied().map(first).collect() } //~ codeless
