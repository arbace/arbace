//# regions-accepted-18
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-closure-objects-1225: a closure given to a bound or an object whose result is an object that lives as long as the closure's parameter
use std::fmt::Debug;
mod a { use std::fmt::Debug;
fn i1<F>(f: F) where F: Fn(&str) -> Box<dyn Iterator<Item = &str> + '_> {}
fn i2<F>(f: F) where F: Fn(&str) -> Box<dyn Debug + '_> {}
fn i3(f: &dyn Fn(&str) -> Box<dyn Iterator<Item = &str> + '_>) {}
fn i4(f: impl Fn(&[String]) -> Box<dyn Iterator<Item = &String> + '_>) {}
fn i5(f: fn(&str) -> Box<dyn Iterator<Item = &str> + '_>) {}
struct W<'a>(&'a str);
fn i6(f: impl Fn(&str) -> W<'_>) {}
fn or<'a, U, F: FnOnce() -> U + 'a>(u: U, f: F) -> (U, Box<dyn FnOnce() -> U + 'a>) { (u, Box::new(f)) }
fn i7<U>(f: impl Fn(&str) -> (&str, Box<dyn Iterator<Item = &str> + '_>)) {}
fn i8(v: &mut Vec<Box<dyn Fn(&str) -> Box<dyn Iterator<Item = &str> + '_>>>) { v.push(Box::new(|b| Box::new(b.split(',')))); }
fn q1() { i1(|b| Box::new(b.split(','))); }
fn q2() { i1(|b| Box::new(b.split(',').map(move |c| if c == b { b } else { c }))); }
fn q3() { i2(|b| Box::new(b)); }
fn q4() { i2(|b| Box::new((b, 1))); }
fn q5() { i3(&|b| Box::new(b.split(','))); }
fn q6() { i4(|b| Box::new(b.iter())); }
fn q7() { i4(|b| Box::new(b.iter().filter(|s| s.len() > 1))); }
fn q8() { i5(|b| Box::new(b.split(','))); }
fn q9() { i6(|b| W(b)); i6(|b| { let k = || W(b); k() }); }
fn r1() { i7::<()>(|b| (b, Box::new(b.lines()))); }
fn r2() { i1(|b| Box::new(std::iter::once(1).map(move |_| b))); }
fn r3() { i1(|b| { let v: Vec<&str> = b.lines().collect(); Box::new(v.into_iter()) }); }
fn j1<F>(f: F) where F: Fn(&str) -> (&str, Box<dyn Iterator<Item = &str> + '_>) {}
fn j3<F>(f: F) where F: Fn(&str) -> Box<dyn Debug> {}
fn j4<T, F: Fn(&T) -> Box<dyn Debug + '_>>(t: T, f: F) {}
fn j5<'a, F: Fn(&'a str) -> Box<dyn Debug + 'a>>(s: &'a str, f: F) -> Box<dyn Debug + 'a> { f(s) }
fn j6<F>(f: F) where F: Fn(&mut Vec<i32>) -> Box<dyn FnMut(i32) + '_> {}
fn j7<F>(f: F) where F: Fn(&str) -> Result<Box<dyn Debug + '_>, Box<dyn std::error::Error>> {}
fn s1() { j1(|b| (b, Box::new((0..1).map(move |_| b)))); j3(|b| Box::new(b.len())); }
fn s2(k: &str) { j4(k, |b| Box::new(*b)); j4(vec![1], |b| Box::new(b)); let c = |b| Box::new(b) as Box<dyn Debug>; c(1); }
fn s3<'a>(k: &'a str) -> Box<dyn Debug + 'a> { j5(k, |b| Box::new(b)) }
fn s4() { j6(|v| Box::new(|i| v.push(i))); j6(|v| Box::new(move |i| { v.clear(); v.push(i) })); j7(|b| if b == "" { Err("e".into()) } else { Ok(Box::new(b)) }); }
}
mod b { use std::fmt::Debug;
type Bx = Box<dyn Fn(&str) -> Box<dyn Debug + '_>>;
struct S { f: Bx, g: Option<Box<dyn for<'q> Fn(&'q str) -> Box<dyn Debug + 'q>>> }
fn i8(v: &mut Vec<Bx>) { v.push(Box::new(|b| Box::new(b))); }
fn i9() -> Bx { Box::new(|b| Box::new(b)) }
fn ia() -> S { S { f: Box::new(|b| Box::new(b)), g: Some(Box::new(|b| Box::new(b))) } }
fn ib() { let v: Vec<Bx> = vec![Box::new(|b| Box::new(b)), Box::new(|b| Box::new(b.len()))]; for f in &v { f("a"); } }
fn ic() -> impl Fn(&str) -> Box<dyn Debug + '_> { |b| Box::new(b) }
fn id<'a>(k: &'a str) -> impl for<'q> Fn(&'q str) -> Box<dyn Debug + 'q> + 'a { move |b| Box::new((b, k.len())) }
}
// (bounds that name their lifetimes)
mod c {
fn n6<F>(f: F) where F: for<'x, 'y> Fn(&'x str, &'y str) -> &'y str {}
fn e6<F>(f: F) where F: Fn(&str) -> &str {}
fn n7<F>(f: F) where F: for<'x, 'y> Fn(&'x str, &'y str) -> Box<dyn Fn() -> &'y str + 'y> {}
fn e7<F>(f: F) where F: for<'q> Fn(&'q str) -> Box<dyn Fn() -> &'q str + 'q> {}
fn n8<F>(f: F) where F: for<'x, 'y> Fn(&'x str, &'y str) -> Box<dyn Iterator<Item = &'y str> + 'y> {}
fn or<'a, U, F: FnOnce() -> U + 'a>(u: U, f: F) -> (U, Box<dyn FnOnce() -> U + 'a>) { (u, Box::new(f)) }
fn n9<F>(f: F) where F: for<'x, 'y> Fn(&'x str, &'y str) -> (&'y str, Box<dyn FnOnce() -> &'y str + 'y>) {}
fn e9<F>(f: F) where F: for<'y> Fn(&'y str) -> (&'y str, Box<dyn FnOnce() -> &'y str + 'y>) {}
fn p1(o: Option<&'static str>) { n6(|_, b| o.map_or(b, |x| b)); }
fn p2() { n7(|_, b| Box::new(|| -> &str { b })); e7(|b| Box::new(|| -> &str { b })); }
fn p3() { n7(|_, b| Box::new(move || b)); e7(|b| Box::new(move || b)); n8(|_, b| Box::new(b.split(',').map(move |c| if c == b { b } else { c }))); }
fn p4() { n9(|_, b| or(b, || b)); }
fn p5() { e9(|b| or(b, || b)); }
fn p6<'y>(b: &'y str) -> (&'y str, Box<dyn FnOnce() -> &'y str + 'y>) { or(b, || b) }
fn p7() { n9(|_, mut b| { let r = b; b = "z"; (r, Box::new(move || b)) }); n6(|a, b| { let k = b; let g = || k; g() }); n6(|a, b| { let g = |n: usize| &b[n..]; g(a.len()) }); }
}
mod d { use std::fmt::Debug;
fn v1(f: impl FnMut(&str, &dyn Debug)) {} fn v2(f: &mut dyn FnMut(&str, &dyn Debug)) {} fn v3<F>(f: F) where F: FnMut(&str, &mut dyn FnMut(&str)) {}
fn v5(f: impl for<'x> Fn(&'x dyn Debug) -> &'x dyn Debug) {} fn v6(f: impl for<'x> Fn(&'x (dyn Debug + 'x)) -> Box<dyn Debug + 'x>) {} fn v7(f: impl for<'x> Fn(&'x (dyn Debug + 'static)) -> &'x (dyn Debug + 'static)) {}
fn x1<'k>(k: &'k str) { let mut l = vec![k]; let mut n = vec![]; v1(|s, d| { l.push(k); n.push(format!("{s}{d:?}")) }); v2(&mut |s, d| l.push(&k[s.len()..])); v3(|s, g| { g(s); g(k) }); }
trait Tr { fn n(&self) -> u8; } fn hm<'a>(d: &mut (dyn Tr + 'a), l: &mut Vec<&'a str>) {} fn v8<'a>(f: &mut dyn FnMut(&mut (dyn Tr + 'a), &mut Vec<&'a str>)) {} fn v9<'a>(f: impl FnMut(&mut (dyn Tr + 'a), &mut Vec<&'a str>)) {}
fn va(f: impl FnMut(&mut (dyn Tr + '_), &dyn Tr)) {} fn hn(d: &mut (dyn Tr + '_)) {}
fn x6<'a>(k: &'a str) { v8(&mut |d, l| hm(d, l)); v8(&mut |d: &mut (dyn Tr + 'a), l| hm(d, l)); v9(|d, l| hm(d, l)); va(|d, e| { hn(d); hn(d); e.n(); }); }
fn x5() { v5(|d| d); v6(|d| Box::new(d)); v7(|d| d); }
}
// (a boxed closure's parameter whose object has the called function's lifetime, a variable there)
mod e { trait Tr { fn n(&self) -> u8; } fn tag<'a>(d: &(dyn Tr + 'a)) -> &'a str { "" } type C<'a, 'c> = Box<dyn FnMut(&(dyn Tr + 'a)) + 'c>;
struct S<'a> { f: C<'a, 'a> }
fn b1<'a, 'c>(f: C<'a, 'c>) {}
fn a1<'a>(l: &mut Vec<&'a str>) { b1(Box::new(|d| l.push(tag(d)))); }
fn a2<'a>(l: &'a mut Vec<&'a str>) -> S<'a> { S { f: Box::new(move |d| l.push(tag(d))) } }
fn a3<'a>(l: &'a mut Vec<&'a str>) -> C<'a, 'a> { Box::new(move |d| l.push(tag(d))) }
}
// (a29f's: a closure whose own parameter writes its object's lifetime)
mod f { trait Tr { fn n(&self) -> u8; } fn tag<'a>(d: &(dyn Tr + 'a)) -> &'a str { "" }
fn b1<'a>(v: &'a [Box<dyn Tr + 'a>]) { let mut l: Vec<&'a str> = vec![]; v.iter().for_each(|b| l.push(tag(b.as_ref()))); }
fn b2<'a>(v: &'a [Box<dyn Tr + 'a>]) { let mut l: Vec<&'a str> = vec![]; v.iter().for_each(|b| l.push(tag(&**b))); }
fn b3<'a>(l: &mut Vec<&'a str>, x: &(dyn Tr + 'a)) { let mut g = |d: &(dyn Tr + 'a)| l.push(tag(d)); g(x); }
fn b4<'a>(l: &mut Vec<&'a str>, x: &(dyn Tr + 'a)) { let mut g = |d: &(dyn Tr + 'a)| { l.push("a"); d.n() }; g(x); }
fn b5<'a>(x: &(dyn Tr + 'a)) -> &'a str { let g = |d: &(dyn Tr + 'a)| -> &'a str { tag(d) }; g(x) }
fn b6(x: &(dyn Tr + 'static)) -> &'static str { let g = |d: &(dyn Tr + 'static)| -> &'static str { tag(d) }; g(x) }
}
// (beside regions-refused-12's: an iterator over objects)
mod g { trait Shape { fn name(&self) -> &str; } struct Sq(String); impl Shape for Sq { fn name(&self) -> &str { &self.0 } }
fn m1() { let mut b: Vec<Box<dyn Shape>> = vec![Box::new(Sq("q".into()))]; let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); println!("{m:?}"); b.clear(); }
fn m2() { let mut b: Vec<Box<dyn Shape>> = Vec::new(); b.push(Box::new(Sq("q".into()))); let m: Vec<String> = b.iter().map(|x| x.name().to_string()).collect(); drop(b); println!("{m:?}"); }
fn m3() { let mut b: Vec<Box<dyn Shape>> = Vec::new(); let m: Vec<_> = b.iter().filter(|x| x.name() == "a").collect(); println!("{}", m.len()); b.retain(|x| x.name() != "a"); }
fn m4() -> usize { let b: Vec<Box<dyn Shape>> = vec![]; let m = b.iter().map(|x| x.name().len()).next(); drop(b); m.unwrap() }
fn n1(mut b: Vec<Box<dyn Shape>>) { let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); println!("{m:?}"); b.clear(); }
fn n2(mut b: Vec<Box<dyn Shape>>) { let m = b.iter().filter(|x| x.name() == "a").count(); b.clear(); println!("{}", m); }
fn n3(b: Vec<Box<dyn Shape>>) -> usize { let m = b.iter().map(|x| x.name().to_string()).next(); drop(b); m.unwrap().len() }
fn n4<'a>(b: &'a Vec<Box<dyn Shape>>) -> Vec<&'a str> { let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); m }
}
fn main() {}
