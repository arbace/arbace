#![allow(arithmetic_overflow, unconditional_panic, warnings)]
fn zz() -> i32 { 42 }
fn q<F: FnOnce()>(f: F) { let _ = std::panic::catch_unwind(std::panic::AssertUnwindSafe(f)); }
mod c340 { // Y01
use std::ops::ControlFlow; #[inline(never)] fn f(x: i32) -> ControlFlow<bool> { if x > 1 { ControlFlow::Break(x > 2) } else { ControlFlow::Continue(()) } }
pub fn run() { for i in 0..4 { println!("{:?}", f(i)); } println!("{:?}", (1..5).try_for_each(|x| if x == 3 { ControlFlow::Break(x % 2 == 1) } else { ControlFlow::Continue(()) })); }
}
mod c341 { // Y02
use std::sync::atomic::*; static N: AtomicI32 = AtomicI32::new(0); struct C; impl Drop for C { fn drop(&mut self) { N.fetch_add(1, Ordering::SeqCst); } }
pub fn run() { { let _a: [C; 3] = std::array::from_fn(|_| C); } println!("{}", N.load(Ordering::SeqCst)); let u: [(); 4] = std::array::from_fn(|_| ()); println!("{:?}", u); }
}
mod c342 { // Y03
use std::mem::transmute as t;
pub fn run() { unsafe { println!("{} {} {} {}", t::<u8, bool>(std::hint::black_box(1)), t::<bool, u8>(std::hint::black_box(true)), t::<u32, char>(std::hint::black_box(97)), t::<f32, u32>(1.5)); println!("{:?} {} {:?}", t::<u32, [u8; 4]>(0x01020304), t::<[u8; 4], u32>([1, 2, 3, 4]), t::<[u8; 2], (u8, u8)>([5, 6])); println!("{} {:?}", t::<Option<&u8>, usize>(None), t::<u8, Option<bool>>(std::hint::black_box(2))); println!("{:?}", t::<i8, std::cmp::Ordering>(-1)); } }
}
mod c343 { // Y04
use std::collections::*; #[derive(Hash, PartialEq, Eq, PartialOrd, Ord, Debug, Clone, Copy)] struct K(u8); struct V(u8); impl Drop for V { fn drop(&mut self) { print!("-{} ", self.0); } }
pub fn run() { { let mut h = HashMap::new(); h.insert(K(1), V(1)); h.insert(K(1), V(2)); h.entry(K(2)).or_insert(V(3)); h.remove(&K(2)); } println!(); { let mut b = BTreeMap::new(); for i in 0..5 { b.insert(K(i), V(i)); } b.retain(|k, _| k.0 % 2 == 0); let _x = b.pop_first(); } println!(); let mut q: VecDeque<V> = (0..3).map(V).collect(); q.rotate_left(1); drop(q); println!(); }
}
mod c344 { // Y05
struct P<'a>(&'a str); impl Drop for P<'_> { fn drop(&mut self) { print!("p{} ", self.0); } }
pub fn run() { let s = String::from("a,b;c"); let v: Vec<P> = s.split([',', ';']).map(P).collect(); drop(v); println!(); for x in s.rsplitn(2, |c: char| !c.is_alphabetic()) { print!("{x}|"); } println!("{:?} {:?}", s.split(&[',', ';'][..]).rev().collect::<String>(), s.char_indices().rev().step_by(2).map(|p| p.0).collect::<Vec<_>>()); println!("{:?}", s.split_inclusive(',').zip(s.bytes()).last()); }
}
mod c345 { // Y06
use crate::q;
pub fn run() { q(|| { let v = [1, 2, 3]; let n = std::hint::black_box(7); let _ = &v[n..]; }); q(|| { let _ = &"héy"[0..2]; }); q(|| { let v: Vec<i32> = Vec::new(); let _ = v.iter().max().unwrap(); }); q(|| { let r: Result<u8, String> = Err("no".into()); r.expect("want"); }); q(|| { let c = std::cell::RefCell::new(1); let _a = c.borrow_mut(); let _b = c.borrow(); }); q(|| { [1u8, 2].copy_from_slice(&[1]); }); }
}
mod c346 { // Y07

pub fn run() { println!("{} {} {} {} {}", 1e21, 1.0e-7, f64::NAN, -0.0, f32::MAX); println!("{:?} {:?} {:?} {:e} {:+.2} {:08.3}", 1e16, 0.1 + 0.2, 1e-5, 1234.5, 2.0, -3.14159); println!("{:>8}|{:<8}|{:^8}|{:*^9}|{:#x}|{:#010b}", 1.5, "ab", 'c', "mid", 255, 5); println!("{} {} {}", 2.5f64.round(), (-7i32).rem_euclid(3), 300i32 as u8 as char); }
}
mod c347 { // Y08
use std::rc::*; struct D(&'static str); impl Drop for D { fn drop(&mut self) { print!("{} ", self.0); } } fn mk(s: &'static str) -> D { D(s) }
pub fn run() { { let _a = mk("a"); { let _b = mk("b"); let _ = mk("c"); mk("d"); } match (mk("e"), mk("f")) { (x, _) => { print!("in "); drop(x); } } println!(); let r = Rc::new(D("rc")); let w = Rc::downgrade(&r); let r2 = r.clone(); drop(r); print!("{} ", w.upgrade().is_some()); drop(r2); println!("{}", w.upgrade().is_none()); let mut o = Some(D("o1")); o = None; print!("n "); o.replace(D("o2")); println!(); } println!(); }
}
mod c348 { // Y09
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash, Default)] enum E { #[default] A, B = 5, C } #[derive(Debug)] enum F { X { a: u8, b: Box<F> }, Y(E, i64), Z }
pub fn run() { println!("{:?} {:?} {}", E::default(), E::A.cmp(&E::C), E::C as u8); println!("{:?}", F::X { a: 1, b: Box::new(F::Y(E::B, -1)) }); println!("{:#?} {}", F::Z, size_of::<Option<E>>()); println!("{} {} {}", size_of::<F>(), size_of::<Option<Option<bool>>>(), size_of::<Option<(u8, bool)>>()); }
}
mod c349 { // Y10

pub fn run() { let it = (0..10).step_by(3).chain(5..7); println!("{:?}", it.size_hint()); let v = [3, 1, 2]; println!("{:?} {:?} {:?}", v.chunks(2).size_hint(), v.windows(2).size_hint(), v.iter().skip(1).take(5).peekable().size_hint()); println!("{:?} {:?}", "héy".chars().size_hint(), v.iter().flat_map(|x| 0..*x).size_hint()); println!("{:?}", v.iter().scan(0, |a, x| { *a += x; Some(*a) }).size_hint()); }
}
mod c350 { // Y11
fn g<T>(_: T) -> usize { size_of::<T>() }
pub fn run() { let (a, b) = (1u8, 2u32); let c = move || a as u32 + b; println!("{} {} {}", g(&c), g(c), c()); let x = [1u16; 4]; let p = &x[1] as *const u16; let q = &x[3] as *const u16; println!("{} {} {}", unsafe { q.offset_from(p) }, std::ptr::eq(p, &x[1]), std::ptr::eq(p, q)); let s: &[u16] = &x; println!("{} {}", size_of_val(s), std::ptr::addr_eq(s, &x)); let e: Vec<()> = vec![(); 5]; println!("{} {}", e.len(), e.capacity() == usize::MAX); }
}
mod c351 { // Y12
use crate::q;
pub fn run() { use std::hint::black_box as b; q(|| { println!("{}", b(i32::MIN) / b(-1)); }); q(|| { println!("{}", b(5u8) % b(0)); }); q(|| { println!("{}", b(1u32) << b(32)); }); q(|| { println!("{}", -b(i8::MIN)); }); q(|| { println!("{}", b(200u8) as i8 * b(3)); }); q(|| { println!("{}", b(3usize) - b(4)); }); q(|| { println!("{}", [1u8, 255].iter().sum::<u8>()); }); println!("{:?} {:?} {:?}", b(200u8).checked_add(100), b(-128i8).overflowing_neg(), b(i64::MAX).wrapping_add(1)); }
}
fn main() {
    std::panic::set_hook(Box::new(|i| { let m = i.payload_as_str().unwrap_or("?"); let l = i.location().unwrap(); println!("panic {}:{} {m}", l.line() * (l.file().ends_with(".rs") as u32), l.column()); }));
    let from: u32 = std::env::args().nth(1).map_or(0, |s| s.parse().unwrap());
    let cs: [(u32, &str, fn()); 12] = [(340, "Y01", c340::run), (341, "Y02", c341::run), (342, "Y03", c342::run), (343, "Y04", c343::run), (344, "Y05", c344::run), (345, "Y06", c345::run), (346, "Y07", c346::run), (347, "Y08", c347::run), (348, "Y09", c348::run), (349, "Y10", c349::run), (350, "Y11", c350::run), (351, "Y12", c351::run)];
    for (n, f, r) in cs { if n >= from { println!("== {n} {f}"); q(r); } }
    println!("== end");
}
