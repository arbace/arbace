#![allow(arithmetic_overflow, unconditional_panic, warnings)]
fn zz() -> i32 { 42 }
fn q<F: FnOnce()>(f: F) { let _ = std::panic::catch_unwind(std::panic::AssertUnwindSafe(f)); }
mod c295 { // D01
use crate::q; struct D(&'static str); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } fn f(a: D, _: D, (b, _): (D, D)) { println!("in"); let _x = a; }
pub fn run() { f(D("a"), D("u"), (D("b"), D("c"))); let _ = D("now"); let _k = D("late"); { let x = D("s1"); let y = D("s2"); drop(x); } let v = vec![D("v1"), D("v2")]; let [p, ..] = [D("p1"), D("p2"), D("p3")]; println!("end"); }
}
mod c296 { // D02
use crate::q; struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } fn m(b: bool) { let x = D(1); let y; if b { y = x; println!("moved"); } else { println!("kept"); } }
pub fn run() { m(true); m(false); q(|| { let _a = D(2); let _b = [D(3), D(4)]; panic!("p {}", 7); }); let mut z = D(5); z = D(6); println!("set"); let o = Some(D(8)); if let Some(ref d) = o { println!("ref {}", d.0); } if let Some(d) = o { println!("by {}", d.0); } println!("out"); }
}
mod c297 { // D03
use crate::q; struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } impl D { fn g(&self) -> u8 { self.0 } }
pub fn run() { match D(1).g() { 1 => println!("arm"), _ => {} } if D(2).g() == 2 { println!("then"); } while D(3).g() == 4 {} let n = D(4).g() + D(5).g(); println!("{n}"); let r = &D(6); println!("r {}", r.0); let t = (D(7), D(8)); let (a, _) = t; println!("t"); drop(a); println!("e"); }
}
mod c298 { // D04
use crate::q; struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); if self.0 == 9 { panic!("in drop"); } } } struct S { a: D, b: D, c: D }
pub fn run() { q(|| { let s = S { a: D(1), b: D(9), c: D(3) }; println!("s"); }); q(|| { let _v = vec![D(4), D(9), D(5)]; }); let S { b, .. } = S { a: D(1), b: D(2), c: D(3) }; println!("b"); }
}
mod c299 { // D05
use crate::q; struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } fn mk(n: u8) -> D { if n == 3 { panic!("mk {n}"); } println!("mk {n}"); D(n) }
pub fn run() { q(|| { let _a = [mk(1), mk(2), mk(3), mk(4)]; }); q(|| { let _t = (mk(5), mk(3), mk(6)); }); q(|| { let _v: Vec<D> = (1..5).map(mk).collect(); }); q(|| { let _b = Box::new((mk(7), mk(3))); }); }
}
mod c300 { // D06
struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } fn lp() -> u8 { for i in 0..4 { let d = D(i); if i == 1 { continue; } if i == 2 { return d.0 + 1; } println!("i{i}"); } 0 }
pub fn run() { println!("{}", lp()); let c = { let d = D(10); move || d.0 }; println!("{}", c()); drop(c); let r = 'a: { let _x = D(11); if true { break 'a 1; } 2 }; println!("{r}"); let f = |d: D| println!("f{}", d.0); f(D(12)); }
}
mod c301 { // D07
use std::mem::{ManuallyDrop, replace, take, swap, forget}; struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } impl Default for D { fn default() -> D { D(0) } }
pub fn run() { let mut a = D(1); let mut b = D(2); swap(&mut a, &mut b); println!("{} {}", a.0, b.0); let o = replace(&mut a, D(3)); println!("o{}", o.0); let t = take(&mut b); println!("t{}", t.0); forget(D(4)); let mut m = ManuallyDrop::new(D(5)); println!("m{}", m.0); unsafe { ManuallyDrop::drop(&mut m); } println!("end"); }
}
mod c302 { // D08
struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } enum E { A(D, D), B { x: D }, C }
pub fn run() { let mut e = E::A(D(1), D(2)); e = E::B { x: D(3) }; println!("B"); if let E::B { x } = e { println!("x{}", x.0); } let e = E::A(D(4), D(5)); match e { E::A(p, _) => println!("p{}", p.0), _ => {} } println!("q"); let mut v = vec![D(6), D(7), D(8)]; v.remove(1); println!("rm"); v.truncate(1); println!("tr"); v.insert(0, D(9)); let w = v.split_off(1); println!("so"); drop(v); println!("w{}", w.len()); }
}
mod c303 { // D09
struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {}", self.0); } } fn g<T>(t: T, n: u8) -> u8 { println!("g{n}"); n }
pub fn run() { let s = g(D(1), 1) + g((D(2), D(3)), 2); println!("{s}"); let x; x = D(4); let _y = &x; let z = D(5); let _w = z; let v: Vec<D> = vec![D(6), D(7), D(8), D(9)].into_iter().filter(|d| d.0 % 2 == 0).collect(); println!("f"); let mut it = v.into_iter(); let n = it.next(); println!("n"); drop(it); println!("last"); }
}
mod c304 { // A01
static S: [u8; 4] = [1; 4]; static T: &[u8] = &S; const C: &str = "abc"; fn f() -> &'static str { C }
pub fn run() { println!("{} {}", std::ptr::eq(&S, T.as_ptr() as *const [u8; 4]), S.as_ptr() == T.as_ptr()); let a = [1u32, 2, 3]; let p = &a[0] as *const u32; let q = &a[2] as *const u32; println!("{} {}", q as usize - p as usize, unsafe { q.offset_from(p) }); let (x, y) = (1u8, 1u8); println!("{} {}", std::ptr::eq(&x, &y), std::ptr::eq(&x, &x)); let b = Box::new(5); let bp = &*b as *const i32; let c = b; println!("{}", std::ptr::eq(bp, &*c)); }
}
mod c305 { // A02
#[repr(C)] struct R { a: u8, b: u32, c: u16 } #[repr(C, packed)] struct P { a: u8, b: u32, c: u16 } #[repr(align(32))] struct L(u8); #[repr(u16)] enum E { A, B(u32) }
pub fn run() { use std::mem::*; println!("{} {} {}", offset_of!(R, a), offset_of!(R, b), offset_of!(R, c)); println!("{} {} {}", size_of::<R>(), size_of::<P>(), size_of::<L>()); println!("{} {} {}", align_of::<R>(), align_of::<P>(), align_of::<L>()); println!("{} {}", size_of::<E>(), align_of::<E>()); let l = L(1); println!("{}", &l as *const L as usize % 32); let p = P { a: 1, b: 0x01020304, c: 9 }; let b = p.b; println!("{b:x} {}", { p.c }); }
}
mod c306 { // A03
enum E { A(bool), B, C } enum N { X(Box<u8>), Y } struct Z;
pub fn run() { use std::mem::size_of as s; println!("{} {} {} {}", s::<Option<bool>>(), s::<Option<Option<bool>>>(), s::<E>(), s::<N>()); println!("{} {} {} {}", s::<Option<char>>(), s::<Option<u32>>(), s::<Option<&u8>>(), s::<Option<std::num::NonZeroU16>>()); println!("{} {} {} {}", s::<&str>(), s::<&dyn std::fmt::Debug>(), s::<Z>(), s::<[Z; 9]>()); println!("{} {} {}", s::<Option<String>>(), s::<Result<u8, ()>>(), s::<(u8, u16, u8)>()); println!("{} {}", s::<u128>(), std::mem::align_of::<u128>()); let c = |x: u8| x; let k = 7u64; let d = move || k; println!("{} {}", std::mem::size_of_val(&c), std::mem::size_of_val(&d)); }
}
mod c307 { // A04

pub fn run() { let v = [1u16, 2, 3, 4]; let s = &v[1..3]; println!("{} {}", size_of_val(s), s.as_ptr() as usize - v.as_ptr() as usize); let d: &dyn std::fmt::Debug = &5u64; println!("{} {}", size_of_val(d), align_of_val(d)); println!("{}", size_of_val("héllo")); let e: &[u32] = &[]; println!("{} {}", e.as_ptr() as usize % 4, e.is_empty()); let r = v.as_ptr_range(); println!("{}", unsafe { r.end.offset_from(r.start) }); }
}
mod c308 { // P01
use crate::q; fn at() -> usize { std::hint::black_box(7) }
pub fn run() { let v = vec![1, 2, 3]; let a = [1, 2, 3]; q(|| { println!("{}", v[at()]); }); q(|| { println!("{}", a[at()]); }); q(|| { println!("{:?}", &a[2..at()]); }); q(|| { println!("{:?}", &a[at()..]); }); q(|| { println!("{:?}", &v[at()..2]); }); q(|| { println!("{:?}", &a[..=at()]); }); q(|| { println!("{}", &"héllo"[2..]); }); q(|| { println!("{}", &"abc"[at()..]); }); }
}
mod c309 { // P02
use crate::q; use std::hint::black_box as b;
pub fn run() { q(|| { println!("{}", b(255u8) + b(1)); }); q(|| { println!("{}", b(i32::MIN) - b(1)); }); q(|| { println!("{}", b(i64::MAX) * b(2)); }); q(|| { println!("{}", -b(i8::MIN)); }); q(|| { println!("{}", b(1u32) << b(32)); }); q(|| { println!("{}", b(1i64) >> b(64)); }); q(|| { println!("{}", b(5) / b(0)); }); q(|| { println!("{}", b(5) % b(0)); }); q(|| { println!("{}", b(i32::MIN) / b(-1)); }); q(|| { println!("{}", b(i32::MIN) % b(-1)); }); q(|| { let mut x = b(250u8); x += b(10); println!("{x}"); }); q(|| { println!("{}", b(-5i32).pow(b(99))); }); q(|| { println!("{}", b(i32::MIN).abs()); }); }
}
fn main() {
    std::panic::set_hook(Box::new(|i| { let m = i.payload_as_str().unwrap_or("?"); let l = i.location().unwrap(); println!("panic {}:{} {m}", l.line() * (l.file().ends_with(".rs") as u32), l.column()); }));
    let from: u32 = std::env::args().nth(1).map_or(0, |s| s.parse().unwrap());
    let cs: [(u32, &str, fn()); 15] = [(295, "D01", c295::run), (296, "D02", c296::run), (297, "D03", c297::run), (298, "D04", c298::run), (299, "D05", c299::run), (300, "D06", c300::run), (301, "D07", c301::run), (302, "D08", c302::run), (303, "D09", c303::run), (304, "A01", c304::run), (305, "A02", c305::run), (306, "A03", c306::run), (307, "A04", c307::run), (308, "P01", c308::run), (309, "P02", c309::run)];
    for (n, f, r) in cs { if n >= from { println!("== {n} {f}"); q(r); } }
    println!("== end");
}
