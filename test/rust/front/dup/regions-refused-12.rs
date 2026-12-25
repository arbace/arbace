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
// (a29f's) `&dyn Tr` among the parameters: its object's bound is the reference's lifetime, so the signature is known
fn v1(f: impl FnMut(&str, &dyn Debug)) {}
fn v2(f: &mut dyn FnMut(&str, &dyn Debug)) {}
fn v3<F>(f: F) where F: FnMut(&str, &mut dyn FnMut(&str)) {}
fn x1(k: &str) { let mut l = vec![k]; v1(|s, _| l.push(s)); } //~ E0521
fn x2(k: &str) { let mut l = vec![k]; v2(&mut |s, _| l.push(s)); } //~ E0521
fn x3(k: &str) { let mut l = vec![k]; v3(|s, _| l.push(s)); } //~ E0521
trait Tr { fn n(&self) -> u8; }
fn v5(f: impl for<'x> FnMut(&'x dyn Tr, &mut Vec<Box<dyn Tr + 'x>>)) {}
fn hs(d: &(dyn Tr + 'static)) {}
fn v6(f: impl FnMut(&dyn Tr)) {}
fn x5() { v6(|d| hs(d)); } //~ E0521
// (a29f's: beside regions-accepted-18's closures that write their parameter's object's lifetime)
fn tag<'a>(d: &(dyn Tr + 'a)) -> &'a str { "" }
fn c1<'a>(l: &mut Vec<&'a (dyn Tr + 'a)>) { let mut g = |d: &(dyn Tr + 'a)| l.push(d); } //~ E0521
fn c2<'a>(x: &(dyn Tr + 'a)) -> &'static str { let g = |d: &(dyn Tr + 'a)| -> &'static str { tag(d) }; g(x) } //~ codeless
fn c4<'a>(l: &mut Vec<&'a str>) { let mut g = |d: &(dyn Tr + 'a), s: &str| l.push(s); } //~ E0521
// (an iterator's Item is from outside the bound that a closure is given to, its objects' lifetimes too)
trait Shape { fn name(&self) -> &str; }
struct Sq(String); impl Shape for Sq { fn name(&self) -> &str { &self.0 } }
fn m1() { let mut b: Vec<Box<dyn Shape>> = vec![Box::new(Sq("q".into()))]; let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); b.clear(); println!("{m:?}"); } //~ E0502
fn m2() { let mut b: Vec<Box<dyn Shape>> = Vec::new(); b.push(Box::new(Sq("q".into()))); let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); drop(b); println!("{m:?}"); } //~ E0505
fn m4() -> usize { let b: Vec<Box<dyn Shape>> = vec![]; let m = b.iter().map(|x| x.name()).next(); drop(b); m.unwrap().len() } //~ E0505
fn m3() { let mut b: Vec<Box<dyn Shape>> = Vec::new(); let m: Vec<_> = b.iter().filter(|x| x.name() == "a").collect(); b.clear(); println!("{}", m.len()); } //~ E0502
fn n1(mut b: Vec<Box<dyn Shape>>) { let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); b.clear(); println!("{m:?}"); } //~ E0502
fn n2(mut b: Vec<Box<dyn Shape>>) { let m: Vec<&Box<dyn Shape>> = b.iter().filter(|x| x.name() == "a").collect(); b.clear(); println!("{}", m.len()); } //~ E0502
fn n3(b: Vec<Box<dyn Shape>>) -> usize { let m = b.iter().map(|x| x.name()).next(); drop(b); m.unwrap().len() } //~ E0505
fn n4(b: Vec<Box<dyn Shape>>) -> Vec<String> { let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); drop(b); m.iter().map(|s| s.to_string()).collect() } //~ E0505
fn main() {}
