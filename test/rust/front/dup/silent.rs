//# silent-accepted
// rf: bodies
#![allow(warnings)]
use std::fmt::Debug; use std::convert::Infallible;
#[repr(packed)] #[derive(Clone, Copy, Debug, PartialEq, PartialOrd, Default)] struct Pd { a: u8, b: u32 } #[repr(C, packed(2))] #[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)] struct Pt(u8, u32, (u8, u64));
#[repr(packed)] struct Pg<T: Copy>(u8, T); fn g1(p: &Pg<u16>) -> u16 { p.1 } #[repr(packed)] struct Po { a: [u8; 4], b: Pu, c: (u8, u8) } struct Pu(u8); fn g2(p: &Po) -> u8 { let r = &p.a; let s = &p.b; let t = &p.c; r[0] + s.0 + t.1 }
#[repr(usize)] enum Hi { X = 0x8000_0000_0000_0000, Y } #[repr(u64)] enum Hj { X = u64::MAX - 1, Y } #[repr(i8)] enum Lo { X = i8::MIN, Y, Z = i8::MAX }
fn u1(u: usize) -> i32 { match u { 0..=18446744073709551615 => 1, usize::MAX.. => 2 } } fn u2(u: isize) -> i32 { match u { ..0 => 1, 0 => 2, 1.. => 3 } } fn u3(u: usize) -> i32 { match u { 0 => 1, 1..=9 => 2, 10.. => 3 } }
fn n1(x: Result<u8, Infallible>) -> u8 { match x { Ok(v) => v } } fn n2(x: &Result<u8, Infallible>) -> u8 { match x { Ok(v) => *v, Err(_) => 1 } } fn n3(x: &Infallible) -> u8 { match *x {} } struct In { r: Result<u8, Infallible> } fn n4(x: In) -> u8 { let Ok(v) = x.r; v }
trait Uf { unsafe fn u(&self) -> u8; fn s(&self) {} } impl Uf for u8 { unsafe fn u(&self) -> u8 { *self } }
struct Se(u8); impl std::ops::Deref for Se { type Target = Se; fn deref(&self) -> &Se { self } } fn own(x: Se) -> u8 { x.0 }
fn deep(b: Box<Box<Box<Box<Box<Box<Box<Box<Box<Box<Pu>>>>>>>>>>) -> u8 { b.0 }
fn main() {}
//# silent-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::convert::Infallible;
#[derive(Clone, Copy)] struct In { a: u32 } #[repr(packed)] struct Q { a: u8, b: In, c: (u8, u16) } #[repr(packed)] struct G<T>(u8, T);
fn q1(q: &Q) -> u32 { let r = &q.b; r.a } //~ E0793
fn q2(q: &Q) -> u8 { let r = &q.c; r.0 } //~ E0793
fn q3<T>(q: &G<T>) { let r = &q.1; } //~ E0793
fn m1(u: usize) -> i32 { match u { 0..=18446744073709551615 => 1 } } //~ E0004
fn m2(u: isize) -> i32 { match u { -9223372036854775808..=9223372036854775807 => 1 } } //~ E0004
fn m3(x: &Result<u8, Infallible>) -> u8 { match x { Ok(v) => *v } } //~ E0004
fn main() {}
//# silent-refused-items
// rf: lines
#![allow(warnings)]
struct Al { a: Ah } #[repr(align(8))] struct Ah(u8);
#[repr(packed)] struct Pk { x: Al } //~ E0588
#[repr(align(0x3))] struct T(u8); //~ E0589
#[repr(isize)] enum C { X = isize::MAX, Y } //~ E0370
#[repr(usize)] enum D { X = usize::MAX, Y } //~ E0370
#[repr(u64)] enum E { X = u64::MAX, Y } //~ E0370
trait Uf { unsafe fn u(&self); fn s(&self); }
impl Uf for u8 { fn u(&self) {} fn s(&self) {} } //~ E0053
impl Uf for i8 { unsafe fn u(&self) {} unsafe fn s(&self) {} } //~ E0053
fn main() {}
//# silent-refused-fields
// rf: bodies
// rf: lines
#![allow(warnings)]
mod m { pub struct A { x: u8 } pub struct B(u8, pub u8); } struct S(i32);
fn f1(a: &m::A) -> u8 { a.x } //~ E0616
fn f2(a: Box<m::B>) -> u8 { a.0 } //~ E0616
fn f3(a: std::rc::Rc<m::A>) -> u8 { a.x } //~ E0616
fn f4(v: Vec<u8>) -> usize { v.len } //~ E0616
fn f5() -> usize { std::mem::offset_of!(S, nope) } //~ E0609
fn main() {}
//# silent2-accepted
// rf: bodies
#![allow(warnings)]
use std::error::Error; use std::fmt; use std::any::Any;
#[repr(packed(2), packed(2))] struct A3(u8, u32); #[repr(align(536870912))] struct B5(u8); #[repr(C, packed(0x4))] union U { a: u8, b: u64 } #[repr(align(4), align(0x10))] struct Al(u8);
#[derive(Debug)] struct Er(Option<Box<dyn Error + Send + Sync>>); impl fmt::Display for Er { fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result { f.write_str("e") } }
impl Error for Er { fn source(&self) -> Option<&(dyn Error + 'static)> { self.0.as_ref().map(|b| &**b as &(dyn Error + 'static)) } }
trait T { fn f(a: unsafe fn()); extern "C" fn g(); fn h(a: extern "C" fn(u8)); unsafe extern "C" fn i(); fn j() -> unsafe fn(u8); fn k(a: &dyn Fn(u8)); fn m<'a>(a: &'a u8, b: fn(&u8)); fn n(a: Box<dyn Any + Send>); extern "Rust" fn o(); fn p(a: extern "Rust" fn()); type C; fn q(a: Self::C); }
impl T for u8 { fn f(a: unsafe fn()) {} extern "C" fn g() {} fn h(a: extern "C" fn(u8)) {} unsafe extern "C" fn i() {} fn j() -> unsafe fn(u8) { |_| {} } fn k(a: &dyn Fn(u8)) {} fn m(a: &u8, b: fn(&u8)) {} fn n(a: Box<dyn Any + Send>) {} fn o() {} fn p(a: fn()) {} type C = extern "C" fn(); fn q(a: extern "C" fn()) {} }
struct Al2; unsafe impl std::alloc::GlobalAlloc for Al2 { unsafe fn alloc(&self, l: std::alloc::Layout) -> *mut u8 { std::ptr::null_mut() } unsafe fn dealloc(&self, p: *mut u8, l: std::alloc::Layout) {} }
struct It(Box<dyn Iterator<Item = u8>>); impl Iterator for It { type Item = u8; fn next(&mut self) -> Option<u8> { self.0.next() } fn fold<B, F: FnMut(B, u8) -> B>(self, b: B, f: F) -> B { b } }
trait Cm<T>: FnMut(T) -> T {} impl<T, F: FnMut(T) -> T> Cm<T> for F {} fn rm<T, F: Cm<T>>(mut f: F, t: T) -> T { f(t) } fn cm() -> i32 { let mut n = 0; rm(|x| { n += x; n }, 1) } fn cs(s: String) -> String { rm(move |x: String| x + &s, String::new()) }
fn main() {}
//# silent2-items
// rf: lines
#![allow(warnings)]
#[repr(packed(2), packed(4))] struct A1(u8, u32); //~ E0634
#[repr(packed)] #[repr(packed(2))] struct A2(u8, u32); //~ E0634
#[repr(packed(2), packed(2))] struct A3(u8, u32);
#[repr(packed(3))] struct B1(u8); //~ E0589
#[repr(packed(0b11))] struct B2(u8); //~ E0589
#[repr(packed(0))] struct B3(u8); //~ E0589
#[repr(align(1073741824))] struct B4(u8); //~ E0589
#[repr(align(536870912))] struct B5(u8);
#[repr(align(0))] struct B6(u8); //~ E0589
#[repr(packed(1073741824))] struct B7(u8); //~ E0589
#[repr(align(0x3))] union B8 { a: u8 } //~ E0589
#[repr(align(6))] enum B9 { X } //~ E0589
trait T { fn f(a: unsafe fn()); extern "C" fn g(); fn h(a: extern "C" fn()); unsafe extern "C" fn i(); fn j() -> unsafe fn(u8); fn k(a: &dyn Fn(u8)); fn l(a: fn(u8)); fn m<'a>(a: &'a u8); }
impl T for u8 {
 fn f(a: fn()) {} //~ E0053
 fn g() {} //~ E0053
 fn h(a: fn()) {} //~ E0053
 unsafe fn i() {} //~ E0053
 fn j() -> fn(u8) { |_| {} } //~ E0053
 fn k(a: &dyn FnMut(u8)) {} //~ E0053
 fn l(a: fn(i8)) {} //~ E0053
 fn m(a: &u8) {}
}
trait U { fn f(a: fn()); fn g(); }
impl U for u8 {
 fn f(a: unsafe fn()) {} //~ E0053
 extern "C" fn g() {} //~ E0053
}
fn main() {}
//# silent2-bodies
// rf: bodies
// rf: lines
#![allow(warnings)]
trait Cb: Fn(i32) -> i32 {} impl<F: Fn(i32) -> i32> Cb for F {} fn rb<F: Cb>(f: F) -> i32 { f(1) }
trait Cm: FnMut(i32) -> i32 {} impl<F: FnMut(i32) -> i32> Cm for F {} fn rm<F: Cm>(mut f: F) -> i32 { f(1) }
trait Cs: FnMut() -> String {} impl<F: FnMut() -> String> Cs for F {} fn rs<F: Cs>(mut f: F) -> String { f() }
fn e1() -> i32 { let mut n = 0; rb(|x| { n += x; n }) } //~ E0594
fn e2() -> i32 { let mut v = vec![1]; rb(|x| { v.push(x); 1 }) } //~ E0596
fn e3(s: String) -> String { rs(move || s) } //~ E0507
fn e4(b: &dyn Cm) -> i32 { b(1) } //~ E0596
fn main() {}
//# silent2-objects
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::marker::PhantomData; use std::rc::Rc;
trait Tr {} impl Tr for i32 {} struct P<T: ?Sized>(PhantomData<T>, T); struct Q<T: ?Sized>(T); struct NoC<T: ?Sized>(Box<T>); struct Two<T, U: ?Sized>(T, U);
fn e1() { let b: Box<P<dyn Tr>> = Box::new(P(PhantomData, 1i32)); } //~ E0308
fn e3(n: NoC<i32>) -> NoC<dyn Tr> { n } //~ E0308
fn e4(n: Rc<Two<i32, i32>>) -> Rc<Two<u8, dyn Tr>> { n } //~ E0308
fn e6(v: Vec<Box<i32>>) -> Vec<Box<dyn Tr>> { v } //~ E0308
fn e7(c: *const i32) -> *mut dyn Tr { c } //~ E0308
fn main() {}
//# silent2-uncovered
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::sync::atomic::Ordering; use std::io::ErrorKind;
#[derive(Clone, Copy)] union U { a: u8, b: i8 } #[derive(PartialEq, Eq)] struct P(u8, u8); const Z: P = P(1, 2);
fn f1(u: U) -> i32 { unsafe { match u { U { a: 1 } => 1, U { b: 2 } => 2 } } } //~ E0004
fn f2(o: Ordering) -> i32 { match o { Ordering::Relaxed => 1, Ordering::SeqCst => 2, Ordering::Acquire => 3, Ordering::Release => 4, Ordering::AcqRel => 5 } } //~ E0004
fn f3(k: ErrorKind) -> i32 { match k { ErrorKind::NotFound => 1 } } //~ E0004
fn f4(x: f64) -> i32 { match x { 0.0..=1.0 => 1, 2.0 => 2 } } //~ E0004
fn f5(p: P) -> i32 { match p { Z => 1 } } //~ E0004
fn f6(u: (U, bool)) -> i32 { unsafe { match u { (U { a: 1 }, true) => 1, (_, false) => 2 } } } //~ E0004
fn f7(s: &str) -> i32 { match s { "a" => 1, "b" => 2 } } //~ E0004
fn main() {}
//# silent2-covered
// rf: bodies
#![allow(warnings)]
use std::sync::atomic::Ordering; use std::io::ErrorKind;
#[derive(Clone, Copy)] union U { a: u8, b: i8 } #[derive(PartialEq, Eq)] struct P(u8, u8); const Z: P = P(1, 2);
fn g1(u: U) -> i32 { unsafe { match u { U { a: 1 } => 1, U { b } => b as i32 } } } fn g2(u: U) -> u8 { unsafe { let U { a } = u; a } }
fn g3(o: Ordering) -> i32 { match o { Ordering::Relaxed => 1, Ordering::SeqCst => 2, _ => 3 } } fn g4(k: ErrorKind) -> i32 { match k { ErrorKind::NotFound => 1, k if k == ErrorKind::Other => 2, _ => 3 } }
fn g5(x: f64) -> i32 { match x { 0.0..=1.0 => 1, 2.0 => 2, _ => 3 } } fn g6(p: P) -> i32 { match p { Z => 1, P(a, _) => a as i32 } }
fn g7(u: (U, bool)) -> i32 { unsafe { match u { (U { a: 1 }, true) => 1, (_, false) => 2, (U { b }, true) => b as i32 } } } fn g8(o: Option<ErrorKind>) -> i32 { match o { Some(ErrorKind::NotFound) => 1, Some(_) => 2, None => 3 } } fn g9(v: &[f64]) -> i32 { match v { [0.0..=1.0, ..] => 1, [] => 2, [_, ..] => 3 } }
fn main() {}
//# silent2-types
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::collections::*; use std::rc::Rc; use std::sync::Arc; struct P(i32); struct Q { a: i32, b: String } enum E { A(i32), B { x: u8 }, C } trait T { type O; fn m(&self) -> Self::O; } impl T for i32 { type O = u8; fn m(&self) -> u8 { 1 } }
fn a01(s: String) -> Vec<u8> { s } //~ E0308
fn a02(p: P) -> String { p } //~ E0308
fn a03(s: String) -> P { s } //~ E0308
fn a04() -> i32 { || 1 } //~ E0308
fn a05() -> i32 { a04 } //~ E0308
fn a06(x: Option<i32>) -> Result<i32, i32> { x } //~ E0308
fn a07(r: Rc<i32>) -> Arc<i32> { r } //~ E0308
fn a08(x: i32) -> u16 { x.m() } //~ E0308
fn a09() -> std::ops::Range<i32> { std::ops::Range { start: 1, end: "a" } } //~ E0308
fn a10(e: E) -> i32 { match e { E::A(x, y) => 1, _ => 2 } } //~ E0023
fn a11(e: E) -> i32 { match e { E::B { y } => 1, _ => 2 } } //~ E0026
fn a12(e: E) -> i32 { match e { Some(x) => 1, _ => 2 } } //~ E0308
fn a13(o: Option<i32>) -> i32 { match o { Some(x, y) => 1, _ => 2 } } //~ E0023
fn a14(o: Option<i32>) -> i32 { match o { Ok(x) => 1, _ => 2 } } //~ E0308
fn a15(t: (i32, i32)) -> i32 { let (a, b, c) = t; a } //~ E0308
fn a17(p: P) -> i32 { p as i32 } //~ E0605
fn a18(o: Option<i32>) -> i32 { o as i32 } //~ E0605
fn a19(e: E) -> i32 { e as i32 } //~ E0605
fn a20(r: &i32) -> i32 { r as i32 } //~ E0606
fn a24() -> impl std::fmt::Display { P(1) } //~ E0277
fn a25(b: &dyn std::fmt::Debug) -> &dyn std::fmt::Display { b } //~ E0308
fn a26(x: &mut i32) -> &mut u8 { x } //~ E0308
fn a27(s: &String) -> &Vec<u8> { s } //~ E0308
fn a28(o: Option<P>) -> Option<Q> { o } //~ E0308
fn a29(f: fn(i32)) -> fn(u8) { f } //~ E0308
fn a30() -> Q { Q { a: 1, b: "x" } } //~ E0308
fn a31(c: bool) -> i32 { if c { 1 } else { "a".len() } } //~ E0308
fn a32(v: Vec<i32>) -> i32 { for (a, b) in v { } 1 } //~ E0308
fn a33(x: i32) -> i32 { match x { "a" => 1, _ => 2 } } //~ E0308
fn a34(o: Option<i32>) -> i32 { if let Some("a") = o { 1 } else { 2 } } //~ E0308
fn a35(s: String) -> i32 { match s { "a" => 1, _ => 2 } } //~ E0308
fn a36() -> String { let x: String = Default::default(); let y: Vec<i32> = x; String::new() } //~ E0308
fn a37(a: BTreeMap<i32, i32>) -> HashMap<i32, i32> { a } //~ E0308
fn a38<A, B>(a: A) -> B { a } //~ E0308
fn a40(x: i32) -> bool { !x == 1u8 } //~ E0308
struct N<const K: usize, U: ?Sized>([u8; K], U); fn a41(b: Box<N<2, i32>>) -> Box<N<3, i32>> { b } //~ E0308
fn main() {}
//# silent2-types-right
// rf: bodies
#![allow(warnings)]
use std::collections::*; use std::rc::Rc; use std::sync::Arc; use std::fmt::{Debug, Display}; use std::cmp::Ordering; use std::borrow::Cow; use std::io; use std::path::{Path, PathBuf};
struct P(i32); enum E { A(i32), B { x: u8 }, C } #[derive(Clone, Copy)] enum K { X, Y = 5 } trait T { type O; fn m(&self) -> Self::O; } impl T for i32 { type O = u8; fn m(&self) -> u8 { 1 } }
fn b01(s: String) -> Vec<u8> { s.into_bytes() } fn b02(p: P) -> String { p.0.to_string() } fn b03() -> fn(i32) -> i32 { |x| x + 1 } fn b04() -> fn() -> fn(i32) -> i32 { b03 } fn b05(x: Option<i32>) -> Result<i32, ()> { x.ok_or(()) }
fn b06(k: K) -> i32 { k as i32 } fn b07(o: Ordering) -> i32 { o as i32 } fn b09(r: &i32) -> *const i32 { r as *const i32 } fn b10(r: &i32) -> usize { r as *const i32 as usize } fn b11(k: K) -> u8 { K::Y as u8 }
fn b12() -> std::ops::Range<i64> { std::ops::Range { start: 1, end: 2 } } fn b13(t: (i32, u8, bool)) -> i32 { let (a, ..) = t; let (.., z) = t; let (x, _, c) = t; if c { a } else { x } } fn b14(t: &(i32, String)) -> &str { let (a, s) = t; s }
fn b15(o: Option<&str>) -> i32 { match o { Some("a") => 1, Some(x) => 2, None => 3 } } fn b16(o: &Option<(i32, char)>) -> i32 { match o { Some((1, 'a')) => 1, Some((2..=3, _)) => 2, _ => 3 } } fn b17(v: &[u8]) -> i32 { match v { b"ab" => 1, [b'x', ..] => 2, _ => 3 } }
fn b18(c: Cow<'static, str>) -> Cow<'static, str> { match c { Cow::Borrowed("a") => "b".into(), Cow::Borrowed(x) => Cow::Owned(x.to_owned()), c => c } } fn b19(e: Result<u8, io::Error>) -> io::Result<u8> { match e { Ok(0) => Err(io::ErrorKind::Other.into()), x => x } }
fn b20() -> impl Fn(i32) -> i32 { |x| x + 1 } fn b21(k: i32) -> impl FnMut(&str) -> usize + 'static { let mut n = 0; move |s| { n += 1; s.len() + n } } fn b22(v: &[i32]) -> impl Iterator<Item = i32> + '_ { v.iter().map(|x| x * 2).filter(|x| *x > 1) } fn b23() -> impl Display + Debug + Clone { "a" } fn b24() -> Option<impl Debug> { Some(P(1).0) }
fn b25<A: Clone + Debug>(a: &A) -> impl Debug + use<A> { a.clone() } fn b26<A: T<O = u8>>(a: A) -> A::O { a.m() } fn b27<A: T>(a: A) -> A::O { a.m() } fn b28(p: &Path) -> impl AsRef<Path> + Send { p.join("x") } fn b29() -> impl IntoIterator<Item = (String, i32)> { HashMap::from([("a".to_string(), 1)]) }
fn b30(c: bool) -> Box<dyn Fn() -> i32> { if c { Box::new(|| 1) } else { let k = 2; Box::new(move || k) } } fn b31(e: Box<dyn std::error::Error + Send + Sync>) -> Box<dyn std::error::Error> { e } fn b32() -> Result<(), Box<dyn std::error::Error>> { "1".parse::<i32>()?; Err("x")? }
trait Up: Debug {} impl Up for i32 {} fn b33(u: &dyn Up) -> &dyn Debug { u } fn b34(u: Box<dyn Up + Send>) -> Box<dyn Up> { u } fn b35(m: &BTreeMap<String, Vec<i32>>) -> Vec<(&String, usize)> { m.iter().map(|(k, v)| (k, v.len())).collect() }
fn b36(r: Rc<str>) -> Rc<[u8]> { r.into() } fn b37(x: u8) -> i32 { const N: u8 = 3; match x { N => 1, u8::MAX => 2, _ => 3 } } fn b38(e: &E) -> i32 { match *e { E::A(1) => 1, E::A(ref x) => *x, E::B { x: 2 } => 2, E::B { .. } => 3, E::C => 4 } } fn b39(s: &String) -> i32 { match s.as_str() { "a" | "b" => 1, _ => 2 } }
fn b40() -> [Box<dyn Fn(i32) -> i32>; 2] { [Box::new(|x| x), Box::new(|x| x + 1)] } fn b41(v: Vec<(i32, String)>) -> i32 { let mut n = 0; for (i, (a, s)) in v.iter().enumerate() { n += *a + i as i32; } n } fn b44() -> impl T<O = u8> { 5 }
type Cb = Box<dyn FnMut(&P) -> bool>; fn b45() -> Cb { Box::new(|p| p.0 > 0) } fn b46(a: [i32; 3]) -> i32 { let [x, .., y] = a; let [p, q @ ..] = a; x + q[0] } fn b47(o: Option<Option<i32>>) -> i32 { if let Some(Some(n @ 1..=5)) = o { n } else { 0 } } fn b48(a: Arc<i32>) -> Arc<dyn Debug> { a }
fn main() {}
//# silent2-impl-right
// rf: bodies
#![allow(warnings)]
use std::fmt::{Debug, Display}; use std::ops::{Add, AddAssign, Deref, Index};
trait Df<A = Self, B = Option<A>> { type O; const K: usize = 1; fn g(&self) -> usize { 1 } } impl Df for i32 { type O = u8; } impl Df<u8> for i64 { type O = i64; } trait Co { const K: usize; type T; } impl Co for u8 { const K: usize = 2; type T = [u8; 2]; }
fn a1() -> impl Df { 1i32 } fn a2() -> impl Df<u8, O = i64> { 1i64 } fn a3() -> impl Co<T = [u8; 2]> + Copy { 1u8 } fn a4() -> impl Co<T = impl Debug + Clone> { 1u8 } fn a5<'a>(x: &'a str) -> impl Deref<Target = str> + 'a { x } fn a6(v: Vec<u8>) -> impl Index<usize, Output = u8> { v }
fn b1() -> impl for<'a> Fn(&'a str) -> &'a str { |s| s } fn b2() -> impl for<'a, 'b> Fn(&'a u8, &'b u8) -> bool + Copy { |a, b| a == b } fn b3() -> impl Fn(i32) -> Option<i32> + 'static + Send { Some } fn b4(k: String) -> impl FnOnce() -> String { move || k } fn b5<F: Fn(i32) -> i32>(f: F) -> impl Fn(i32) -> i32 { move |x| f(f(x)) }
fn c1(x: impl PartialEq + Copy) -> impl PartialEq + Copy { x } fn c2(x: impl Df) -> impl Df { 2i32 } fn c3<T: ?Sized + Debug>(x: &T) -> impl Debug + '_ { x } fn c4(i: impl Iterator<Item = impl Display>) -> impl Iterator<Item = String> { i.map(|x| x.to_string()) } fn c5<T>(b: Box<T>) -> impl AsRef<T> + Deref<Target = T> where T: ?Sized { b }
fn d1() -> impl Iterator<Item = (impl Display, Vec<impl Debug>)> { vec![(1, vec!["a"])].into_iter() } fn d2() -> Result<impl Iterator<Item = impl Into<String>>, impl Debug> { if true { Ok(["a"].into_iter()) } else { Err(1) } } fn d3() -> impl IntoIterator<Item = impl IntoIterator<Item = impl Display>> { vec![vec![1]] } fn d4() -> Box<impl Fn(i32) -> i32> { Box::new(|x| x) }
fn e1() -> impl Add<i32, Output = impl PartialEq<i32>> { 1i32 } fn e2() -> impl Add + Copy { 1u8 } fn e3<const N: usize>() -> impl AsRef<[u8]> + IntoIterator<Item = u8, IntoIter = std::array::IntoIter<u8, N>> { [0u8; N] } struct W<T = i32>(T); impl<T> W<T> { fn m(self) -> impl Into<Option<T>> { self.0 } }
// the twelve a51b found refused
mod r0 { use std::fmt::{Debug, Display}; fn f() -> impl PartialEq<i32> { 3 } fn g() -> impl DoubleEndedIterator<Item = u8> + ExactSizeIterator { vec![1u8].into_iter() } type I = i32; fn h() -> impl Iterator<Item = I> { 0..3 } fn k() -> impl std::ops::Add<Output = i64> { 2i64 } }
mod r1 { use std::fmt::{Debug, Display}; fn f() -> impl Iterator<Item = impl Display> { vec![1, 2].into_iter() } fn g() -> Vec<impl Debug> { vec![1u8] } fn h() -> (impl Debug, impl Clone) { (1, "a") } }
mod r2 { use std::fmt::{Debug, Display}; fn k() -> impl std::ops::Add<Output = i64> { 2i64 } }
mod r3 { use std::fmt::{Debug, Display}; fn f() -> impl PartialEq { 3 } }
mod r4 { use std::fmt::{Debug, Display}; fn f() -> impl PartialOrd + Copy { 1.5f64 } }
mod r5 { use std::fmt::{Debug, Display}; fn f() -> impl Iterator<Item = impl Display> { vec![1].into_iter() } }
mod r6 { use std::fmt::{Debug, Display}; fn f() -> impl IntoIterator<Item = impl Into<String>> { vec!["a"] } }
mod r7 { use std::fmt::{Debug, Display}; fn f() -> impl Iterator<Item = (impl Debug, i32)> { vec![("a", 1)].into_iter() } }
mod r8 { use std::fmt::{Debug, Display}; trait Tr<R = Self> { fn t(&self, r: R) {} } impl Tr for u8 {} fn f() -> impl Tr { 1u8 } }
mod r9 { use std::fmt::{Debug, Display}; fn f() -> impl std::ops::AddAssign { 1u32 } }
mod r10 { use std::fmt::{Debug, Display}; fn f() -> impl Iterator<Item = impl Iterator<Item = u8>> { vec![vec![1u8].into_iter()].into_iter() } }
mod r11 { use std::fmt::{Debug, Display}; fn f() -> impl std::ops::Add { 2i64 } fn g() -> impl std::ops::Mul<i32, Output = i32> { 2i32 } }
fn main() {}
//# silent2-impl-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt::{Debug, Display}; struct P; trait Df<A = Self> {} impl Df<u8> for i32 {}
fn x1() -> impl Iterator<Item = impl Display> { vec![P].into_iter() } //~ E0277
fn x2() -> impl Df { 1i32 } //~ E0277
fn x3() -> impl std::ops::Add<Output = u8> { 2i64 } //~ E0271
fn x4() -> Option<impl Debug> { Some(P) } //~ E0277
fn x5() -> impl PartialEq { P } //~ E0277
fn x6() -> impl Fn() -> impl Display { || 1 } //~ E0562
fn x7() -> impl IntoIterator<Item = impl IntoIterator<Item = impl Display>> { vec![vec![P]] } //~ E0277
fn x8(b: &&[u8]) -> i32 { match b { b"ab" => 1, _ => 2 } } //~ E0308
fn x9(b: &&str) -> i32 { match b { "ab" => 1, _ => 2 } } //~ E0308
fn main() {}
//# silent2-breaks-refused
// rf: bodies
// rf: lines
fn a(x: i32) -> i32 { loop { break x } 0 } //~ E0308
fn b(x: i32) -> i32 { let y = x + (x as f64); y as i32 } //~ E0277
struct P; fn c(p: P) { p + 1; } //~ E0369
fn d(c: bool) -> i32 { loop { if c { break 1 } break "a" } } //~ E0308
fn e(c: bool) -> i32 { 'a: { if c { break 'a "x" } 1 } } //~ E0308
fn f(c: bool) -> i32 { loop { if c { break } break 1 } } //~ E0308
fn g(c: bool) -> i32 { let x: i32 = 'a: { if c { break 'a 1; } 2; }; x } //~ E0308
fn h(c: bool) -> i32 { 'a: { if c { break 'a 1; } let y = 2; } } //~ E0308
fn i(c: bool) { let x = 'a: { if c { break 'a 1; } let y = 2; }; } //~ E0308
fn j(c: bool) -> Box<dyn std::fmt::Debug> { 'a: { if c { break 'a Box::new(1); } 'b: { break 'b; } } } //~ E0308
fn main() {}
//# silent2-breaks-right
// rf: bodies
#![allow(warnings)]
use std::fmt::Debug;
fn a(c: bool, s: String) -> usize { let k = loop { if c { break "a"; } break s.as_str(); }; let j = 'a: { if c { break 'a k; } "b" }; j.len() } fn b(n: i32) { for i in 0..n { if i > 2 { break; } } while n > 0 { break; } loop { break; } 'x: loop { loop { break 'x; } } 'y: { if n > 1 { break 'y; } } }
fn c(n: i32) -> i32 { 'o: loop { let k = loop { if n > 1 { break 'o 7; } break 2u8; }; break k as i32; } } fn d(c: bool) -> Box<dyn Debug> { loop { if c { break Box::new(1); } break Box::new("a"); } } fn e(c: bool) -> Option<i32> { let r = loop { if c { break None; } break Some(1); }; r }
fn f(c: bool) -> i32 { let x: i32 = loop { if c { break panic!(); } if !c { return 1; } break loop { break 3; }; }; x } fn g(c: bool) -> fn(i32) -> i32 { fn p(x: i32) -> i32 { x } loop { if c { break p; } break |x| x + 1; } } fn h(v: &mut Vec<i32>) -> &mut i32 { loop { if v.len() > 1 { break &mut v[0]; } v.push(1); } }
fn i(x: Option<i32>) -> Option<i32> { let y = 'a: { let Some(z) = x else { break 'a 0; }; z }; Some(y) } fn j(x: Result<i32, ()>) -> Result<i32, ()> { let v = loop { break x?; }; Ok(v) }
fn k(c: bool) -> i32 { let x: i32 = 'a: { if c { break 'a 1; } return 2; }; x } fn l(c: bool) -> i32 { 'a: { if c { break 'a 1; } loop {} } } fn m(c: bool) { let x: () = 'a: { if c { break 'a; } let y = 2; }; 'b: { if c { break 'b (); } 2; } }
fn n(c: bool) -> i32 { 'a: { if c { break 'a 1; } else { return 2; } } } fn o(c: bool) -> Option<i32> { let x = 'a: { if c { break 'a None; } break 'a Some(1); }; x } fn p(c: bool) -> i32 { 'a: { match c { true => break 'a 1, false => panic!() }; } }
fn q(c: bool) -> i32 { 'a: { if c { break 'a 1; } drop::<i32>(return 2); } } fn r(c: bool) { let x = 'a: { if c { break 'a Default::default(); } 2; }; let y: () = x; } trait Tr {} struct Sa; impl Tr for Sa {} fn s() -> std::rc::Rc<std::cell::RefCell<dyn Tr>> { loop { break std::rc::Rc::new(std::cell::RefCell::new(Sa)); } }
fn main() {}
//# silent3-unsize-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{rc::Rc, sync::Arc, cell::RefCell, pin::Pin, fmt::{Debug, Display}}; struct W<T: ?Sized>(i32, T); trait Tr {} impl Tr for i32 {} trait As { type O; } impl As for i32 { type O = u8; } struct P;
fn a01(x: &[i32; 2]) { let y: &[u8] = x; } //~ E0308
fn a02(x: Box<[i32; 2]>) { let y: Box<[u8]> = x; } //~ E0308
fn a03(x: Rc<[i32; 2]>) { let y: Rc<[u8]> = x; } //~ E0308
fn a04(x: *const [i32; 2]) { let y: *const [u8] = x; } //~ E0308
fn a05(x: &[i32; 2]) { let y: *const [u8] = x; } //~ E0308
fn a06(x: &W<[i32; 2]>) { let y: &W<[u8]> = x; } //~ E0308
fn a07(x: Rc<RefCell<[i32; 2]>>) { let y: Rc<RefCell<[u8]>> = x; } //~ E0308
fn a08(x: Pin<Box<[i32; 2]>>) { let y: Pin<Box<[u8]>> = x; } //~ E0308
fn a09(x: &[i32; 2]) { let y: &mut [i32] = x; } //~ E0308
fn a10(x: &i32) { let y: &mut dyn Tr = x; } //~ E0308
fn a11(x: *const [i32; 2]) { let y: *mut [i32] = x; } //~ E0308
fn a12(x: *const i32) { let y: *mut dyn Tr = x; } //~ E0308
fn a13(x: &[i32; 2]) { let y: *mut [i32] = x; } //~ E0308
fn a14(x: Box<dyn Iterator<Item = i32>>) { let y: Box<dyn Iterator<Item = u8>> = x; } //~ E0308
fn a15(x: Box<i32>) { let y: Box<dyn As<O = i32>> = x; } //~ E0271
fn a16(x: &i32) { let y: &dyn As<O = i32> = x; } //~ E0271
fn a17(x: &[&str; 2]) { let y: &[String] = x; } //~ E0308
fn a18(x: &mut [i32; 2]) { let y: &mut [u8] = x; } //~ E0308
fn a19(x: &[[i32; 2]; 2]) { let y: &[[i32; 3]] = x; } //~ E0308
fn a20(x: &[[i32; 2]; 2]) { let y: &[&[i32]] = x; } //~ E0308
fn a21(x: &[i32; 2]) { fn g(x: &[u8]) {} g(x); } //~ E0308
fn a22(x: Box<[i32; 2]>) { fn g(x: Box<[u8]>) {} g(x); } //~ E0308
fn a23(x: Box<[i32; 2]>) -> Box<[u8]> { x } //~ E0308
fn a24(x: Box<[i32; 2]>) -> Box<[u8]> { return x; } //~ E0308
fn a25(x: Box<[i32; 2]>) { struct S { f: Box<[u8]> } let s = S { f: x }; } //~ E0308
fn a26(x: &[i32; 2]) { let mut y: &[u8] = &[1]; y = x; } //~ E0308
fn a27(x: &[i32; 2]) { let y = x as &[u8]; } //~ E0605
fn a28(x: Box<[i32; 2]>) { let y = x as Box<[u8]>; } //~ E0605
fn a29(x: Arc<P>) { let y: Arc<dyn Tr> = x; } //~ E0277
fn a30(x: Rc<RefCell<P>>) { let y: Rc<RefCell<dyn Tr>> = x; } //~ E0277
fn a31(x: Rc<i32>) { let y: Arc<dyn Tr> = x; } //~ E0308
fn a32(x: Option<&[i32; 2]>) { let y: Option<&[i32]> = x; } //~ E0308
fn a33(x: Vec<[i32; 2]>) { let y: Vec<&[i32]> = x; } //~ E0308
fn a34(c: bool, x: &[i32; 2], z: &[u8]) { let y = if c { z } else { x }; } //~ E0308
fn a35<const N: usize, T>(x: &[T; N]) { let y: &[u8] = x; } //~ E0308
fn a36(x: &[i32]) { let y: &[i32; 2] = x; } //~ E0308
fn a37(x: &str) { let y: &[u8] = x; } //~ E0308
fn a38(x: &[u8; 2]) { let y: &str = x; } //~ E0308
fn main() {}
//# silent3-unsize-right
// rf: bodies
#![allow(warnings)]
use std::{rc::Rc, sync::Arc, cell::RefCell, pin::Pin, fmt::{Debug, Display}, any::Any, error::Error, collections::HashMap}; struct W<T: ?Sized>(i32, T); trait Tr { fn t(&self) -> i32 { 1 } } impl Tr for i32 {} trait As { type O; fn o(&self) -> Self::O; } impl As for i32 { type O = u8; fn o(&self) -> u8 { 1 } } trait Up: As<O = u8> + Debug {} impl Up for i32 {} type Al = u8; const N2: usize = 2;
fn a01() { let y: Box<[u8]> = Box::new([1, 2]); let z: Rc<[u8]> = Rc::new([1, 2]); let w: Arc<[Option<u64>]> = Arc::new([None, Some(1)]); let v: &[u8] = &[1, 2]; let u: &mut [f32] = &mut [1.0]; let t: &[&str] = &["a"]; let s: &[_] = &[1u8]; }
fn a02(x: &mut [i32; 2]) { let y: &[i32] = x; let z: *const [i32] = y; let w: *mut [i32] = &mut [1]; } fn a03(x: &mut i32) -> &dyn Tr { x } fn a04(x: *mut [i32; 2]) { let y: *const [i32] = x; let z: *mut [i32] = x; }
fn a05<T: Clone, const N: usize>(x: [T; N]) -> Vec<T> { let b: Box<[T]> = Box::new(x); b.into_vec() } fn a06(x: &[Box<dyn Tr>; 1]) -> &[Box<dyn Tr>] { x } fn a07() -> [Box<dyn Tr>; 2] { [Box::new(1), Box::new(2)] } fn a08(x: &[[i32; N2]; 2]) -> &[[i32; 2]] { x }
fn a09(x: Box<dyn Iterator<Item = i32>>) -> Box<dyn Iterator<Item = i32>> { x } fn a10(v: Vec<u8>) -> Box<dyn Iterator<Item = Al>> { if v.len() > 1 { Box::new(v.into_iter()) } else { Box::new(std::iter::empty()) } } fn a11<'a>(v: &'a [i32]) -> Box<dyn Iterator<Item = (usize, &'a i32)> + 'a> { Box::new(v.iter().enumerate()) }
fn a12(x: Box<dyn Up>) -> Box<dyn As<O = u8>> { x } fn a13(x: &dyn Up) -> &dyn Debug { x } fn a14() -> Box<dyn As<O = u8>> { Box::new(1) } fn a15(x: Box<dyn Error + Send + Sync>) -> Box<dyn Error> { x } fn a16(x: Box<dyn Any + Send>) -> Box<dyn Any> { x } fn a17() -> Result<(), Box<dyn Error>> { Err("a")?; Err("b".into()) }
fn a18<I: Iterator<Item = T> + 'static, T: 'static>(i: I) -> Box<dyn Iterator<Item = T>> { Box::new(i) } fn a19<I: Iterator + 'static>(i: I) -> Box<dyn Iterator<Item = I::Item>> { Box::new(i.skip(1)) } fn a20(x: &W<[i32; 2]>) -> &W<[i32]> { x } fn a21() { let m: HashMap<&str, Box<dyn Fn(i32, i32) -> i32>> = HashMap::from([("a", Box::new(|a, b| a + b) as Box<dyn Fn(i32, i32) -> i32>)]); }
fn a22(x: &[u8; 2], c: bool) -> &[u8] { let e: &[u8] = &[]; let y = if c { &x[..] } else { x }; match c { true => x, _ => b"ab" } } fn a23() { let x: [&dyn Debug; 2] = [&1, &"a"]; let y = &x as &[&dyn Debug]; let z = Box::new([1, 2]) as Box<[i32]>; let w = Box::new(1) as Box<dyn Any>; } fn a24(x: &String) -> &str { x } fn a25(x: &Vec<u8>) -> &[u8] { x }
fn main() {}
//# silent3-arguments-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{fmt::{Debug, Display}, rc::Rc}; struct P; fn two(a: i32, b: i32) -> i32 { a } fn none() -> i32 { 1 } fn takes<F: Fn(i32) -> i32>(f: F) {} fn once(f: impl FnOnce(i32, i32)) {} struct Hf<F: Fn(i32)>(F); trait Cb: Fn(i32) -> i32 {} impl<F: Fn(i32) -> i32> Cb for F {}
fn b01() -> impl Fn(i32) -> i32 { |x, y| 1 } //~ E0593
fn b02() -> impl Fn(i32) -> i32 { || 1 } //~ E0593
fn b03() -> impl Fn() -> i32 { i32::abs } //~ E0593
fn b04() -> impl FnOnce(i32, i32) { drop::<i32> } //~ E0593
fn b05() -> Box<dyn Fn(i32) -> i32> { Box::new(|x, y| 1) } //~ E0593
fn b06() -> Box<dyn Fn(i32) -> i32> { Box::new(|| 1) } //~ E0593
fn b07() -> Box<dyn Fn(i32) -> i32> { Box::new(two) } //~ E0593
fn b08() { let f: &dyn Fn(i32) -> i32 = &|| 1; } //~ E0593
fn b09() { let f: &dyn Fn() -> i32 = &two; } //~ E0593
fn b10() { takes(|| 1); } //~ E0593
fn b11() { takes(|x, y| 1); } //~ E0593
fn b12() { takes(two); } //~ E0593
fn b13() { takes(none); } //~ E0593
fn b14() { once(|x| ()); } //~ E0593
fn b15() { let v: Vec<i32> = vec![1].into_iter().map(|a, b| 1).collect(); } //~ E0593
fn b16() { let v = vec![1].into_iter().fold(0, |a| a); } //~ E0593
fn b17() { let v: Vec<i32> = vec![1].into_iter().map(|| 1).collect(); } //~ E0593
fn b18() { let f = |x: i32| x; let g: Box<dyn Fn(i32, i32) -> i32> = Box::new(f); } //~ E0593
fn b19() { let h = Hf(|| ()); } //~ E0593
fn b20() { let f: fn(i32) -> i32 = || 1; } //~ E0593
fn b21() { let f: fn(i32) -> i32 = two; } //~ E0308
fn b22() { let p: fn(i32, i32) -> i32 = two; takes(p); } //~ E0593
fn b23() -> impl Fn(i32) -> i32 { |(a, b)| 1 } //~ E0308
fn b24() -> impl Fn((i32, i32)) -> i32 { |a, b| 1 } //~ E0593
fn b25() { vec![(1, 2)].into_iter().map(|a, b| a); } //~ E0593
fn b26() -> Rc<dyn Fn(i32)> { Rc::new(|| ()) } //~ E0593
fn b28() { std::thread::spawn(|x| ()); } //~ E0593
fn b29() { Some(1).map_or_else(|x: i32| 1, |x| x); } //~ E0593
fn b30() { let mut v = vec![1]; v.sort_by(|a| std::cmp::Ordering::Less); } //~ E0593
fn b31() { takes(|x: i64| 1); } //~ E0631
fn b32() { takes(|x: i32| "a"); } //~ E0308
fn b33() -> impl Fn(i32) -> i32 { |x: i64| 1 } //~ E0631
fn b34() -> impl Fn(i32) -> i32 { |x| "a" } //~ E0308
fn b35() { let f: fn(i32) -> i32 = |x| "a"; } //~ E0308
fn b36() { let f: fn(i32) -> i32 = |x: i64| 1; } //~ E0308
fn main() {}
//# silent3-functions-right
// rf: bodies
#![allow(warnings)]
use std::{fmt::{Debug, Display}, rc::Rc, collections::HashMap}; fn two(a: i32, b: i32) -> i32 { a } fn none() -> i32 { 1 } fn one(a: i32) -> i32 { a } fn tup(a: (i32, i32)) -> i32 { a.0 } fn takes<F: Fn(i32) -> i32>(f: F) -> i32 { f(1) } fn mt<F: FnMut()>(mut f: F) { f() } trait Cb: Fn(&str) -> usize {} impl<F: Fn(&str) -> usize> Cb for F {} struct Hf<F: Fn(i32)>(F); struct Op { f: Box<dyn Fn(i32) -> i32>, g: fn(i32, i32) -> i32, h: Option<fn()> }
extern "C" fn ce(x: i32) {} unsafe fn un(x: i32) {} fn pl(x: i32) {} unsafe extern "C" fn uc(x: i32) {} extern "C" fn cmp(a: *const u8, b: *const u8) -> i32 { 0 } unsafe extern "C" { fn atexit(f: extern "C" fn()) -> i32; fn qsort(b: *mut u8, n: usize, s: usize, f: extern "C" fn(*const u8, *const u8) -> i32); fn signal(s: i32, f: usize) -> usize; } extern "C" fn bye() {}
fn b01() -> impl Fn(i32) -> i32 { one } fn b02() -> impl Fn((i32, i32)) -> i32 { |(a, b)| a } fn b03() -> impl Fn((i32, i32)) -> i32 { tup } fn b04() { let v: Vec<i32> = vec![(1, 2)].into_iter().map(|(a, b)| a).collect(); let s: i32 = vec![1].iter().fold(0, |a, b| a + b); let o: Option<String> = Some("a").map(String::from); let l: Vec<usize> = vec!["a"].into_iter().map(str::len).collect(); let w: Vec<Option<i32>> = vec![1].into_iter().map(Some).collect(); }
fn b05() -> i32 { takes(one) + takes(|x| x) + takes(&|x| x) + takes(one as fn(i32) -> i32) + takes(Box::new(|x| x)) + takes(i32::abs) } fn b06(f: &dyn Fn(i32) -> i32) -> i32 { takes(f) + takes(&f) } fn b07(f: &mut dyn FnMut()) { mt(f); mt(|| ()) } fn b08() -> Box<dyn Cb> { Box::new(|s: &str| s.len()) } fn b09() -> impl Cb { str::len }
fn b10() -> Op { Op { f: Box::new(move |x| x), g: |a, b| a, h: Some(|| ()) } } fn b11() { let h = Hf(|x| ()); let mut v = vec![2, 1]; v.sort_by(|a, b| a.cmp(b)); v.sort_by_key(|a| *a); v.retain(|x| *x > 1); std::thread::spawn(|| ()).join().unwrap(); let m = HashMap::from([(1, 2)]); m.iter().map(|(k, v)| k + v).sum::<i32>(); let z = Some(1).map_or_else(|| 1, |x| x); let r: Result<i32, String> = Ok(1).or_else(|e: i32| Err(e.to_string())); }
fn d01() { let a: fn(i32) = pl; let b: unsafe fn(i32) = pl; let c: unsafe fn(i32) = un; let d: extern "C" fn(i32) = ce; let e: unsafe extern "C" fn(i32) = ce; let f: unsafe extern "C" fn(i32) = uc; let g: unsafe fn(i32) = |x| (); let h: fn(_) = pl; let i: fn(i32) -> _ = one; let j: fn(_, _) -> _ = two; }
fn d02(p: fn(i32), q: extern "C" fn(i32)) { let a: unsafe fn(i32) = p; let b: unsafe extern "C" fn(i32) = q; let c = p as unsafe fn(i32); let d = pl as unsafe fn(i32); let e = p as usize; let h: fn(_) = p; } fn d03(c: bool) -> fn(i32) -> i32 { fn t(x: i32) -> i32 { x } if c { one } else { t } } fn d04(c: bool) { fn t(x: i32) -> i32 { x } let f = match c { true => one, _ => t }; f(1); let a = [one, t]; let v: Vec<fn(i32) -> i32> = vec![one, t, |x| x]; }
fn d05() { unsafe { atexit(bye); qsort(std::ptr::null_mut(), 0, 1, cmp); signal(2, 0); } } fn d06<T>(f: fn(&T) -> usize, t: T) -> usize { f(&t) } fn d07() -> usize { d06(String::len, String::new()) + d06(|x: &i32| 1, 1) } fn d08(o: Option<extern "C" fn(i32)>) -> Option<extern "C" fn(i32)> { o.or(Some(ce)) } const T: [fn(i32, i32) -> i32; 2] = [two, |a, b| b]; static S: &[(&str, fn() -> i32)] = &[("a", none), ("b", || 2)]; fn d09(f: for<'a> fn(&'a str) -> &'a str) { let g: fn(&str) -> &str = f; g(str::trim("a")); d09(str::trim) }
fn main() {}
//# silent3-closures-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{fmt::{Debug, Display}, rc::Rc}; struct P; #[derive(Clone)] struct Nc; fn cp<T: Copy>(t: T) {} fn cl<T: Clone>(t: T) {} fn se<T: Send>(t: T) {} fn sy<T: Sync>(t: T) {} fn st<T: 'static>(t: T) {} extern "C" fn ce(x: i32) {} unsafe fn un(x: i32) {} fn pl(x: i32) {} unsafe extern "C" fn uc(x: i32) {}
fn c01(s: String) -> impl Fn() -> i32 + Copy { move || s.len() as i32 } //~ E0277
fn c02(s: P) -> impl Fn() -> i32 + Clone { move || { &s; 1 } } //~ E0277
fn c03(s: String) { cp(move || s.len()); } //~ E0277
fn c04(s: &mut i32) { cl(|| *s += 1); } //~ E0277
fn c05(s: Rc<i32>) { se(move || *s); } //~ E0277
fn c06(s: std::cell::Cell<i32>) { sy(move || s.get()); } //~ E0277
fn c07(s: String) { let f = move || s.len(); let g = f; f(); } //~ E0382
fn c08(s: Rc<i32>) -> Box<dyn Fn() -> i32 + Send> { Box::new(move || *s) } //~ E0277
fn c09(s: Rc<i32>) { std::thread::spawn(move || *s); } //~ E0277
fn c10(s: &mut i32) { cp(move || *s); } //~ E0277
struct U; impl T1 for U {
    fn n(&self) -> impl Iterator<Item = impl Display> { vec![P].into_iter() } //~ E0277
    fn m(&self) -> impl Display { P } } //~ E0277
struct V; impl V { fn vn(&self) -> impl Iterator<Item = impl Display> { vec![P].into_iter() } } //~ E0277
struct X; impl T1 for X { fn n(&self) -> impl Iterator<Item = i32> { vec![1].into_iter() }
    fn m(&self) -> impl Display { 1 } }
fn d01() { let f: fn(i32) = ce; } //~ E0308
fn d02() { let f: fn(i32) = un; } //~ E0308
fn d03() { let f: extern "C" fn(i32) = pl; } //~ E0308
fn d04() { let f: unsafe fn(i32) = ce; } //~ E0308
fn d05(p: fn(i32)) { let f: extern "C" fn(i32) = p; } //~ E0308
fn d06(p: fn(i32)) { let f: unsafe extern "C" fn(i32) = p; } //~ E0308
fn d07(p: unsafe fn(i32)) { let f: fn(i32) = p; } //~ E0308
fn d08() { let f: extern "C" fn(i32) = |x| (); } //~ E0308
fn d09() { let f: unsafe extern "C" fn(i32) = pl; } //~ E0308
fn d10(p: extern "C" fn(i32)) { let f: fn(i32) = p; } //~ E0308
fn d11(c: bool) { let f = if c { pl as fn(i32) } else { un }; } //~ E0308
fn d12() { fn g(f: fn(i32)) {} g(un); } //~ E0308
fn d13() { let f = pl as extern "C" fn(i32); } //~ E0605
fn d14() { let f = un as fn(i32); } //~ E0605
fn d15() { fn g(f: impl Fn(i32)) {} g(un); } //~ E0277
fn d16() { fn g(f: impl Fn(i32)) {} g(uc); } //~ E0277
fn d17(p: unsafe fn(i32)) -> Box<dyn Fn(i32)> { Box::new(p) } //~ E0277
fn d18(p: Option<fn(i32)>) { let f: Option<extern "C" fn(i32)> = p; } //~ E0308
fn d19(p: unsafe fn(i32)) { p(1); } //~ E0133
trait T1 { fn n(&self) -> impl Iterator<Item = impl Display>; fn m(&self) -> impl Display; fn d(&self) -> impl Display { P } } //~ E0277
fn e01() { fn g(f: impl Fn()) {} let mut n = 0; let f = || n += 1; g(f); } //~ E0525
fn e02(s: String) { fn g(f: impl FnMut()) {} let f = move || drop(s); g(f); } //~ E0525
fn e03(s: String) -> [impl Fn() -> usize; 2] { let f = move || s.len(); [f; 2] } //~ E0277
fn e04(s: String) { let f = move || s.len(); cp((1, f)); } //~ E0277
fn e05(s: String) { let f = move || s.len(); cp(Some(f)); } //~ E0277
fn e06(s: Rc<i32>) { let f = move || *s; se(vec![f]); } //~ E0277
fn e07(s: String) { let f = move || s.len(); let g = move || f(); cp(g); } //~ E0277
fn e08<T: Fn()>(s: T) { cp(move || s()); } //~ E0277
fn e09(s: String) { fn g(f: &dyn Fn()) {} let mut n = 0; let f = || n += 1; g(&f); } //~ E0525
fn main() {}
//# silent3-closures-right
// rf: bodies
#![allow(warnings)]
use std::{rc::Rc, sync::{Arc, Mutex, mpsc}, cell::Cell, thread, collections::HashMap}; fn cp<T: Copy>(t: T) {} fn cl<T: Clone>(t: T) {} fn se<T: Send>(t: T) {} fn sy<T: Sync>(t: T) {} fn fk(f: impl Fn()) {} fn mk(f: impl FnMut()) {} fn ok(f: impl FnOnce()) {} struct S { a: String, n: i32, r: Rc<i32> } #[derive(Clone, Copy)] struct C(i32); #[derive(Clone)] struct Wr<F>(F); struct Ptr(*mut i32); unsafe impl Send for Ptr {}
fn a01(s: S) { cp(move || s.n + 1); cp(|| s.n); se(move || s.a); } fn a02(s: S) { se(|| s.n); let n = &s.n; cp(move || *n); } fn a03(s: String) { cp(|| s.len()); cl(|| s.len()); cl(move || s.len()); let f = move || 1; cp(f); f(); f(); } fn a04(c: C) -> impl Fn() -> i32 + Copy { move || c.0 }
fn a05(s: String) -> impl Fn() -> usize + Clone { move || s.len() } fn a06(s: Arc<Mutex<i32>>) { let t = s.clone(); thread::spawn(move || { *t.lock().unwrap() += 1; }).join().unwrap(); let v: Vec<_> = (0..2).map(|i| { let s = Arc::clone(&s); thread::spawn(move || *s.lock().unwrap() + i) }).collect(); for h in v { h.join().unwrap(); } }
fn a07() -> i32 { let (tx, rx) = mpsc::channel(); let h = thread::spawn(move || { for i in 0..3 { tx.send(i).unwrap(); } }); h.join().unwrap(); rx.iter().sum() } fn a08(v: &mut Vec<i32>) { thread::scope(|s| { s.spawn(|| v.push(1)); }); let mut n = 0; mk(|| n += 1); let mut g = || n += 1; g(); mk(&mut g); mk(g); }
fn a09(s: String) { let f = move || drop(s); ok(f); } fn a10(s: String) { let f = || s.len(); let g = move || { f(); }; cp(&g); fk(&g); fk(g); } fn a11(s: Rc<i32>) -> Box<dyn Fn() -> i32> { Box::new(move || *s) } fn a12(s: Arc<i32>) -> Box<dyn Fn() -> i32 + Send + Sync> { Box::new(move || *s) } fn a13(s: Arc<str>) -> Arc<dyn Fn(&str) -> bool + Send + Sync + 'static> { Arc::new(move |x| x == &*s) }
fn a14<T: Send + 'static>(t: T) { thread::spawn(move || { let t = t; }); } fn a15<F: Fn() + Send + Clone + 'static>(f: F) { let g = f.clone(); thread::spawn(move || g()); thread::spawn(move || f()); } fn a16(p: Ptr) { se(move || { let p = p; }); se(move || 1); } fn a17(n: Cell<i32>) { se(move || n.set(1)); } fn a18(x: i32) { let w = Wr(move |y: i32| x + y); let v = w.clone(); let u = [move || x; 3]; u.iter().map(|f| f()).sum::<i32>(); }
fn a19(v: Vec<i32>) -> impl Iterator<Item = i32> + Clone { let k = 2; v.into_iter().map(move |x| x * k).filter(|x| *x > 1) } fn a20<'a>(v: &'a [i32], k: &'a i32) -> impl Iterator<Item = &'a i32> + Clone + 'a { v.iter().filter(move |x| *x > k) } fn a21(m: HashMap<String, i32>) { se(move || m.len()); sy(|| 1); } fn a22(s: &str) { cp(move || s.len()); se(move |x: i32| s.len()); }
fn a23(mut f: impl FnMut() -> i32) -> i32 { fn g(f: &mut dyn FnMut() -> i32) -> i32 { f() } let mut n = 0; let mut h = || { n += f(); n }; g(&mut h) + g(&mut || 1) } fn a24() { static X: i32 = 1; const Y: i32 = 2; se(|| X + Y); cp(move || X); fn r(f: &(dyn Fn() + Sync)) {} r(&|| ()); let c = std::sync::OnceLock::new(); c.get_or_init(|| 1); let q = std::panic::catch_unwind(|| 1); }
fn main() {}
//# silent3-outputs-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt::{Debug, Display}; struct P; struct V; struct U; struct X;
impl T3 for P { fn o1() -> P { P } fn o2() -> impl Debug { 1 } //~ E0277
    fn o3(&self) -> Vec<P> { vec![] } //~ E0277
    fn o4(&self) -> std::vec::IntoIter<P> { vec![].into_iter() } //~ E0277
    fn o5(&self) -> std::vec::IntoIter<u8> { vec![].into_iter() } //~ E0271
    fn o6<T>(t: T) -> T { t } //~ E0277
    fn o7(&self) -> Option<P> { None } //~ E0277
    fn o8() -> impl Debug { 1 } } //~ E0277
trait T3 { fn o1() -> impl Display; fn o2() -> impl Debug; fn o3(&self) -> impl Debug; fn o4(&self) -> impl Iterator<Item = impl Debug>; fn o5(&self) -> impl Iterator<Item = i32>; fn o6<T>(t: T) -> impl Clone; fn o7(&self) -> Option<impl Debug>; fn o8() -> impl Display; }
fn main() {}
//# silent3-outputs-right
// rf: bodies
#![allow(warnings)]
use std::{fmt::{Debug, Display}, future::Future}; fn o(f: impl FnOnce()) {} struct V;
trait T1 { fn n(&self) -> impl Iterator<Item = impl Display>; fn m<T: Debug>(&self, t: T) -> impl Debug + use<Self, T>; fn d(&self) -> impl Display { 1 } fn e<'a>(&'a self, x: &'a str) -> impl Iterator<Item = &'a str> + 'a; } trait T2<A> { type B; fn p(a: A) -> impl Into<A>; fn q(&self) -> Option<impl PartialEq<Self::B>>; fn r(self) -> impl T2<A, B = Self::B> where Self: Sized; }
impl T1 for V { fn n(&self) -> impl Iterator<Item = impl Display> { vec![1].into_iter() } fn m<U: Debug>(&self, t: U) -> impl Debug + use<U> { t } fn d(&self) -> String { String::new() } fn e<'b>(&'b self, x: &'b str) -> impl Iterator<Item = &'b str> + 'b { x.split(' ') } }
impl T1 for u8 { fn n(&self) -> std::vec::IntoIter<i32> { vec![1].into_iter() } fn m<U: Debug>(&self, t: U) -> impl Debug + Clone + use<U> { 1 } fn e<'b>(&'b self, x: &'b str) -> std::vec::IntoIter<&'b str> { vec![x].into_iter() } }
fn main() {}
impl T2<i32> for V { type B = u8; fn p(a: i32) -> i32 { a } fn q(&self) -> Option<u8> { None } fn r(self) -> V { self } } impl<X: Clone + PartialEq> T2<X> for Vec<X> { type B = X; fn p(a: X) -> X { a } fn q(&self) -> Option<impl PartialEq<X>> { self.first().cloned() } fn r(self) -> Self { self } }
fn b1(v: &mut Vec<i32>) { o(|| { o(|| v.push(1)); }); std::thread::scope(|s| { s.spawn(|| v.push(1)); }); }
//# silent4-objects-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt::{Debug, Display}; use std::rc::{Rc, Weak}; use std::sync::{Arc, Mutex}; use std::any::Any; use std::cell::{Cell, RefCell}; use std::pin::Pin; use std::error::Error;
trait T { fn t(&self) -> i32 { 1 } } trait S: T + Send {} trait S2: S + Sync {} trait Q: T {} trait G<A>: Send {} trait U: T where Self: Send {}
struct W<X: ?Sized> { a: u8, t: X } fn se<X: Send + ?Sized>(x: &X) {} fn sy<X: Sync + ?Sized>(x: &X) {}
fn a1(x: Box<dyn Debug>) -> Box<dyn Debug + Send> { x } //~ E0308
fn a2(x: &dyn T) -> &(dyn T + Send) { x } //~ E0308
fn a3(x: &mut dyn T) -> &mut (dyn T + Sync) { x } //~ E0308
fn a4(x: Rc<dyn T>) -> Rc<dyn T + Send> { x } //~ E0308
fn a5(x: Arc<dyn T + Send>) -> Arc<dyn T + Send + Sync> { x } //~ E0308
fn a6(x: *const dyn T) -> *const (dyn T + Send) { x } //~ E0308
fn a7(x: *mut dyn T) -> *mut (dyn T + Send) { x } //~ E0308
fn a8(x: *const dyn T) -> *const (dyn T + Send) { x as *const (dyn T + Send) } //~ E0804
fn a9(x: Pin<Box<dyn T>>) -> Pin<Box<dyn T + Send>> { x } //~ E0308
fn b1(x: Box<dyn Q>) -> Box<dyn T + Send> { x } //~ E0308
fn b2(x: Box<dyn T + Sync>) -> Box<dyn T + Send> { x } //~ E0308
fn b3(x: Box<dyn T>) -> Box<dyn Send> { x } //~ E0308
fn b4(x: Box<dyn Send>) -> Box<dyn Sync> { x } //~ E0308
fn b5(x: Box<Box<dyn T>>) -> Box<Box<dyn T + Send>> { x } //~ E0308
fn b6(x: Box<Box<dyn T + Send>>) -> Box<Box<dyn T>> { x } //~ E0308
fn b7(x: Vec<Box<dyn T + Send>>) -> Vec<Box<dyn T>> { x } //~ E0308
fn b8(x: &W<dyn T>) -> &W<dyn T + Send> { x } //~ E0308
fn b9(x: Rc<RefCell<dyn T>>) -> Rc<RefCell<dyn T + Send>> { x } //~ E0308
fn c1(x: Box<dyn Fn()>) -> Box<dyn Fn() + Send> { x } //~ E0308
fn c3(x: Box<dyn Any>) { let y: Box<dyn Any + Send> = x; } //~ E0308
fn c4(x: Option<Box<dyn T>>) -> Option<Box<dyn T + Send>> { x } //~ E0308
fn c5(x: Box<dyn T>) { fn g(x: Box<dyn T + Send>) {} g(x); } //~ E0308
fn c6(x: Box<dyn T>) { struct Z { b: Box<dyn T + Send> } let z = Z { b: x }; } //~ E0308
fn c7(x: Box<dyn T>, c: bool, y: Box<dyn T + Send>) -> Box<dyn T + Send> { if c { x } else { y } } //~ E0308
fn c8(x: fn(Box<dyn T>)) -> fn(Box<dyn T + Send>) { x } //~ E0308
fn c9(x: &Box<dyn T + Send>) -> &Box<dyn T> { x } //~ E0308
fn d1(x: &dyn T) { se(x); } //~ E0277
fn d2(x: &(dyn T + Sync)) { se(x); } //~ E0277
fn d3(x: &(dyn S)) { sy(x); } //~ E0277
fn d4(x: Box<dyn T>) { std::thread::spawn(move || x.t()); } //~ E0277
fn d5(x: Box<dyn Error>) -> Box<dyn Error + Send + Sync> { x } //~ E0308
fn d6(x: Box<dyn G<u8>>) -> Box<dyn G<u8> + Sync> { x } //~ E0308
fn d7(x: [Box<dyn T>; 1]) -> [Box<dyn T + Send>; 1] { x } //~ E0308
fn d8(x: &[Box<dyn T>]) -> &[Box<dyn T + Send>] { x } //~ E0308
fn d9(x: (u8, Rc<dyn T>)) -> (u8, Rc<dyn T + Send>) { x } //~ E0308
fn e1(x: Box<dyn Send>) -> Box<dyn T> { x } //~ E0308
fn e2(x: Box<dyn S>) -> Box<dyn S2> { x } //~ E0308
fn main() {}
//# silent4-objects-right
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt::{Debug, Display}; use std::rc::{Rc, Weak}; use std::sync::{Arc, Mutex}; use std::any::Any; use std::cell::{Cell, RefCell}; use std::pin::Pin; use std::error::Error;
trait T { fn t(&self) -> i32 { 1 } } trait S: T + Send {} trait S2: S + Sync {} trait Q: T {} trait G<A>: Send {} trait U: T where Self: Send {}
struct W<X: ?Sized> { a: u8, t: X } fn se<X: Send + ?Sized>(x: &X) {} fn sy<X: Sync + ?Sized>(x: &X) {}
fn a1(x: Box<dyn S>) -> Box<dyn S + Send> { x }
fn a2(x: Box<dyn S>) -> Box<dyn T + Send> { x }
fn a3(x: Box<dyn T + Send + Sync>) -> Box<dyn T + Sync> { x }
fn a4(x: Box<dyn S + Sync>) -> Box<dyn T + Send + Sync> { x }
fn a5(x: &(dyn Any + Send + Sync)) -> &(dyn Any + Send) { x }
fn a6(x: Box<dyn S>) -> Box<dyn Send> { x }
fn a7(x: Rc<dyn S2>) -> Rc<dyn S + Sync> { x } fn a8(x: Arc<dyn S2>) -> Arc<dyn T + Send + Sync> { x }
fn a9(x: *const (dyn T + Send)) -> *const dyn T { x } fn b1(x: *mut (dyn T + Send)) -> *mut dyn T { x as *mut dyn T }
fn b2(x: Box<dyn G<u8>>) -> Box<dyn G<u8> + Send> { x } fn b3(x: &mut dyn S2) -> &mut (dyn Send + Sync) { x }
fn b4(x: &dyn S) { se(x); } fn b5(x: &dyn S2) { se(x); sy(x); } fn b6(x: Box<dyn S>) { std::thread::spawn(move || x.t()); }
fn b7(x: Box<dyn Error + Send + Sync>) -> Box<dyn Error> { x } fn b8(e: std::fmt::Error) -> Result<(), Box<dyn Error + Send + Sync>> { Err("a")?; Err(Box::new(e)) }
fn b9(x: Box<dyn Send + T>) -> Box<dyn T + Send> { x } fn c1(x: Box<dyn T + Send + Send>) -> Box<dyn T + Send> { x }
fn c2(v: Vec<Box<dyn T + Send>>) -> Vec<Box<dyn T>> { v.into_iter().map(|b| b as Box<dyn T>).collect() }
fn c3(x: Pin<Box<dyn S>>) -> Pin<Box<dyn T + Send>> { x } fn c4(x: &W<dyn S>) -> &W<dyn T + Send> { x } fn c5(x: Rc<RefCell<dyn T + Send>>) -> Rc<RefCell<dyn T>> { x }
type Bs = Box<dyn Fn(u8) -> u8 + Send + 'static>; fn c6() -> Bs { Box::new(|x| x) } fn c7(b: Bs) -> Box<dyn Fn(u8) -> u8 + Send> { b } fn c8(b: Bs) -> Box<dyn Fn(u8) -> u8> { b }
fn c9(r: std::thread::Result<()>) -> Option<String> { match r { Err(e) => e.downcast_ref::<String>().cloned(), _ => None } } fn d1(x: Box<dyn Any + Send>) -> Result<Box<u8>, Box<dyn Any + Send>> { x.downcast::<u8>() }
fn d2(m: &Mutex<Vec<Box<dyn FnOnce() + Send>>>) { let f = m.lock().unwrap().pop(); if let Some(f) = f { f() } m.lock().unwrap().push(Box::new(|| ())); }
fn d3(x: Option<Box<dyn T + Send>>) -> Option<Box<dyn T>> { x.map(|x| x as _) } fn d4<'a>(x: &'a mut (dyn T + Send + 'a)) -> &'a mut (dyn T + 'a) { x }
fn d5(c: bool, x: Box<dyn S>) -> Box<dyn T + Send> { if c { x } else { struct Z; impl T for Z {} Box::new(Z) } } fn d6(x: Arc<dyn Any + Send + Sync>) -> Option<Arc<u8>> { x.downcast::<u8>().ok() }
fn d7(x: Box<dyn U>) { x.t(); }
fn main() {}
//# silent4-pointer-casts-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T { fn t(&self) -> i32 { 1 } } trait S: T + Send {} trait Q {} trait G<A> {} trait I { type O; }
struct W<X: ?Sized> { a: u8, t: X } struct Wi<X: ?Sized>(u8, X);
fn a1(x: *const dyn T) { let y = x as *const (dyn T + Send); } //~ E0804
fn a2(x: *const u8) { let y = x as *const [u8]; } //~ E0607
fn a3(x: *const u8) { let y = x as *const dyn T; } //~ E0277
fn a5(x: *const dyn T) { let y = x as *const [u8]; } //~ E0606
fn a6(x: *const dyn T) { let y = x as *const dyn Q; } //~ E0606
fn a7(x: *const dyn G<u8>) { let y = x as *const dyn G<i8>; } //~ E0606
fn a8(x: *const W<dyn T>) { let y = x as *const W<dyn T + Send>; } //~ E0804
fn a9(x: *const dyn Send) { let y = x as *const dyn T; } //~ E0606
fn b1(x: *const dyn I<O = u8>) { let y = x as *const dyn I<O = i8>; } //~ E0606
fn b2(x: *mut dyn T) { let y = x as *mut W<dyn Q>; } //~ E0606
fn b3(x: *mut u8) { let y = x as *mut str; } //~ E0607
fn b4(x: usize) { let y = x as *const [u8]; } //~ E0606
fn b5(x: *const [u8]) { let y = x as usize; } //~ E0606
fn b6(x: *mut (dyn T + Sync)) { let y = x as *mut (dyn T + Send); } //~ E0804
fn main() {}
//# silent4-pointer-casts-right
// rf: bodies
// rf: lines
#![allow(warnings)]
trait T { fn t(&self) -> i32 { 1 } } trait S: T + Send {} trait Q {} trait G<A> {} trait U: T where Self: Send {}
struct W<X: ?Sized> { a: u8, t: X } struct Wi<X: ?Sized>(u8, X);
fn a1(x: *const (dyn T + Send)) { let y = x as *const dyn T; let z = x as *const u8; let w = x as *mut (dyn T + Send); let u = x as *const () as usize; }
fn a2(x: *const [u8]) { let y = x as *const [u16]; let z = x as *const str; let w = x as *mut u8; let v = x as *const W<[i32]>; }
fn a3(x: *const dyn T) { let y = x as *mut dyn T; let z = x as *const W<dyn T>; let w = x as *const Wi<dyn T>; }
fn a4(x: *const dyn S) { let y = x as *const (dyn S + Send); let z = x as *const (dyn T + Send); let w = x as *const dyn Send; }
fn a5<X>(x: *const X, y: *const [X]) { let z = x as *const u8; let w = y as *const X; let v = y as *const [u8]; }
fn a6<X: ?Sized>(x: *const X) { let z = x as *const u8; let w = x as *mut X; let v = x as *const (); }
fn a7(x: *const W<dyn T>) { let z = x as *const W<dyn T>; } fn a8(x: *const dyn G<u8>) { let y = x as *mut dyn G<u8>; }
fn a9(x: Box<dyn U>) -> Box<dyn T + Send> { x }
fn main() {}
//# silent4-variadic-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const i8, ...) -> i32; fn puts(p: *const i8) -> i32; }
type V = unsafe extern "C" fn(*const i8, ...) -> i32;
fn a1() { let p: unsafe extern "C" fn(*const i8) -> i32 = printf; } //~ E0308
fn a2() { let p: V = puts; } //~ E0308
fn a3(p: V) { let q: unsafe extern "C" fn(*const i8) -> i32 = p; } //~ E0308
fn a4(p: V) { unsafe { p(); } } //~ E0060
fn a5(p: V) { unsafe { p(1); } } //~ E0308
fn a6(p: V) { p(std::ptr::null()); } //~ E0133
fn a7(p: V) { unsafe { p(std::ptr::null(), 1.0f32); } } //~ E0617
fn a8(p: V) { unsafe { p(std::ptr::null(), true); } } //~ E0617
fn a9(p: V) { unsafe { p(std::ptr::null(), 1u8); } } //~ E0617
fn b1() { let p: unsafe extern "C" fn(*const u8, ...) -> i32 = printf; } //~ E0308
fn b2() { let p: extern "C" fn(*const i8, ...) -> i32 = printf; } //~ E0308
fn b3() { let p: unsafe extern "C" fn(*const i8, i32, ...) -> i32 = printf; } //~ E0308
fn b4(p: V) { unsafe { p(std::ptr::null(), puts); } } //~ E0617
fn b5(p: V) -> impl Fn(*const i8) -> i32 { p } //~ E0277
fn main() {}
//# silent4-variadic-right
// rf: bodies
// rf: lines
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const i8, ...) -> i32; fn open(p: *const i8, f: i32, ...) -> i32; }
type V = unsafe extern "C" fn(*const i8, ...) -> i32; fn never() -> ! { loop {} }
fn a1(p: V) -> V { p }
fn a2(p: V) { unsafe { p(std::ptr::null(), 1, 2.0f64); p(std::ptr::null()); } let q: V = p; let o: Option<V> = Some(p); a1(q); }
struct Sv { v: V }
fn a3(s: &Sv) -> i32 { unsafe { (s.v)(std::ptr::null()) + (s.v)(std::ptr::null(), 1u32, 2u64, "a".as_ptr()) } }
fn a4(p: V) { let s = Sv { v: p }; let t = p as *const (); let u = p as usize; let z = Sv { v: printf }; }
fn a5() { let r: unsafe extern "C" fn(*const i8, ...) -> i32 = printf; let s = printf as V; unsafe { r(c"%d".as_ptr() as *const i8, 5) }; }
fn a6() { let r: unsafe extern "C" fn(*const i8, i32, ...) -> i32 = open; let v: [V; 2] = [printf, printf]; }
fn a7(c: bool, p: V) { let r = if c { p } else { printf }; unsafe { r(std::ptr::null(), 1); } }
static T: V = printf; const C: V = printf;
fn a8(f: &V) { let g = *f; unsafe { g(std::ptr::null(), 'a' as u32); } }
fn main() {}
//# silent4-mentions-right
// rf: bodies
// rf: lines
#![allow(warnings)]
struct N(String); struct P { a: String, b: (u8, String) } enum E { A(String), B }
fn sy<F: Fn()>(f: F) {} fn st<F: Fn() + 'static>(f: F) {} fn cp<F: Fn() + Copy>(f: F) {}
fn a1(z: String) { let f = || { let _ = z; }; f(); f(); drop(z); }
fn a2(z: String) { let f = move || { let _ = z; }; f(); f(); drop(z); }
fn a3(z: &str) { sy(|| { let _ = z; }); }
fn a4(z: P) { let f = || { let _ = z.a; }; let q = z.a; f(); }
fn a5(z: P) { let f = || { let _ = z.b.1; let _ = &z.b.0; }; let q = z.a; f(); }
fn a6(z: String) { st(|| { let _ = z; }); cp(move || { let _ = z; }); }
fn a7(z: (String, u8)) { let f = || { let (_, n) = z; n }; let g = z.0; f(); }
fn a8(z: P) { let f = || { let P { a: _, b: _ } = z; }; drop(z); f(); }
fn a9(z: Option<String>) { let f = || { if let Some(_) = z { 1 } else { 2 } }; f(); drop(z); }
fn b1(z: E) { let f = || match z { E::A(_) => 1, E::B => 2 }; f(); f(); }
fn b2(z: E) { let f = || match z { _ => 1 }; f(); let y = z; f(); }
fn b3(z: Box<String>) { let f = || { let _ = *z; }; f(); drop(z); }
fn b4(z: &P) { let f = || { let _ = z.a; let _ = z.b; }; f(); f(); }
fn b5(z: [String; 2]) { let f = || { let [_, _] = z; }; f(); drop(z); }
fn b6(z: String) { let f = || { _ = z; }; f(); drop(z); }
fn b7(z: String) { let f = || { let g = || { let _ = z; }; g(); }; f(); drop(z); }
fn b8(z: String, w: String) { let f = || { let _ = z; w.len() }; drop(z); f(); }
fn main() {}
fn c1(z: String) { let f = || { let _: String = z; }; f(); drop(z); }
fn c2(z: String, c: bool) { let f = || match z { _ if c => 1, _ => 2 }; drop(z); f(); }
fn c3(z: String) { let mut n = 0; let mut f = || { let (_, _) = (n += 1, &z); let _ = z; }; f(); }
fn c4(z: (String, String)) { let f = || { let (_, ref b) = z; b.len() }; let q = z.0; f(); }
fn d1(z: String) { _ = z; drop(z); } fn d2(z: (u8, u8)) { let a; ((_, a)) = z; (_) = a; _ = z.0 + a; _ = String::new(); }
//# silent4-lifetimes-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
struct X; struct Y; struct Z; struct A1; struct A2; struct A3;
impl T1 for X { fn m1<'a: 'a>(x: &'a u8) -> &'a u8 { x } } //~ E0195
impl T2 for X { fn m2<'a>(x: &'a u8) -> &'a u8 { x } } //~ E0195
impl T3 for X { fn m3<'a, 'b>(x: &'a u8, y: &'b u8) {} } //~ E0195
impl T4 for X { fn m4(x: &u8) {} } //~ E0195
impl T5 for X { fn m5<'a>() {} }
impl T6 for X { type O<'a> = &'a u8; type Q = u8; type R<'a, 'b> = &'a u8; } //~ E0195 E0195 E0195
trait T1 { fn m1<'a>(x: &'a u8) -> &'a u8; }
trait T2 { fn m2<'a: 'a>(x: &'a u8) -> &'a u8; }
trait T3 { fn m3<'a: 'a>(x: &'a u8, y: &'a u8); }
trait T4 { fn m4<'a: 'a>(x: &'a u8); }
trait T5 { fn m5(); }
trait T6 { type O; type Q<'a>; type R<'a>; }
fn main() {}
//# silent4-lifetimes-right
// rf: bodies
// rf: lines
#![allow(warnings)]
struct X;
impl T1 for X { fn m1<'b>(x: &'b u8) -> &'b u8 { x } fn m2<'a, 'b>(x: &'a u8, y: &'b u8) -> &'a u8 { x } fn m3<'b: 'b>(x: &'b u8) {} fn m4<'a>(x: &'a u8, y: &'a u8) {} fn m5(x: &u8) {} fn m6<'x>(x: &'x u8) where 'x: 'x {} fn m7<'a>(x: &'a u8) {} type O<'b> = &'b u8; }
trait T1 { fn m1<'a>(x: &'a u8) -> &'a u8; fn m2<'a>(x: &'a u8, y: &u8) -> &'a u8; fn m3<'a: 'a>(x: &'a u8); fn m4(x: &u8, y: &u8) where Self: Sized; fn m5<'a>(x: &'a u8); fn m6<'a: 'a>(x: &'a u8); fn m7(x: &u8); type O<'a>; }
fn main() {}
trait L1 { fn m<'a>(x: &'a i32) -> i32; fn n<'a, 'b>(x: &'a i32, y: &'b i32); fn o(x: &i32); fn q<'a>(x: &'a i32) -> &'a i32; } struct L;
impl L1 for L { fn m<'a, 'b>(x: &'a i32) -> i32 { *x } fn n(x: &i32, y: &i32) {} fn o<'a, 'b, 'c>(x: &'a i32) {} fn q<'z>(x: &'z i32) -> &'z i32 { x } }
//# silent4-operands-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
fn b1(n: u8) { let s = |f: &dyn Fn() -> _| if n < 2 { 1 } else { n + f() }; let r: i32 = s(&|| 3); } //~ E0308
fn main() {}
//# silent4-operands-right
// rf: bodies
// rf: lines
#![allow(warnings)]
fn fix<A, R>(f: &dyn Fn(&dyn Fn(A) -> R, A) -> R, a: A) -> R { f(&|b| fix(f, b), a) }
fn su(x: u32) {} fn s8(x: u8) {}
fn a1() { let r = fix(&|s, n: u32| if n < 2 { 1 } else { n * s(n - 1) }, 5); su(r); }
fn a2(n: u32) { let s = |f: &dyn Fn() -> _| if n < 2 { 1 } else { n * f() }; s(&|| 3u32); }
fn a3() { let r = fix(&|s, n: u8| if n < 2 { 1 } else { s(n - 1) * n }, 5); s8(r); }
fn a4(n: u8) { let s = |f: &dyn Fn() -> _| if n < 2 { 1 } else { n + f() }; let r = s(&|| 3); s8(r); }
fn a5(n: u8) { let s = |f: &dyn Fn() -> _| if n < 2 { 1 } else { f() + n }; let r = s(&|| 3); s8(r); }
fn a6() { let r = fix(&|s, n: f64| if n < 2.0 { 1.0 } else { n * s(n - 1.0) }, 5.0); let q: f64 = r; }
fn a7(n: u8) { let s = |f: &dyn Fn() -> _| match n { 0 => 0, 1 => 1, _ => n + f() }; s8(s(&|| 1)); }
fn a8(n: u8) { let s = |f: &dyn Fn() -> _| { if n == 0 { return 1; } n + f() }; s8(s(&|| 1)); }
fn main() {}
fn b3(n: u32) { let g = |f: &dyn Fn() -> _| { let a = n * f(); let b: u32 = a + 1; f() }; su(g(&|| 2)); }
fn b4(n: u32) { let mut x = Default::default(); let y = n + x; x = 3u32; su(y); let mut z = None; let w = n + z.unwrap(); z = Some(&3u32); su(w); }
fn b5(s: String) { let mut x = Default::default(); let t = s + x; let u: &str = x; let v: String = t; }
fn b6(n: i32) -> bool { let mut x = Default::default(); let b = n < x; let c = n == x; b && c }
fn b7<T: std::ops::Add<T, Output = T> + std::ops::Add<u8, Output = u8> + Copy>(n: T) { let mut x = Default::default(); let y = n + x; let z: u8 = x; s8(y); }
//# silent4-return-edge-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
fn never() -> ! { loop {} } struct S(String);
fn a1(o: Option<S>) { let s = match o { Some(s) => s, None => never() }; drop(s); drop(s); } //~ E0382
fn a2(o: Option<i32>) -> i32 { let x: i32; match o { Some(g) => x = g, None => {} } x / 3 } //~ E0381
fn a3(s: S, c: bool) { if c { drop(s); } else { never() } drop(s); } //~ E0382
fn a4(s: S, c: bool) -> i32 { (if c { drop(s); 1 } else { never() }) / (if c { drop(s); 1 } else { 2 }) } //~ E0382
fn main() {}
//# silent4-return-edge-right
// rf: bodies
// rf: lines
#![allow(warnings)]
fn never() -> ! { loop {} } struct S(String); fn mk() -> S { S(String::new()) }
fn a1(o: Option<fn(i32) -> i32>) -> i32 { (match o { Some(g) => g(5), None => never() }) % 3 }
fn a2(o: Option<i32>) -> i32 { (match o { Some(g) => g, None => never() }) / 3 }
fn a3(o: Option<i32>) -> i32 { (match o { Some(g) => g, None => return 1 }) / 3 }
fn a4(o: Option<i32>) -> i32 { (match o { Some(g) => g, None => panic!() }) % 3 }
fn a5(o: Option<i32>) -> i32 { (match o { None => never(), Some(g) => g }) + 1 }
fn a6(c: bool) -> i32 { (if c { 1 } else { never() }) / 2 }
fn a7(o: Option<i32>, d: i32) -> i32 { 7 / (match o { Some(g) => g, None => never() }) + 8 % (if d > 1 { d } else { never() }) }
fn a8(o: Option<i32>) -> i32 { loop { let x = (match o { Some(g) => g, None => break 1 }) / 3; let y = (match o { Some(g) => g, None => continue }) % 3; } }
fn a9(o: Option<S>) -> usize { let s = match o { Some(s) => s, None => never() }; let n = s.0.len(); drop(s); n }
fn b1(o: Option<i32>) -> i32 { -(match o { Some(g) => g, None => never() }) }
fn b2(o: Option<usize>, v: &[u8]) -> u8 { v[match o { Some(g) => g, None => never() }] }
fn b3(o: Option<u32>) -> i32 { 1 << (match o { Some(g) => g, None => never() }) }
unsafe extern "C" { fn abort() -> !; } fn null_call() -> ! { unsafe { abort() } }
fn b4(o: Option<unsafe extern "C" fn(i32) -> i32>) -> i32 { (match o { Some(g) => unsafe { g(5) }, None => null_call() }) % 3 }
fn b5(o: Option<i32>) -> i32 { let x; match o { Some(g) => x = g, None => never() } x / 3 }
fn main() {}
//# silent4-uninhabited-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
enum V {} struct W(V); struct T { a: u8, v: V } enum E { A(V), B(V, u8) } struct G<X>(X);
mod m { pub enum V {} pub struct P(V); pub struct Q(pub V); pub fn p() -> P { loop {} } pub fn q() -> Q { loop {} } }
fn w() -> W { loop {} } fn t() -> T { loop {} } fn e() -> E { loop {} } fn tu() -> (u8, V) { loop {} } fn ar() -> [V; 2] { loop {} }
fn a0() -> [V; 0] { [] } fn r() -> Result<V, V> { loop {} } fn g() -> G<V> { loop {} } fn rf() -> &'static V { loop {} } fn o() -> Option<V> { None }
fn b1(c: bool) -> i32 { let x: i32; if c { x = 1 } else { w(); } x }
fn b2(c: bool) -> i32 { let x: i32; if c { x = 1 } else { t(); } x }
fn b3(c: bool) -> i32 { let x: i32; if c { x = 1 } else { e(); } x }
fn b4(c: bool) -> i32 { let x: i32; if c { x = 1 } else { tu(); } x }
fn b5(c: bool) -> i32 { let x: i32; if c { x = 1 } else { ar(); } x }
fn b6(c: bool) -> i32 { let x: i32; if c { x = 1 } else { a0(); } x } //~ E0381
fn b7(c: bool) -> i32 { let x: i32; if c { x = 1 } else { r(); } x }
fn b8(c: bool) -> i32 { let x: i32; if c { x = 1 } else { g(); } x }
fn b9(c: bool) -> i32 { let x: i32; if c { x = 1 } else { rf(); } x } //~ E0381
fn c1(c: bool) -> i32 { let x: i32; if c { x = 1 } else { o(); } x } //~ E0381
fn c2(c: bool) -> i32 { let x: i32; if c { x = 1 } else { m::p(); } x } //~ E0381
fn c3(c: bool) -> i32 { let x: i32; if c { x = 1 } else { m::q(); } x }
fn d1(s: String, c: bool) { if c { drop(s); w(); } drop(s) }
fn d2(s: String, c: bool) { if c { drop(s); m::p(); } drop(s) } //~ E0382
fn d3(s: String, c: bool) { if c { drop(s); a0(); } drop(s) } //~ E0382
fn d4(s: String, c: bool) { if c { drop(s); r(); } drop(s) }
fn main() {}
//# silent4-empty-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
mod m { pub enum V {} pub struct P(V); pub struct Q(pub V); pub enum E { A(V) } pub fn in_p(p: P) -> u8 { match p {} } }
enum Z {}
fn a1(p: m::P) -> u8 { match p {} } //~ E0004
fn a2(p: m::Q) -> u8 { match p {} }
fn a3(p: m::E) -> u8 { match p {} }
fn a4(p: Result<u8, m::P>) -> u8 { let Ok(x) = p; x } //~ E0005
fn a5(p: Result<u8, m::Q>) -> u8 { let Ok(x) = p; x }
fn a6(p: Result<u8, [Z; 2]>) -> u8 { let Ok(x) = p; x }
fn a7(p: Result<u8, [Z; 0]>) -> u8 { let Ok(x) = p; x } //~ E0005
fn a8(p: Result<u8, Box<Z>>) -> u8 { let Ok(x) = p; x } //~ E0005
fn a9(p: Result<u8, &Z>) -> u8 { let Ok(x) = p; x } //~ E0005
fn main() {}
//# silent4-returns-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
fn a() -> i32 { 1 } fn b() -> i32 { 2 } unsafe fn u() -> i32 { 3 } fn i2(x: i32) -> i32 { x }
fn a1() { let d = |x: bool| { if x { return a; } return b; }; d(true); } //~ E0308
fn a2() { let d = |x: bool| { if x { return a; } b }; d(true); } //~ E0308
fn a3() { let d = |x: bool| { if x { return a as fn() -> i32; } return b; }; d(true); }
fn a4() { let d = |x: bool| -> fn() -> i32 { if x { return a; } return b; }; d(true); }
fn a5() { let d = |x: bool| if x { a } else { b }; d(true); }
fn a6() { let d = |x: bool| { if x { return a; } return u; }; d(true); } //~ E0308
fn a7() { let d = |x: bool| { if x { return a; } return i2; }; d(true); } //~ E0308
fn a8() { let d = |x: bool| { if x { return a; } a }; d(true); }
fn a9() { let d = |x: bool| { if x { return |y: i32| y; } |y: i32| y + 1 }; d(true); } //~ E0308
fn b1() { let d = |x: bool| { if x { return |y: i32| y; } return |y: i32| y + 1; }; d(true); } //~ E0308
fn b2(x: bool) { let d = loop { if x { break a; } break b; }; d(); } //~ E0308
fn b3(x: bool) { let d = 'l: { if x { break 'l a; } b }; d(); } //~ E0308
fn b4() { let d = |x: bool| { if x { return &[1, 2][..]; } return &[1]; }; d(true); }
fn b5() { let d = |x: bool| { if x { return &[1, 2]; } return &[1]; }; d(true); } //~ E0308
fn b6() { let d = |x: bool| { if x { return a; } return b as fn() -> i32; }; d(true); } //~ E0308
fn b7() { let d = |x: bool| { if x { return None; } return Some(a); }; d(true); }
fn b8() { let d = |x: bool| { if x { return Some(b); } return Some(a); }; d(true); } //~ E0308
fn b9() { let d = |x: bool| match x { true => return a, false => b }; d(true); } //~ E0308
fn main() {}
//# silent5-bounds-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{fmt::{Debug, Display}, collections::*, ops::*}; struct N; #[derive(Clone)] struct C; trait T {} impl T for C {}
struct Q<A: T>(A); struct Cp<A: Copy>(A); struct Wh<A>(A) where A: T; trait G<A: T> {} trait Tr<A = Self> {} trait As { type O: T; } enum Qe<A: T> { V(A) }
struct F1(Q<N>); //~ E0277
struct F2 { x: Q<u8> } //~ E0277
struct F3<A>(Q<A>); //~ E0277
struct F4<A: Clone>(Cp<A>); //~ E0277
enum F5 { V(Q<N>) } //~ E0277
enum F6 { V { x: Wh<N> } } //~ E0277
struct F7(Vec<Q<N>>); //~ E0277
struct F8(fn(Q<N>)); //~ E0277
struct F9(Box<dyn G<N>>);
struct G1<A>(<A as Iterator>::Item); //~ E0277
struct G2<'a, A>(&'a [Q<A>]); //~ E0277
union G3 { a: std::mem::ManuallyDrop<Q<N>> } //~ E0277
fn s1(x: Q<N>) {} //~ E0277
fn s2() -> Q<N> { loop {} } //~ E0277
fn s3<A>(x: Q<A>) {} //~ E0277
fn s4<A>(x: &Q<A>) {} //~ E0277
fn s5(x: Option<Q<N>>) {} //~ E0277
fn s6<A>(x: A) where Q<A>: Sized {} //~ E0277
fn s7<A: G<N>>(x: A) {} //~ E0277
fn s8<A>(x: A) where A: G<N> {} //~ E0277
fn s9(x: impl G<N>) {} //~ E0277
fn t1() -> impl G<N> { loop {} } //~ E0277
fn t3<A>(x: BTreeMap<A, Q<A>>) {} //~ E0277
fn t4() where u8: T {} //~ E0277
fn t5() where N: Copy {} //~ E0277
struct T6 where N: Copy; //~ E0277
struct I1<A>(A); impl I1<Q<N>> {} //~ E0277
impl<A> Q<A> {} //~ E0277
impl<A> Q<A> { fn f() {} } //~ E0277
trait T9 {} trait Ta {} impl T9 for Q<N> {} //~ E0277
impl<A> Ta for Q<A> {} //~ E0277
impl G<N> for u8 {} //~ E0277
impl<A> G<A> for u16 {} //~ E0277
trait J1 { fn f(x: Q<N>); } //~ E0277
trait J2 { fn f(x: Q<Self>) where Self: Sized; } //~ E0277
trait J3 { fn f<A>(x: A) -> Q<A>; } //~ E0277
trait J4: G<N> {} //~ E0277
trait J5<A>: G<A> {} //~ E0277
trait J6 { type X: G<N>; } //~ E0277
trait J7<A> where A: G<N> {} //~ E0277
trait J8 { const C: Option<Q<N>>; } //~ E0277
impl As for u8 { type O = N; } //~ E0277
impl As for u16 { type O = Q<N>; } //~ E0277 E0277
const K1: Option<Q<N>> = None; //~ E0277
static K2: Option<Q<N>> = None; //~ E0277
struct K3 { f: [Q<N>; 2] } //~ E0277
fn k4(x: (Q<N>, u8)) {} //~ E0277
fn k5(x: &dyn G<N>) {}
fn k6(x: Box<dyn Fn(Q<N>)>) {} //~ E0277
struct Df<A: T = N>(A); //~ E0277
trait Dt<A: T = u8> {} //~ E0277
struct Dg<A, B: T = A>(A, B);
fn main() {}
//# silent5-sizes-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{fmt::{Debug, Display}, collections::*}; trait Da<A = Self> {} trait Ds: Sized {} trait Gn { fn g<A>(&self, a: A); } trait Sf { fn f(&self) -> Self; } trait Ok1 { fn f(&self); } struct Bx<A: ?Sized>(Box<A>); struct Sz<A>(A); trait Ob<A: ?Sized> {}
trait Su: Da {} //~ E0277
trait Sv<A>: Da<A> {}
trait Sw: PartialEq {}
trait Sx: Add {} use std::ops::Add; //~ E0277
trait Sy: Into<Self> {}
trait Sz1: Iterator<Item = Self> {}
trait A1 { fn f(self) {} } //~ E0277
trait A2 { fn f(x: Self) {} } //~ E0277
trait A3 { fn f() -> Option<Self>; } //~ E0277
trait A4 { fn f() -> Self { loop {} } } //~ E0277
trait A5 { fn f(x: Vec<Self>); } //~ E0277
trait A6 { type X: Da<Self>; fn f(x: Sz<Self>) where; } //~ E0277 E0277
trait A7 { const C: Self; }
trait A8 { const C: Option<Self>; } //~ E0277
struct U1 { a: [u8], b: u8 } //~ E0277
struct U2(str, u8); //~ E0277
struct U3(dyn Debug, u8); //~ E0277
enum U4 { V([u8]) } //~ E0277
enum U5 { V { a: str } } //~ E0277
union U6 { a: [u8] } //~ E0740 E0277
struct U7 { a: Option<[u8]> } //~ E0277
struct U8<A: ?Sized> { a: A, b: u8 } //~ E0277
enum U9<A: ?Sized> { V(A) } //~ E0277
struct V1<A: ?Sized>(Sz<A>); //~ E0277
struct V2<A: ?Sized>(Vec<A>); //~ E0277
fn v3(x: [u8]) {} //~ E0277
fn v4(x: str) {} //~ E0277
fn v5(x: dyn Debug) {} //~ E0277
fn v6() -> [u8] { loop {} } //~ E0277
fn v7() -> str { loop {} } //~ E0277
fn v8<A: ?Sized>(x: A) {} //~ E0277
fn v9<A: ?Sized>() -> A { loop {} } //~ E0277
fn w1(x: (str, u8)) {} //~ E0277
fn w2(x: ([u8], u8)) {} //~ E0277
fn w3(x: &(str, u8)) {} //~ E0277
fn w4(x: [str; 2]) {} //~ E0277
fn w5(x: &[str]) {} //~ E0277
fn w6(x: &[[u8]]) {} //~ E0277
fn w7(x: Vec<str>) {} //~ E0277
fn w8(x: Option<&Vec<[u8]>>) {} //~ E0277
fn w9<A: ?Sized>(x: &[A]) {} //~ E0277
type X1 = Vec<str>; fn x2(x: X1) {} //~ E0277
trait X3 { fn f(x: [u8]) {} fn g(x: str); } //~ E0277
trait X4 { type A; } impl X4 for u8 { type A = str; } //~ E0277
static X5: [u8] = *b"a"; //~ E0277
struct X7(&'static dyn Ds); //~ E0038
fn x8(x: &dyn Sf) {} //~ E0038
fn x9(x: Box<dyn Gn>) {} //~ E0038
fn y1(x: &dyn Clone) {} //~ E0038
fn y2() -> Box<dyn Gn> { loop {} } //~ E0038
type Y3 = Box<dyn Gn>; fn y4(x: Y3) {} //~ E0038
trait Y5 { type X: ?Sized; } impl Y5 for u8 { type X = dyn Gn; } //~ E0038
trait Y6: Ob<dyn Gn> {} //~ E0038
fn y7<A: Ob<dyn Gn>>(a: A) {} //~ E0038
fn y8(x: Option<&'static dyn Gn>) {} //~ E0038
const Y9: Option<Box<dyn Gn>> = None; //~ E0038
enum Z1 { V(Box<dyn Gn>) } //~ E0038
fn z2(x: fn(&dyn Gn)) {} //~ E0038
fn z3(x: impl Fn(&dyn Gn)) {}
trait Z4 { fn f(x: &dyn Z4) -> Self; } //~ E0038
fn main() {}
struct Tl<A: ?Sized>(u8, A); struct Tm(u8, Tl<str>);
fn za(x: Tl<str>) {} //~ E0277
fn zb(x: Tm) {} //~ E0277
fn zc(x: std::path::Path) {} //~ E0277
fn zd(x: Option<std::ffi::OsStr>) {} //~ E0277
fn ze(x: std::cell::RefCell<[u8]>) {} //~ E0277
fn zf(x: Tl<Tl<[u8]>>) where Tl<str>: Sized {} //~ E0277 E0277
struct Zg(Tm, u8); //~ E0277
fn zh() -> std::ffi::CStr { loop {} } //~ E0277
fn zi(x: &Tm, y: &std::path::Path, z: Box<Tl<dyn std::fmt::Debug>>, w: Tl<u8>) {}
//# silent5-bodies-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt::Debug; struct N; trait T {} trait G<A: T> {} struct Q<A: T>(A);
fn l1(p: &[u8]) { let x = *p; } //~ E0277
fn l2(p: &str) { let x = *p; } //~ E0277
fn l3(p: &dyn Debug) { let x = *p; } //~ E0277
fn l4<A: ?Sized>(p: &A) { let x = *p; } //~ E0277
fn l5() { let x: [u8]; } //~ E0277
fn m2() { let x = |a: Q<N>| {}; } //~ E0277
fn m3() { let x = std::mem::size_of::<str>(); } //~ E0277
fn m4() { let x = std::mem::size_of::<Q<N>>(); } //~ E0277
fn m5(p: &str) { let f = |x: str| {}; } //~ E0277
fn m6() { let x: (str, u8); } //~ E0277
fn m7(x: Option<Box<str>>) { let y = *x.unwrap(); } //~ E0277
fn m9(n: usize) { let x = None::<Q<N>>; } //~ E0277
fn main() {}
//# silent5-bodies-2-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{fmt::Debug, path::Path, marker::PhantomData}; struct N; trait T {} trait G<A: T> {} struct Q<A: T>(A); struct S<A>(A); struct U<A: ?Sized>(u8, A); enum E<A> { V(A), W } fn id<A>(a: A) -> A { a } fn un<A: ?Sized>(a: &A) {} trait K { fn k(self) where Self: Sized; fn r(&self) {} } impl K for u8 { fn k(self) {} } fn ph<A: ?Sized>() {}
fn a1(p: &str) { let _ = *p; }
fn a2(p: &str) { let _: str = *p; }
fn a3(p: &str) { let _: str; }
fn a4(p: &str) { id(*p); } //~ E0277
fn b2(p: &str) { match *p { _ => {} } }
fn b3(p: &str) { match *p { x => {} } } //~ E0277
fn b4(p: &str) { match *p { ref x => {} } }
fn b5(p: &Path) { let x = *p; } //~ E0277
fn b6(p: &U<str>) { let x = *p; } //~ E0277
fn b7(p: &U<str>) { let x = p.1; } //~ E0277
fn b8(p: &U<str>) { let x = &p.1; un(x); un(&p.1); }
fn b9(p: Box<dyn Debug>) { let x = &*p; let y: &dyn Debug = &p; }
fn c1() { let f = || -> str { loop {} }; } //~ E0277
fn c2() { let v: Vec<Box<str>> = Vec::new(); let w: PhantomData<str> = PhantomData; let z: &U<str>; }
fn c3() { let v: Vec<U<str>>; } //~ E0277
fn c4() { let v: &Vec<U<str>>; } //~ E0277
fn c5() { let v: fn(str); let w: fn() -> str; let x: *const (str, u8); } //~ E0277
fn c6() { let v: Box<Q<N>>; } //~ E0277
fn c8() { let v = E::V::<Q<N>>; } //~ E0277
fn c9() { let v = E::<Q<N>>::W; } //~ E0277
fn d1() { let v = E::<str>::W; } //~ E0277
fn d2() { ph::<Q<N>>(); } //~ E0277
fn d3() { ph::<str>(); ph::<U<str>>(); ph::<(u8, str)>(); }
fn d4() { ph::<(str, u8)>(); } //~ E0277
fn d5() { ph::<[str]>(); } //~ E0277
fn d7() { let x = &[] as &[Q<N>]; } //~ E0277
fn d9(x: &dyn K) { x.r(); }
fn e1<A: ?Sized>(x: Box<A>) { let y = *x; } //~ E0277
fn e2<A: ?Sized>(x: &A) { let y = &*x; let z = std::mem::size_of_val(x); }
fn e3<A: ?Sized>(x: &A) { std::mem::size_of::<A>(); } //~ E0277
fn e4<A>(x: &A) { std::mem::size_of::<A>(); let y: [A; 0] = []; }
fn e5() { let x: Option<<u8 as Iterator>::Item> = None; } //~ E0277
fn e6<I: Iterator>(i: I) { let x: Option<I::Item> = None; }
fn e7() { let x = <[u8]>::len(&[1]); let y = <str>::len("a"); let z = str::len; }
fn e8() { let c = |x: &dyn G<u8>| {}; }
fn e9() { let c: Option<Box<dyn Fn(&str, &[u8]) -> Box<str>>> = None; }
fn f1(p: &mut [u8]) { let x = p[..]; } //~ E0277
fn f2(p: &mut [u8]) { let x = p[..].len(); let [a, b @ ..] = p else { return }; }
fn f3(p: &[u8]) { let [a, b @ ..] = *p else { return }; } //~ E0277
fn f4(p: &[u8]) { if let [a, b @ ..] = p {} }
fn f6(p: &str) { return *p; } //~ E0308
fn f7(p: &str) -> &str { return p; }
fn f9() { let x: [Q<N>; 0] = []; } //~ E0277
fn main() {}
//# silent5-const-args-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
struct CG9<const X: usize>; impl CG9<1> {}
fn ca(x: CG9<true>) {} //~ E0308
fn cb(x: CG9<'a'>) {} //~ E0308
fn cc(x: CG9<{ 1u8 }>) {} //~ E0308
fn cd<const N: u8>(x: CG9<N>) {} //~ codeless
fn ce<const N: usize>(x: CG9<N>) {}
struct Cf<A, const X: usize = 3>(A);
struct Cg<const X: u8 = true>; //~ E0308
struct Ch(CG9<false>); //~ E0308
impl CG9<false> {} //~ E0308
fn main() {}
//# silent5-unused-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
struct D1<K, V, I>(I) where I: Iterator<Item = (K, V)>;
struct D2<K, I: Iterator<Item = K>> { i: std::iter::Peekable<I> }
struct D3<K, I: Iterator<Item = J>, J: Iterator<Item = K>>(I);
struct D4<K, I: Iterator>(I); //~ E0392
struct D5<K, I: Iterator<Item = K>>(u8, std::marker::PhantomData<K>); //~ E0392
struct D6<K, I: Iterator<Item = K>>(u8); //~ E0392 E0392
struct D7<K: Copy>(u8); //~ E0392
enum D8<F: Fn(A) -> R, A, R> { V(F) } //~ E0392 E0392
enum D9<F: Fn() -> R, R> { V(F) }
fn main() {}
//# silent5-fn-bounds-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::fmt::Debug; struct N; trait T {} trait G<A: T> {} struct Q<A: T>(A); trait Gn { fn g<A>(&self, a: A); } struct Qr<'a, A: T>(&'a A);
fn a1(x: impl Fn(&dyn Gn)) {}
fn a2(x: Box<dyn Fn(&dyn Gn)>) {} //~ E0038
fn a3(x: impl Fn(Box<dyn Gn>)) {} //~ E0038
fn a4<F: Fn(&dyn Gn)>(x: F) {}
fn a5<F>(x: F) where F: Fn(&dyn Gn) {}
fn a6<F: for<'a> Fn(&'a dyn Gn)>(x: F) {}
fn a7<F: Fn(&'static dyn Gn)>(x: F) {} //~ E0038
fn a8(x: impl Fn(&Q<N>)) {}
fn a9(x: impl Fn(&str, Q<N>)) {}
fn b1(x: impl Fn(Q<N>)) {} //~ E0277
fn b2(x: impl Fn() -> Q<N>) {} //~ E0277
fn b3(x: impl Fn(&u8) -> Q<N>) {} //~ E0277
fn b4(x: fn(&Q<N>)) {} //~ E0277
fn b5(x: Box<dyn Fn(&Q<N>)>) {} //~ E0277
fn b6(x: for<'a> fn(Qr<'a, N>)) {} //~ E0277
fn b7(x: for<'a> fn(Q<&'a N>)) {}
fn b8(x: Q<&N>) {} //~ E0277
fn b9<F: Fn(str)>(x: F) {} //~ E0277
fn c1<F: Fn(&[str])>(x: F) {}
fn c2(x: fn(str)) {}
fn c3(x: fn() -> str) {}
fn c4(x: fn([u8; 2]) -> [str; 1]) {} //~ E0277
fn c5<F: Fn() -> str>(x: F) {}
fn c6(x: &dyn for<'a> Fn(&'a (str, u8))) {} //~ E0277
fn main() {}
//# silent5-assignments-and-casts-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S2 { a: i32, b: u8 }
fn a1(v: S2) { let mut a = 1; S2 { a, .. } = v; }
fn a2(v: S2) { S2 { .. } = v; }
fn a3(v: S2) { let mut a = 1; S2 { a } = v; } //~ E0027
fn a4() { let x = S2 { a: 1, .. }; } //~ E0797
fn a5() { let x = S2 { a: 1 }; } //~ E0063
fn a6(v: S2) { let mut c = 1; S2 { c, .. } = v; } //~ E0026
fn a7(v: S2) { let mut a = 1u8; S2 { a, .. } = v; } //~ E0308
fn g() {}
fn c1() -> usize { g as usize }
fn c2() -> f64 { g as f64 } //~ E0606
fn c3() -> char { g as char } //~ E0604
fn c4() -> bool { g as bool } //~ E0054
fn c5() -> *const str { g as *const str } //~ E0606
fn c6() -> i8 { g as i8 }
fn c7() -> &'static u8 { g as &u8 } //~ E0605
fn d3(z: [String; 2]) { let f = || { let _ = z[1]; }; f(); drop(z); }
fn main() {}
//# silent5-statements-and-casts-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
fn g() {}
fn a1(p: *const u8) { p as bool; } //~ E0054
fn a2(p: *const u8) { p as char; } //~ E0604
fn a3(p: char) { p as bool; } //~ E0054
fn a4(p: fn()) { p as bool; } //~ E0054
fn a5(p: fn()) { p as char; } //~ E0604
fn a6(p: bool) { p as char; } //~ E0604
fn a7(p: f32) { p as char; } //~ E0604
fn a8() { g as bool; } //~ E0054
fn a9(p: *const str) { p as bool; } //~ E0054
fn b1(p: &u8) { p as bool; } //~ E0606
fn b2(p: &u8) { p as char; } //~ E0606
fn b3(p: char) { p as char; p as u8; }
fn b4(p: bool) { p as bool; }
fn b5(p: i8) { p as char; } //~ E0604
fn b6(p: u8) { p as char; }
fn b9(p: Box<str>) { *p; } //~ E0161
fn c3(p: &str) { &*p; (*p).len(); }
fn c5(p: &str) { p == p; *p == *p; *p < *p; }
fn c7() { Box::<str>::new(loop {}); } //~ E0599
fn c8() { std::rc::Rc::<[u8]>::new(loop {}); } //~ E0599
fn c9(b: Box<str>) { Box::<str>::into_raw(b); }
fn main() {}
//# silent5-right
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::{fmt::{Debug, Display}, collections::*, ops::*, rc::Rc, borrow::Cow, cell::*, sync::*, marker::PhantomData, iter::*}; struct N; #[derive(Clone)] struct C; trait T {} impl T for C {} struct Q<A: T>(A); trait G<A: T> {} trait Un<A: ?Sized> {}
trait A1: Clone { fn f(self) -> Self; fn g(x: Option<Self>); } trait A2: Default + Copy { fn f() -> Vec<Self>; } trait A3: Sized { fn f(self) {} } trait A4 { fn f(self) where Self: Sized {} fn g(self); fn h(self) -> Self where Self: Sized { self } } trait A5: A1 { fn k(self) {} fn m() -> (Self, Self); } trait A6: Into<Self> {} trait A7: PartialEq + Add<Output = Self> + Sized {} trait A8 where Self: Sized { fn f(self) {} } trait A9: Copy + Iterator { fn f(self) -> Option<Self::Item> { None } }
struct S1<A: ?Sized>(PhantomData<A>, u8, A); struct S2<'a>(&'a str, &'a [u8], Box<str>, Rc<[u8]>, Arc<dyn Debug>, Cow<'a, str>, Cow<'a, [u8]>, Box<dyn Fn(&str) -> Box<str>>); struct S3<A: ?Sized> { a: *const A, b: Box<A>, c: RefCell<A> } struct S4([u8]); struct S5 { a: u8, b: str } struct S6(Mutex<[u8; 2]>, &'static Mutex<[u8]>, RwLock<u8>); struct S7<A: T>(Q<A>); struct S8<A>(Vec<A>, HashMap<A, Vec<A>>, BTreeMap<A, A>) where A: Clone; struct S9<I: Iterator>(Peekable<I>, Option<I::Item>, Fuse<I>); struct Sa<I>(Peekable<I>) where I: Iterator; struct Sb<A: T + ?Sized>(Box<A>); struct Sc<A: IntoIterator>(A::IntoIter, A::Item);
fn f1(x: &str, y: &[u8], z: &dyn Debug, w: Box<str>, v: Rc<RefCell<dyn Debug>>, u: *const str, t: &mut [Box<str>]) {} fn f2(x: Q<C>) -> Option<Q<C>> { None } fn f3<A: T>(x: Q<A>, y: impl G<A>) {} fn f4<A: Un<str> + Un<[u8]> + Un<dyn Debug>>(x: A) {} fn f5(x: &S1<str>) {}
fn f6<A>(x: &A) where for<'a> &'a A: IntoIterator, A: Clone {} fn f7<A, B>(x: A) -> <A as Add<B>>::Output where A: Add<B> { loop {} } fn f8<A: Iterator<Item = B>, B: Iterator>(x: A) -> Option<B::Item> { None } fn f9<A: Deref<Target = B>, B: ?Sized + Debug>(a: A) {} fn g1<A: ?Sized + Debug>(a: &A, b: Box<A>, c: &S1<A>) {} fn g2<A: AsRef<str>>(a: A) -> impl Iterator<Item = String> + Clone { vec![String::new()].into_iter() }
fn g3<K: std::hash::Hash + Eq, V>(m: &HashMap<K, V>, e: hash_map::Entry<'_, K, V>) {} fn g4(b: BinaryHeap<u8>, c: binary_heap::PeekMut<'_, u8>) {} fn g5<A: ToOwned + ?Sized>(c: Cow<'_, A>) -> A::Owned { c.into_owned() } fn g6(l: LazyLock<String>, m: MutexGuard<'_, [u8]>, r: Ref<'_, str>) {}
impl<A: T> Q<A> { fn n(self) -> A { self.0 } } impl<A: T> G<A> for Vec<A> {} impl<A: T + ?Sized> T for Box<A> {} impl<A: ?Sized> Un<A> for u8 {} impl Un<str> for u16 {} impl T for str {} impl T for [u8] {} impl T for dyn Debug {} impl<A: T> T for [A] {} impl<A: T> T for (A, A) {} impl<A: ?Sized + T> T for &A {}
trait B1 { type X: ?Sized; type Y: G<C>; type Z<'a>: Iterator where Self: 'a; fn f(x: &Self::X) -> &Self::X; } struct Bv; impl G<C> for Bv {} impl B1 for u8 { type X = str; type Y = Bv; type Z<'a> = std::vec::IntoIter<u8>; fn f(x: &str) -> &str { x } } trait B2<A: T = C> {} trait B3<A = Self> where A: ?Sized {} trait B4: B3 {} trait B5 { const C: Self; const D: Option<&'static u8>; } impl B5 for u8 { const C: u8 = 1; const D: Option<&'static u8> = None; }
struct D1<A: T = C>(A); struct D2<A = N, B = Vec<A>>(A, B); struct D3<A: ?Sized = str>(Box<A>); struct D4<A, B: T = A>(A, B); static K1: &str = "a"; const K2: &[&str] = &["a"]; static K3: Option<Q<C>> = None; const K4: [Option<Box<dyn Debug>>; 2] = [None, None]; type Y1<A> = Q<A>; type Y2 = Vec<str>;
fn h1() where C: T, u8: Copy, Vec<u8>: Clone, for<'a> &'a u8: Copy {} fn h2<'a>(x: Q<&'a C>) {} enum E1<A: T> { V(Q<A>), W { x: Box<E1<A>> } } union U1 { a: u8, b: std::mem::ManuallyDrop<Q<C>> } #[derive(Clone, Debug, PartialEq, Default)] struct E2<A: Copy>(A, Vec<A>); #[derive(Debug)] struct E3<'a, A: ?Sized>(&'a A); #[derive(Clone, PartialEq, Eq, Hash, PartialOrd, Ord)] enum E4<A, B: T> { A(A), B(Box<B>) }
fn main() {}
//# silent5-bodies-right
// rf: bodies
#![allow(warnings)]
pub fn a1(z: [String; 2]) { let f = || { let _ = z[1]; }; f(); drop(z); }
pub fn a2(z: [u8; 2], i: usize) { let f = || { let _ = z[i]; }; f(); }
pub fn a3(z: &[u8], i: usize) { let f = || { let _ = z[i]; }; f(); }
pub fn a4(z: (Vec<u8>, u8)) { let f = || { let _ = z.0[1]; }; f(); }
pub fn a5(z: Box<[u8; 2]>) { let f = || { let _ = z[1]; }; f(); }
pub fn a6(z: ([u8; 2], u8)) { let f = || { let _ = z.0[1]; }; f(); }
pub fn a7(z: [[u8; 2]; 2]) { let f = || { let _ = z[1][0]; }; f(); }
fn g() {} fn h(x: u8) -> u8 { x } unsafe extern "C" { fn puts(x: *const u8) -> i32; }
pub fn b1() -> usize { g as usize }
pub fn b2() -> *const u8 { g as *const u8 }
pub fn b3() -> *const () { h as *const () }
pub fn b4() -> *mut u8 { puts as *mut u8 }
pub fn b5() -> usize { h as fn(u8) -> u8 as usize }
pub fn b6() -> u8 { g as u8 }
pub fn b7(p: fn()) -> usize { p as usize }
pub fn b8() -> *const u8 { std::mem::size_of::<u8> as *const u8 }
struct S2 { a: i32, b: u8 }
pub fn c1() -> i32 { let mut a = 1; S2 { a, .. } = S2 { a: 2, b: 1 }; a }
pub fn c2(s: S2) { S2 { .. } = s; }
pub fn c3(s: S2) -> u8 { let b; S2 { b, a: _ } = s; b }
pub fn a8(mut z: [String; 2]) { let mut f = || { z[1].push('a'); let _ = z[0]; }; f(); }
pub fn a9(z: (Box<[u8]>, u8), i: usize) -> u8 { let f = move || { let _ = z.0[i]; z.0[1] }; f() }
pub fn d1(z: Vec<[u8; 2]>) { let f = || { let _ = z[1][0]; }; f(); }
pub fn d2(z: *const [u8; 2]) { let f = || unsafe { let _ = (*z)[1]; }; f(); }
pub fn d3(z: &mut [u8]) { let mut f = || { let _ = z[1]; z[0] = 2; }; f(); }
pub fn b9() -> [usize; 2] { [h as fn(_) -> _ as usize, std::mem::swap::<u8> as usize] }
struct T3(u8);
pub fn e1() -> usize { T3 as usize }
pub fn e2() -> usize { Some::<u8> as usize }
pub struct S3 { x: i32, y: u8 }
pub fn c4(z: (i32, S3)) -> i32 { let (mut a, mut b); (a, S3 { x: b, .. }) = z; [a, .., b] = [1, 2, 3]; a + b }
fn main() {}
//# silent5-inner-items-right
// rf: bodies
// rf: lines
#![allow(warnings)]
fn a() { thread_local! { static T: std::cell::RefCell<i32> = const { std::cell::RefCell::new(1) }; } T.with(|t| *t.borrow_mut() += 1); }
fn b() -> i32 { const X: i32 = const { 3 }; fn g() -> i32 { const { 4 } } X + g() + const { 5 } }
fn main() {}
//# silent5-no-such-item-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S; enum E { A } struct G<T>(T); trait T1 { fn t() -> u8 { 1 } } type Al = S; union U { a: u8 }
mod m { pub struct P; pub trait Hid { fn hid() {} } impl Hid for P {} }
fn a1() { S::nope(); } //~ E0599
fn a2() { E::nope(); } //~ E0599
fn a3() { E::Nope; } //~ E0599
fn a4() { G::<u8>::nope(1); } //~ E0599
fn a5() { Al::nope(); } //~ E0599
fn a6() { let f = S::nope; } //~ E0599
fn a7() { m::P::hid(); } //~ E0599
fn a8() { U::nope(); } //~ E0599
fn a9() { <S>::nope(); } //~ E0599
fn b3() { S::NOPE; } //~ E0599
impl S { fn b4() { Self::nope(); } } //~ E0599
fn b8() { S::t(); } //~ E0599
fn main() {}
//# silent5-items-right
// rf: bodies
// rf: lines
#![allow(warnings)]
struct S; #[derive(Default)] struct G<T>(T); trait T1 { const K: u8 = 2; fn t() -> u8 { 1 } } type Al = S; type Ag<T> = G<T>; enum E { A(u8) } type Ae = E;
impl T1 for S {} impl<T: Default> T1 for G<T> {} impl S { const C: u8 = 3; fn new() -> S { S } } impl<T: Default> G<T> { fn new() -> Self { Self::mk() } fn mk() -> Self { G(T::default()) } }
trait N { fn new() -> Self; } impl N for u8 { fn new() -> u8 { 5 } }
fn a() -> u8 { S::t() + S::K + <S as T1>::t() + T1f::<S>() } fn T1f<T: T1>() -> u8 { T::t() + T::K }
fn b() -> u8 { Al::new(); Al::t() + Al::C + Ag::<u8>::new().0 + Ag::<u8>::t() }
fn c<T: N>() -> T { T::new() } fn d() -> u8 { c::<u8>() + u8::new() + <u8>::MAX }
fn e() { Ae::A(1); let f = E::A; let v = Vec::<u8>::with_capacity(1); }
fn f() { G::<u8>::default(); S::type_name(); } trait Bl { fn type_name() {} } impl<T: ?Sized> Bl for T {}
trait T2: T1 { fn g() -> u8 { Self::t() + Self::K } } trait W { type O: N; fn h() -> Self::O { Self::O::new() } }
#[derive(Clone, PartialEq, Debug)] struct Q(u8); impl From<u8> for Q { fn from(x: u8) -> Q { Q(x) } } impl std::str::FromStr for Q { type Err = (); fn from_str(s: &str) -> Result<Q, ()> { Err(()) } }
fn g() { let q = Q::from(1); let r = Q::from(Q(2)); Q::clone(&q); Q::to_owned(&q); Q::eq(&q, &r); Q::ne(&q, &r); let s: Result<Q, _> = Q::try_from(3); Q::from_str("a"); let t: Q = u8::into(4); Q::borrow(&q); u8::from_str("1"); let f = Q::clone; }
use std::str::FromStr; use std::borrow::Borrow; use std::any::Any; fn h() { Q::type_id(&Q(1)); <Q>::from(1); <Q>::clone(&Q(1)); <[u8]>::len(&[1]); <str>::len("a"); String::from("a"); Option::<Q>::is_some(&None); <dyn Any>::is::<u8>(&1u8); f64::MAX; char::from(1u8); }
macro_rules! mk { ($t:ident, $n:ident) => { impl $t { fn $n() -> u8 { 1 } } } } mk!(Q, made); fn i() -> u8 { fn inner() -> u8 { impl Q { fn deep() -> u8 { 2 } } 3 } Q::made() + Q::deep() }
trait Sh { fn sh() -> u8 { 1 } } impl Sh for [Q; 2] {} impl Sh for (Q, u8) {} impl Sh for &Q {} impl Sh for fn() {} impl Sh for dyn Sh2 {} trait Sh2 {} fn j() { <[Q; 2]>::sh(); <(Q, u8)>::sh(); <&Q>::sh(); <fn()>::sh(); <dyn Sh2>::sh(); }
fn k(x: u8) -> u8 { match x { S::C => 1, u8::MAX => 2, _ => 3 } }
fn main() {}
