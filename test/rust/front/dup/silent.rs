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
