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
