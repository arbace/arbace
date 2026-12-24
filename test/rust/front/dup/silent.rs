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
