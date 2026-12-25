//# regions-refused-6
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-3-1224: regions-accepted-10's locals, where the call gives the loan back
use std::rc::Rc;
fn xa(p: &dyn for<'x> Fn(&'x str) -> &'x str) -> usize { let q = p; let r = { let t = String::from("ab"); q(&t) }; r.len() } //~ E0597
fn xb(p: Rc<dyn Fn(&mut i32) -> &mut i32>, v: &mut i32) { let q = p.clone(); let a = q(v); let b = q(v); *a = 1; *b = 2; } //~ E0499
fn xc<'c>(cs: &[Box<dyn Fn(&mut Vec<&'c str>)>], v: &mut Vec<&'c str>) { let c = &cs[0]; let t = String::new(); v.push(&t); c(v); } //~ E0597
fn xd<'c>(c: &dyn Fn(&'c mut i32), v: &'c mut i32) { let d = c; d(v); d(v); } //~ E0499
fn main() {}
