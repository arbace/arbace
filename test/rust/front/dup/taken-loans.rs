//# taken-loans
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
// a closure's tail given to a known type: whether it borrows the variable or what the variable points to
fn d1<'a>(b: &'a str) -> Box<dyn Fn() -> &'a str + 'a> { Box::new(|| b) } //~ E0373
// (rust-closure-objects-1225) the lifetimes of a closure whose expected result holds an object with a lifetime are not known
use std::fmt::Debug;
fn i1<F>(f: F) where F: Fn(&str) -> Box<dyn Iterator<Item = &str> + '_> {}
fn i2<F>(f: F) where F: Fn(&str) -> Box<dyn Debug + '_> {}
fn i3(f: &dyn Fn(&str) -> Box<dyn Debug + '_>) {}
fn i4(f: impl Fn(&str) -> Box<dyn Debug + '_>) {}
fn o1<'a>(k: &'a str) { i2(|b| { let mut l = vec![k]; l.push(b); let z: Vec<&'a str> = l; Box::new(1) }); } //~ codeless
fn o2(k: String) { i2(move |b| Box::new(&k)); } //~ codeless
fn o3(k: String) { i3(&move |b| Box::new(&k)); } //~ codeless
fn o4(k: String) { i4(move |b| Box::new(&k)); } //~ codeless
fn o5(k: String) { i1(move |b| Box::new(k.split(','))); } //~ codeless
fn i5<'a, F>(f: F) where F: Fn(&str) -> Box<dyn Debug + 'a> {}
fn o6<'a>(k: &'a str) { i5::<'a, _>(|s| Box::new(s)); } //~ codeless
fn main() {}
