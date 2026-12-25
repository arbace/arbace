//# regions-refused-12
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-closure-objects-1225: beside regions-accepted-18's forms, what rustc refuses: a local's loan or the parameter in what the closure gives back
use std::fmt::Debug;
fn i1<F>(f: F) where F: Fn(&str) -> Box<dyn Iterator<Item = &str> + '_> {}
fn i2<F>(f: F) where F: Fn(&str) -> Box<dyn Debug + '_> {}
fn i3(f: &dyn Fn(&str) -> Box<dyn Iterator<Item = &str> + '_>) {}
fn i4(f: impl Fn(&[String]) -> Box<dyn Iterator<Item = &String> + '_>) {}
fn i8(v: &mut Vec<Box<dyn Fn(&str) -> Box<dyn Iterator<Item = &str> + '_>>>) { v.push(Box::new(|b| { let s = b.to_string(); Box::new(s.split(',')) })); } //~ E0515
fn i7(f: impl Fn(&str) -> (&str, Box<dyn Iterator<Item = &str> + '_>)) {}
fn j3<F>(f: F) where F: Fn(&str) -> Box<dyn Debug> {}
fn j6<F>(f: F) where F: Fn(&mut Vec<i32>) -> Box<dyn FnMut(i32) + '_> {}
fn w1() { i1(|b| { let s = b.to_string(); Box::new(s.split(',')) }); } //~ E0515
fn w2() { i2(|b| { let n = b.len(); Box::new(&n) }); } //~ E0515
fn w3() { i3(&|b| { let s = b.to_string(); Box::new(s.split(',')) }); } //~ E0515
fn w4() { i4(|b| { let v = b.to_vec(); Box::new(v.iter()) }); } //~ E0515
fn w5() { i7(|b| { let s = b.to_string(); (b, Box::new(s.lines())) }); } //~ E0515
fn w6() { j3(|b| Box::new(b)); } //~ codeless
fn w7() { j6(|v| { let mut n = 0; Box::new(|i| n = i) }); } //~ E0373
fn main() {}
