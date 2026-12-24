//# accepted-items-and-writes
// rf: bodies
#![allow(warnings)]
mod f { pub mod g { pub fn h() -> i32 { super::p() } pub(crate) fn k() -> i32 { 2 } pub(super) fn u() {} } fn p() -> i32 { g::u(); 1 } mod hid { pub struct S(pub i32); pub fn z() {} pub enum E { A } } pub use self::hid::{S, z, E}; pub const C: i32 = 1; pub static T: i32 = 2; }
use f::g::h; use f::{S as Q, E};
fn n1() -> i32 { h() + f::g::k() + f::C + f::T + ({ f::z(); let s = f::S(3); let q: Q = Q(4); s.0 + q.0 }) + (match E::A { E::A => 1 }) + (match f::E::A { f::E::A => 1 }) }
fn n2(n: i32) -> i32 { let mut i = 0; let r = loop { i += 1; if i > n { break i; } }; 'o: for a in 0..3 { for b in 0..3 { if b == 1 { continue 'o; } if a == 2 { break 'o; } } } while i > 0 { i -= 1; if i == 3 { break; } } let v = 'b: { if r > 2 { break 'b 7; } loop { break; } 8 }; let c = || { loop { break; } 3 }; r + v + c() }
fn n3(x: u8, c: char) -> i32 { (match x { 0..=0 => 1, 1..5 => 2, 5.. => 3 }) + (match c { 'a'..='z' => 1, _ => 2 }) }
#[repr(packed)] #[derive(Clone, Copy, Debug, PartialEq, PartialOrd, Eq, Hash, Default)] struct Pd { a: u8, b: u32 }
#[repr(C, packed)] struct P { a: u8, b: u32, c: [u8; 3], d: Al } #[derive(Clone, Copy)] #[repr(C)] struct Al(u8); #[repr(packed(4))] struct P4 { x: u32, y: u8 } #[repr(align(8))] struct A8(u8); #[repr(transparent)] struct Tr(u32);
fn n4(p: &P, q: &P4) -> i32 { let b = p.b; let r = &p.c; let s = &q.x; let k = &raw const p.b; let d = &{ p.b }; b as i32 + r[0] as i32 + *s as i32 }
union U { a: u32, b: &'static str, c: core::mem::ManuallyDrop<String>, d: (u8, [u16; 2]), e: Al }
struct S2 { a: i32, b: [i32; 3], c: Box<i32>, d: (i32, i32) }
fn n5(s: &mut S2, mut o: S2, r: &mut &mut i32) { s.a = 1; s.b[1] = 2; *s.c = 3; s.d.0 = 4; o.a = 1; *o.c = 5; o.b.swap(0, 1); **r = 3; let t = &mut *s; t.a = 5; { let (ref mut m, _) = o.d; *m = 3; } let z = &mut o; z.a = 4; if let S2 { a, .. } = z { *a = 9; } }
fn n6() -> i32 { let mut v = vec![1, 2, 3]; let x = &mut v; x.push(4); let y = x; y.push(5); for e in y.iter_mut() { *e += 1; } let mut a = [1, 2]; let b = &mut a; b[0] = 3; let mut n = 0; let mut inc = || { n += 1; b[1] = 4; }; inc(); let mut k = 5; let mut mv = move || { k += 1; k }; mv() + n + a[1] }
fn n7<T: Default + Copy + PartialEq>(x: T, y: T) -> T { let z: T = x; if x == y { z } else { T::default() } }
fn n8<'a>(m: &'a mut [i32]) -> &'a mut i32 { let c = |z: &mut i32| { *z = 1; }; c(&mut m[0]); let p = m.as_mut_ptr(); unsafe { *p = 3; *p.add(1) = 4; } &mut m[0] }
fn n9(f: f32, g: &f32, b: bool, c: char) -> bool { let mut f2 = f; f2 += *g; f2 += g; f == *g && g == &f && (b & !b) == (b | b) && c < 'z' && -f < -g && &c == &'a' }
struct It<'a>(&'a [i32]); impl<'a> Iterator for It<'a> { type Item = &'a i32; fn next(&mut self) -> Option<&'a i32> { let (h, t) = self.0.split_first()?; self.0 = t; Some(h) } }
trait Tr3 { const N: i32; } impl Tr3 for i32 { const N: i32 = 1; } trait Tr2 { type A; fn g(self) -> Self::A where Self: Sized; fn o(&mut self) { } } impl Tr2 for i32 { type A = i32; fn g(mut self) -> i32 { self += 1; self } } fn n10(b: &mut dyn Tr2<A = i32>) { b.o(); }
fn n11<const N: usize>(mut a: [i32; N]) -> i32 { for i in 0..N { a[i] = 1; } let s: *const [i32] = &a[..] as *const [i32]; let t = &a as *const [i32; N] as *const [i32]; let u = s as *const u8; a.len() as i32 }
mod v1 { mod in1 { pub fn a() -> i32 { 1 } pub(in crate::v1) fn b() -> i32 { super::pr() } pub struct Z; impl Z { pub(super) const K: i32 = 2; } pub enum En { A(i32) } } fn pr() -> i32 { in1::a() } pub fn t() -> i32 { in1::b() + in1::Z::K + match in1::En::A(3) { in1::En::A(x) => x } } type Al<T> = Option<T>; pub fn w(x: Al<u8>) -> i32 { self::in1::a() } pub trait As { type O; type P: Default; } impl As for u8 { type O = i8; type P = i16; } pub fn q<X: As<O = i8>>(x: X, y: X::O, z: <X as As>::P) -> <u8 as As>::O { let k: X::P = Default::default(); y } }
fn main() { v1::t(); v1::w(None); v1::q(1u8, 2, 3); println!("{} {} {} {}", n1(), n2(4), n3(3, 'b'), n6()); let mut t = It(&[1, 2]); let c = std::cell::Cell::new(1); c.set(2); println!("{:?} {} {}", t.next(), c.get(), n9(1.0, &1.0, true, 'a')); }
//# accepted-bounds
// rf: bodies
#![allow(warnings)]
use std::fmt::Debug; use std::any::Any; use std::error::Error;
trait A { fn a(&self) -> i32; fn s() -> Self where Self: Sized; fn g<T>(&self, t: T) where Self: Sized {} fn b(self: Box<Self>) -> i32; fn z(self) where Self: Sized; }
trait B: A + Debug { type X; fn x(&self) -> Self::X; type Y where Self: Sized; }
trait C: Iterator<Item = u8> + Send {} trait D: B<X = i32> { fn q(&self, o: &dyn D) -> i32 { o.x() } } trait P<T> { fn p(&self, t: T) -> T; }
fn f1(x: &dyn A) {} fn f2(x: &(dyn B<X = u8> + Send + Sync)) {} fn f3(x: Box<dyn C>) {} fn f4(x: &dyn D) {} fn f5(x: fn(i32) -> !) -> ! { x(1) } fn f6(x: Box<dyn Any + Send + 'static>) {} fn f7(x: Box<dyn Error>) {} fn f8(x: &dyn P<u8>, y: fn() -> !) {}
enum E { S { a: u8, b: u8 }, T(u8) } union U { a: u8, b: u16 } struct G<T = u8, V = T>(T, V); #[derive(Default)] struct H { a: u8, b: u8 }
fn main() { let e = E::S { b: 1, a: 2 }; let u = U { b: 1 }; let t = E::T { 0: 1 }; let h = H { a: 1, ..Default::default() }; let c = |x: u8, y: u8| x; c(1, 2); let d = |(a, b): (u8, u8)| a; d((1, 2)); }
//# accepted-bounds-2
// rf: bodies
#![allow(warnings)]
use std::fmt::Debug; use std::ops::*; use std::collections::*;
trait A: Debug + Clone { type X: Default + Copy; const K: Self::X; fn g<T: Copy + Debug>(t: T) -> i32 { 1 } fn h<T: Into<u32>>(t: T) -> u32; }
#[derive(Debug, Clone, PartialEq, PartialOrd)] struct S<T: Clone>(T); impl<T: Clone + Debug + 'static> A for S<T> { type X = u8; const K: u8 = 3; fn g<U: Copy + Debug>(t: U) -> i32 { 2 } fn h<U>(t: U) -> u32 where U: Into<u32> { t.into() } }
struct D<'a, T: Debug, const N: usize>(&'a T, [T; N]); impl<'a, T: Debug, const N: usize> Drop for D<'a, T, N> { fn drop(&mut self) {} } struct W<K>(K) where K: Ord; impl<J> Drop for W<J> where J: Ord { fn drop(&mut self) {} }
#[derive(Clone, Copy)] struct V(f32); impl Add for V { type Output = V; fn add(self, o: V) -> V { V(self.0 + o.0) } } impl AddAssign<f32> for V { fn add_assign(&mut self, o: f32) { self.0 += o } } impl Mul<V> for f32 { type Output = V; fn mul(self, o: V) -> V { o } } impl Neg for V { type Output = V; fn neg(self) -> V { self } } impl PartialEq<i32> for V { fn eq(&self, o: &i32) -> bool { true } }
impl<'a> Add<&'a V> for &'a V { type Output = V; fn add(self, o: &V) -> V { *self } }
fn ge<T: Add<Output = T> + Copy + PartialEq + PartialOrd>(a: T, b: T) -> bool { a + b == b || a < b } fn g2<T>(a: T) -> T::Output where T: Not { !a } fn g3<T>(a: &T, b: &T) -> bool where for<'x> &'x T: PartialEq { a == b } fn g4<T: PartialEq>(a: Option<T>, b: Vec<T>) -> bool { a == None && b == vec![] }
const Z: Option<String> = None; const fn q() -> [Vec<u8>; 3] { [const { Vec::new() }; 3] }
#[derive(PartialEq, Eq, Hash, PartialOrd, Ord, Clone, Copy, Debug)] enum E { P(u8), Q { a: char }, R } #[repr(u8)] enum F { X = 254, Y } #[repr(i8)] enum G { X = -1, Y, Z } fn uns(x: &[u8], y: Box<dyn Debug>, z: &str) -> Box<str> { "a".into() }
struct Hm(HashMap<String, W<u8>>); struct Ph<T: ?Sized + Debug>(Box<T>); fn ph(x: Ph<dyn Debug>, y: Ph<str>) {}
fn main() { let v = V(1.0); let w = v + v; let mut u = 2.0 * -w; u += 1.0; u == 3; let r = &u + &v; let z = [Z; 4]; let a = [E::R; 9]; let o = [v; 3]; let e = E::R; match e { E::R => {} E::P(_) | E::Q { .. } => {} } E::P(1) < E::R; S(1) == S(2); S("a") < S("b"); [S(1)] == [S(2)]; (S(1), 2) == (S(1), 3); &S(1) == &S(1); String::new() == "a"; let x: [Vec<u8>; 0] = [vec![]; 0]; let y = [String::new(); 1]; }
//# accepted-moves
// rf: bodies
struct N(i32); struct D { n: N } impl Drop for D { fn drop(&mut self) {} } struct P { a: N, b: N } enum E { A(N), B }
fn t(_: N) {} fn r(_: &N) {}
fn main() {}
fn g1() { let x = N(1); if x.0 > 0 { t(x); } else { r(&x); } }
fn g2() { let mut x = N(1); loop { t(x); x = N(2); if x.0 > 3 { break } } t(x); }
fn g3() { let p = P { a: N(1), b: N(2) }; t(p.a); t(p.b); }
fn g4() { let mut p = P { a: N(1), b: N(2) }; t(p.a); p.a = N(3); let P { a, b } = p; t(a); t(b); }
fn g5(e: E) -> i32 { match e { E::A(n) if n.0 > 3 => { t(n); 1 } E::A(ref n) => n.0, E::B => 2 } }
fn g6(b: Box<P>) { t(b.a); t(b.b); }
fn g7() { let a = [N(1), N(2)]; let [x, y] = a; t(x); t(y); }
fn g8() { let v = N(1); let c = move || v.0; c(); c(); }
fn g9() { let x; if true { x = N(1); t(x); } else { x = N(2); r(&x); } }
fn g10(o: Option<N>) -> Option<N> { while let Some(ref n) = o { if n.0 > 1 { return o; } } o }
fn g11(p: &mut P) { let q = &mut *p; q.a = N(1); let z = p; z.b = N(2); }
fn g12() { let s = String::from("a"); let v = vec![s.clone(), s]; for x in v { drop(x); } }
fn h1(a: i32) -> i32 { let x; if a > 1 { x = 1; } else { x = 2; } let y = loop { let z = a; if z > 1 { break z; } let w; w = z; }; for i in 0..3 { let q = i; } match Some(a) { Some(n) if n > 3 => n, Some(n) | Some(n) => n + x, None => y } }
fn h2((a, b): (i32, N), c: N) -> i32 { let (p, q); (p, q) = (a, 2); let r = &b; let N(ref s) = c; p + q + r.0 + s }
fn h3(mut a: i32, (mut b, c): (i32, i32)) -> i32 { a = 3; b = 2; let mut d = c; d = 1; a + b + d } struct Q9 { x: i32 } impl Q9 { fn k(mut self) -> Self { self = Q9 { x: 1 }; self } }
//# accepted-takes
// rf: bodies
#![allow(warnings)]
use std::{cell::RefCell, cmp::Reverse, fmt::Display, rc::Rc};
struct N(i32); struct Nd; fn t(_: N) {} fn r(_: &N) {} fn u(_: u32) {}
fn main() {}
fn a1() { let (.., z) = (1, "a", N(1)); t(z); let (x, .., y) = (N(1), 2, N(3)); t(x); t(y); for (.., w) in [(1, N(1))] { t(w); } }
macro_rules! sw { () => { let t = Nd; }; } fn a2() { let t = 9; sw!(); println!("{t}"); let w = 3; println!("{t:>w$} {0:.w$}", 1.5); }
macro_rules! pr { ($e:expr) => { { let t = 1; println!("{t} {}", $e); } }; } fn a3() { let t = 9; pr!(t); }
#[derive(PartialEq, Eq)] struct Q(i32); const QA: Q = Q(1); fn a4() { let s = Q(2); println!("{}", match s { QA => 1, _ => 0 }); let z = &s; }
mod m { const A: u32 = 81; pub fn a5() { println!("{} {}", match 81 { A => 1, _ => 0 }, size_of::<u8>() + align_of::<u16>()); assert_eq!(size_of_val(&1u8), 1); } }
fn a6(x: impl Display, y: Option<impl Display>) {} fn a7() { a6("a", None::<u8>); a6(1, Some('c')); }
fn a8() { let v = [vec![1], vec![2]].join(&0); let w = [[1], [2]].join(&[0, 0][..]); let a = [1u8, 2, 3]; let b = <&[u8; 3]>::try_from(&a[..]); }
fn b1() { println!("{} {:?}", Into::<i64>::into(2i32), TryInto::<u8>::try_into(2i32).is_ok()); println!("{:?}", Reverse(1) < Reverse(2)); }
fn b2() { let c = RefCell::new(Some(3)); let x = c.borrow().map(|x| x + 1); let y = c.borrow_mut().take(); let z = Rc::new(Some(1)).map(|x| x); }
fn go<const K: usize>() -> [usize; K] { [K; K] } fn b3() { let [a, b, c] = go(); let [d] = go(); }
macro_rules! bl { ($n:ident, $b:block) => { fn $n() -> i32 $b }; } bl!(b4, { 4 }); macro_rules! lb { ($l:lifetime, $b:block) => { $l: loop $b }; } fn b5() { lb!('a, { break 'a; }); }
macro_rules! st { ($($s:stmt;)*) => { $($s;)* }; } fn b6() { st! { let a = 5; let b = a + 1; println!("{b}"); drop(a); } }
fn b7() { let p = module_path!(); let o: Option<&str> = option_env!("ARBACE_NOT_SET_ANYWHERE"); println!("{:?}", Fd { a: 1, #[cfg(any())] b: 2 }); } #[derive(Debug)] struct Fd { a: i32 }
fn b8() -> u8 { let x: core::primitive::u8 = std::primitive::u8::MAX; core::primitive::u8::MIN }
fn c1() -> i32 { { return 1; 2 }; } fn c2() -> i32 { drop(return 1); } fn c3() -> i32 { let x: i32 = { loop {} }; } fn c4() -> i32 { let x = [1, return 3]; }
fn c5(c: bool) -> i32 { let x = if c { return 1; 3 } else { return 2; 4 }; } fn c6(c: Option<i32>) -> i32 { match c { Some(x) => { return x; "a" } None => { panic!(); "b" } }; }
fn c7(c: bool) -> i32 { if c && { return 1; true } { return 2; } let x = 'a: { if c { break 'a 1; } return 2; }; loop { if c { break; } return 1; }; let f = || -> i32 { { return 1; 2 }; }; x }
fn c8(o: Option<i32>) -> i32 { let Some(x) = o else { return 2 }; let Some(y) = o else { if x > 1 { return 1; } else { panic!() } }; let Some(w) = o else { { return 1; 2 }; }; x }
use std::ops::{Add, AddAssign, Deref, Index, Neg}; fn d1(a: u32, b: u32) -> u32 { a.add(b) + [1u32].iter().copied().fold(0, |a: u32, b: u32| a.add(b)) }
fn d2(mut a: i32) -> i32 { a.add_assign(1); a.neg() + Add::add(1, 2) + (&a).add(&2) + [1, 2].into_iter().fold(0, Add::add) } fn d3(a: Vec<i32>) -> i32 { *a.index(0) + a.deref().len() as i32 }
macro_rules! stm_sa { ($s:stmt) => { $s } } macro_rules! stm_sb { ($($s:stmt);*) => { $($s);* } } macro_rules! stm_sc { ($a:stmt, $b:stmt) => { $a; $b } }
macro_rules! stm_sd { ($a:stmt, $b:stmt) => { $a $b } } macro_rules! stm_se { ($($s:stmt),*) => { { $($s)* } } } macro_rules! stm_sf { ($a:stmt) => { { $a; 7 } } }
macro_rules! stm_ia { ($s:stmt) => { $s; } } macro_rules! stm_ib { ($a:stmt, $b:stmt) => { $a; $b; } } macro_rules! stm_oa { ($s:stmt) => { stm_ia!($s); } }
macro_rules! stm_ob { ($a:stmt, $b:stmt) => { stm_ib!($a, $b); } } macro_rules! stm_oc { ($s:stmt) => { stm_ia!{$s} } } macro_rules! stm_od { ($a:stmt, $b:stmt) => { stm_ib![$a, $b]; } }
fn se1() -> i32 { let x = 5; stm_sa!(let x = x + 1); x } fn se2() -> i32 { stm_sb!(let a = 1; let b = a + 1); b }
fn se3() -> i32 { stm_sc!(let a = 1, let b = a + 1); stm_sc!(println!("k"), println!("l")); b } fn se4() -> i32 { stm_sd!(let a = 1, let b = a + 1); stm_sd!(println!("m"), println!("n")); b }
fn se5() -> i32 { stm_se!(let a = 1, println!("{a}"), fn g() -> i32 { 4 }, g()) } fn se6() -> usize { stm_sa!(println!("p")); let v = [1, 2, 3]; let mut x = 1; stm_sa!(x += 1); stm_sa!(fn h() -> usize { 2 }); v.len() + x + h() }
fn se7() -> i32 { stm_sf!(let a = 1) + stm_sf!(println!("o")) } fn sf1() -> i32 { stm_oa!(let x = 4); x }
fn sf2() -> i32 { stm_ob!(let x = 4, println!("{}", x)); x } fn sf3() -> i32 { stm_oc!(let x = 5); stm_oc!(println!("q")); x }
fn sf4() -> i32 { stm_od!(let mut x = 5, x += 1); x }
//# accepted-merged
// rf: bodies
// where rust-takes-1224 and rust-silent-2-1224 meet: an `impl Trait` return's bounds beside `impl Trait` parameters, code after which nothing runs, fields after `..`
#![allow(warnings)]
use std::fmt::{Debug, Display}; use std::ops::Add; use std::collections::HashMap;
fn m1(a: impl Display + Copy, b: impl Display + Debug) -> impl Iterator<Item = impl Display> { let _ = format!("{a}{b}"); [format!("{a}"), format!("{b}")].into_iter() }
fn m2(a: impl Add<Output = i64> + Copy) -> impl Add<i64, Output = i64> { a + a }
fn m2b(a: i64) -> impl Add<Output = i64> { a.add(1) }
fn m3(x: u32) -> impl Fn(u32) -> u32 { if x == 0 { return Box::new(|a: u32| a) as Box<dyn Fn(u32) -> u32>; } Box::new(move |a: u32| a + x) }
fn m4(b: bool) -> impl Debug + PartialEq<i32> { if b { return 1 } 2.add(1) }
fn m5() -> Result<impl Display, Box<dyn std::error::Error>> { let n: i32 = "3".parse()?; Ok(n) }
fn m6(v: &[u8]) -> impl Iterator<Item = (usize, &u8)> + '_ { v.iter().enumerate().filter(|(_, b)| **b != 0) }
fn m7() -> impl IntoIterator<Item = String, IntoIter = impl Iterator<Item = String>> { vec!["a".to_string()] }
fn m8(p: (u8, String, i32)) -> impl Into<i64> { let (.., z) = p; z }
fn m9() -> impl Fn() -> i32 { loop { break || panic!("x") } }
fn n1(x: Option<u8>) -> impl Copy { let Some(y) = x else { panic!() }; match y { 0 => return 3u8, _ => {} } y }
fn n2() -> [impl Fn(i32) -> i32; 2] { fn k(a: i32) -> i32 { a } [k, k] }
fn n3() -> impl for<'a> Fn(&'a str) -> &'a str { |s: &str| s.trim() }
fn n4<T: Clone + 'static>(t: T) -> impl Fn() -> T { move || t.clone() }
const fn sq(n: usize) -> usize { let mut i = 0; let mut s = 0; while i < n { s += n; i += 1; } s }
fn n5() -> [u8; sq(3) + 2usize.pow(2)] { [0; sq(3) + 2usize.pow(2)] }
fn n6(m: HashMap<String, (u8, i32)>) -> impl Iterator<Item = i32> { m.into_values().map(|(.., b)| b) }
fn n7() -> i32 { let v = match 3 { 1 => "a", _ => return 5 }; v.len() as i32 }
fn main() {}
