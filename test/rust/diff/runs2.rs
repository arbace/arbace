#![allow(arithmetic_overflow, unconditional_panic, warnings)]
fn zz() -> i32 { 42 }
fn q<F: FnOnce()>(f: F) { let _ = std::panic::catch_unwind(std::panic::AssertUnwindSafe(f)); }
mod c310 { // P03
use crate::q; #[derive(Debug, PartialEq)] struct S(i32);
pub fn run() { q(|| { let o: Option<i32> = None; o.unwrap(); }); q(|| { let o: Option<i32> = None; o.expect("why"); }); q(|| { let r: Result<i32, S> = Err(S(3)); r.unwrap(); }); q(|| { let r: Result<i32, S> = Err(S(3)); r.expect("ex"); }); q(|| { let r: Result<S, i32> = Ok(S(4)); r.unwrap_err(); }); q(|| assert_eq!(S(1), S(2))); q(|| assert_eq!(1, 2, "msg {}", 3)); q(|| assert_ne!(1, 1)); q(|| assert!(1 > 2)); q(|| assert!(1 > 2, "a {}", "b")); q(|| unreachable!()); q(|| unreachable!("u {}", 1)); q(|| todo!()); q(|| unimplemented!("x")); q(|| panic!()); }
}
mod c311 { // P04
use crate::q; use std::panic::Location; #[track_caller] fn w() -> u32 { let l = Location::caller(); l.line() * 1000 + l.column() } #[track_caller] fn deep() -> u32 { w() } fn plain() -> u32 { w() } trait T { #[track_caller] fn t(&self) -> u32 { Location::caller().column() } } impl T for u8 {} struct I; impl std::ops::Add for I { type Output = u32; #[track_caller] fn add(self, _: I) -> u32 { Location::caller().column() } } #[track_caller] fn boom(x: Option<u8>) -> u8 { x.unwrap() }
pub fn run() { println!("{} {}", w() % 1000, deep() % 1000); println!("{}", plain() % 1000); println!("{} {}", 1u8.t(), I + I); let f: fn() -> u32 = w; println!("{}", f() % 1000 > 0); q(|| { boom(None); }); println!("{:?}", [1, 2].map(|_| w() % 1000)); }
}
mod c312 { // P05
use crate::q; use std::cell::RefCell;
pub fn run() { let c = RefCell::new(1); q(|| { let _a = c.borrow_mut(); let _b = c.borrow_mut(); }); q(|| { let _a = c.borrow(); let _b = c.borrow_mut(); }); println!("{:?}", c); q(|| { "x".parse::<i32>().unwrap(); }); q(|| { "1.x".parse::<f64>().unwrap(); }); q(|| { String::from_utf8(vec![0xff, 65]).unwrap(); }); q(|| { u8::try_from(300).unwrap(); }); q(|| { let v: Vec<u8> = vec![]; v.iter().max().unwrap(); }); q(|| { char::from_digit(1, 40); }); q(|| { [1, 2, 3].chunks(0); }); q(|| { vec![1].remove(3); }); q(|| { vec![1].swap_remove(3); }); q(|| { Vec::<u8>::new().drain(2..); }); q(|| { (0..5).step_by(0); }); }
}
mod c313 { // P06
use std::panic::catch_unwind;
pub fn run() { let r = catch_unwind(|| 5); println!("{r:?}"); let r = catch_unwind(|| { if true { panic!("s{}", 1); } 5 }); println!("{:?}", r.as_ref().err().and_then(|e| e.downcast_ref::<String>())); let r = catch_unwind(|| { if true { std::panic::panic_any(7u8); } 5 }); println!("{:?}", r.err().map(|e| *e.downcast::<u8>().unwrap())); let r = catch_unwind(|| { if true { panic!("lit"); } }); println!("{:?}", r.unwrap_err().downcast_ref::<&str>()); }
}
mod c314 { // P07
use crate::q; struct D(u8); impl Drop for D { fn drop(&mut self) { println!("d {} {}", self.0, std::thread::panicking()); } } fn r(n: u8) { let _d = D(n); if n == 0 { panic!("bottom"); } r(n - 1); println!("never"); }
pub fn run() { q(|| r(3)); let _x = D(9); q(|| { let _a = D(4); let r = std::panic::catch_unwind(|| { let _b = D(5); panic!("in"); }); println!("{}", r.is_err()); }); }
}
mod c315 { // O01
use std::hint::black_box as b;
pub fn run() { println!("{:?} {:?} {:?}", b(200u8).checked_add(56), b(200u8).checked_add(55), b(i8::MIN).checked_neg()); println!("{:?} {:?}", b(200u8).overflowing_add(100), b(i32::MIN).overflowing_sub(1)); println!("{} {} {}", b(200u8).wrapping_mul(3), b(i64::MAX).wrapping_add(2), b(1u8).wrapping_shl(9)); println!("{} {} {}", b(200u8).saturating_add(100), b(-100i8).saturating_sub(100), b(i32::MIN).saturating_mul(-2)); println!("{} {} {}", b(300i32) as u8, b(-1i8) as u32, b(u64::MAX) as i32); println!("{} {} {}", b(300.7f64) as u8, b(-5.5f32) as u32, b(f64::NAN) as i32); println!("{} {}", b(1e20f64) as i64, b(-1.9f64) as i128); }
}
mod c316 { // O02
use std::hint::black_box as b;
pub fn run() { println!("{} {} {} {}", b(-7) / 2, b(-7) % 2, b(-7i32).div_euclid(2), b(-7i32).rem_euclid(2)); println!("{} {} {}", b(0b1011u8).count_ones(), b(16u32).trailing_zeros(), b(1u64).leading_zeros()); println!("{:x} {:x} {:x}", b(0x12345678u32).swap_bytes(), b(0x12345678u32).rotate_left(8), b(0x1u8).reverse_bits()); println!("{} {} {}", b(10u32).isqrt(), b(1000u32).ilog10(), b(5u32).next_power_of_two()); println!("{} {}", b(u128::MAX) / 3, b(i128::MIN) >> 100); println!("{} {}", b(5u32).abs_diff(9), b(-5i32).signum()); println!("{:?} {:?}", b(0x01020304u32).to_be_bytes(), i16::from_le_bytes([1, 255])); }
}
mod c317 { // O03
use crate::q; use std::hint::black_box as b; #[derive(Clone, Copy)] struct W(u8); impl std::ops::AddAssign<u8> for W { fn add_assign(&mut self, o: u8) { self.0 = self.0.wrapping_add(o); } }
pub fn run() { let mut w = W(250); w += 10; println!("{}", w.0); let mut a = [250u8, 1]; q(|| { let mut i = 0; a[{ i += 1; i - 1 }] += b(5); println!("{:?} {i}", a); a[0] += b(1); }); println!("{:?}", a); q(|| { println!("{}", [100u8, 100, 100].iter().sum::<u8>()); }); q(|| { println!("{}", (1..=20i32).product::<i32>()); }); q(|| { let n: usize = b(0); println!("{}", n - 1); }); q(|| { let s = b(40u32); println!("{}", 1i32 << s); }); q(|| { for i in b(254u8).. { println!("{i}"); } }); }
}
mod c318 { // F01
use std::hint::black_box as b;
pub fn run() { for x in [0.0f64, -0.0, 1.0, 0.1, 1e15, 1e16, 1e17, 1.5e-5, 1e-7, 123456789.125, f64::MAX, f64::MIN_POSITIVE, 5e-324, f64::INFINITY, f64::NEG_INFINITY, f64::NAN] { println!("{x} {x:?} {x:e} {x:.2} {x:+.1} {x:08.1}"); } }
}
mod c319 { // F02
use std::hint::black_box as b;
pub fn run() { for x in [0.1f32, 16777216.0, 1e-10, f32::MAX, 3.4e10] { println!("{x} {x:?} {x:E} {:.3e} {}", x, x as f64); } println!("{:.0} {:.0} {:.0} {:.0}", 0.5, 1.5, 2.5, -0.5); println!("[{:>10.3}] [{:<10}] [{:^+10.1}] [{:010}]", 1.23456, 2.5, 3.25, -1.5); println!("{:.*} {:w$.p$} {:.prec$}", 2, 1.239, 9.87654, 1.0, w = 9, p = 3, prec = 4); }
}
mod c320 { // F03
use std::hint::black_box as b;
pub fn run() { println!("{} {} {}", b(0.1) + 0.2, b(1.0) / 3.0, b(1.0f32) / 3.0); println!("{} {} {}", b(2.0f64).sqrt(), b(2.5f64).round(), b(-2.5f64).trunc()); println!("{} {} {} {}", b(7.5f64) % 2.0, b(-7.5f64).rem_euclid(2.0), b(1.0f64).max(f64::NAN), b(3.7f64).fract()); println!("{:?} {:?}", b(f64::NAN).partial_cmp(&1.0), b(-0.0f64).total_cmp(&0.0)); println!("{:x} {:x}", b(1.5f64).to_bits(), b(-0.0f32).to_bits()); println!("{:?} {:?} {:?}", "1e3".parse::<f64>(), "nan".parse::<f32>().map(|x| x.is_nan()), "x".parse::<f64>()); println!("{} {}", b(2.0f64).powi(10), b(2.0f64).mul_add(3.0, 4.0)); println!("{} {}", b(5.0f64).clamp(0.0, 1.0), b(-3.0f64).copysign(2.0)); }
}
mod c321 { // F04
#[derive(Debug, Clone, Default)] struct S { a: i32, b: (u8, char), c: Vec<Option<&'static str>> } #[derive(Debug)] struct U; #[derive(Debug)] struct T(f32, U);
pub fn run() { let s = S { a: -5, b: (3, '\n'), c: vec![Some("q\"\t"), None] }; println!("{s:?}"); println!("{s:#?}"); println!("{:#?} {:?}", T(1.0, U), S::default()); println!("{:5}|{:<5}|{:^5}|{:>5}|{:*^7}|{:#06x}|{:#b}|{:+}", 42, 42, 42, 42, 42, 42, 5, 42); println!("{:?} {:?} {:?}", 'é', "é\u{0}\u{200b}\x7f", '\''); println!("{0} {1} {0} {x}", 1, 2, x = 3); println!("{:02x?} {:#?}", [10u8, 255], (1, "a")); println!("{:>8} {:.2} {:>6.2}|", "ab", "abcdef", "abcdef"); println!("{:p}", std::ptr::null::<u8>()); println!("{{}} {:?}", ()); }
}
mod c322 { // L01
use crate::q;
pub fn run() { let a = [1, 2, 3, 4, 5, 6, 7]; println!("{:?} {:?} {:?}", a.get(7), a.get(2..9), a.get(5..)); println!("{:?} {:?}", a.first(), <[i32]>::last(&[])); println!("{:?}", a.chunks(3).collect::<Vec<_>>()); println!("{:?} {:?}", a.chunks_exact(3).remainder(), a.rchunks(3).next()); println!("{:?}", a.windows(3).map(|w| w.iter().sum::<i32>()).collect::<Vec<_>>()); println!("{:?} {:?}", a.split_at(3), a.split(|x| x % 3 == 0).collect::<Vec<_>>()); println!("{:?} {:?}", a.binary_search(&4), a.binary_search(&9)); println!("{:?} {:?}", a.split_first(), a.split_last_chunk::<2>()); q(|| { a.split_at(8); }); let mut b = a; b.rotate_left(2); b[1..4].reverse(); b.swap(0, 6); println!("{:?}", b); q(|| b.copy_from_slice(&a[..3])); q(|| b.swap(0, 7)); b[..3].fill(0); b.copy_within(4.., 0); println!("{:?}", b); }
}
mod c323 { // L02

pub fn run() { let mut v = vec![5, 3, 8, 1, 9, 2]; v.sort(); println!("{:?}", v); v.sort_by(|a, b| b.cmp(a)); println!("{:?}", v); v.sort_by_key(|x| x % 3); println!("{:?}", v); v.dedup_by_key(|x| *x % 3); println!("{:?}", v); v.extend([1, 1, 2]); v.retain(|x| *x != 1); println!("{:?}", v); println!("{:?} {:?}", v.drain(1..).collect::<Vec<_>>(), v); let mut w = vec![0; 3]; w.resize(5, 7); w.splice(1..2, [8, 9]); println!("{:?} {:?} {:?}", w, w.iter().position(|x| *x == 9), w.contains(&7)); println!("{:?}", [[1, 2], [3, 4]].concat()); println!("{}", ["a", "b"].join("-")); println!("{:?}", w.iter().rev().skip(1).step_by(2).collect::<Vec<_>>()); }
}
mod c324 { // H01

pub fn run() { println!("{:?} {:?} {:?}", (0..5).size_hint(), (0..=5u8).size_hint(), (5..0).size_hint()); println!("{:?} {:?}", [1, 2, 3].iter().filter(|x| **x > 1).size_hint(), "héy".chars().size_hint()); println!("{:?} {:?}", (0..5).chain(0..3).size_hint(), (0..5).zip(0..3).size_hint()); println!("{:?} {:?} {:?}", (0..).size_hint(), (0..9).step_by(4).size_hint(), (0..5).skip(2).take(9).size_hint()); println!("{:?} {:?}", std::iter::repeat(1).size_hint(), std::iter::once(1).size_hint()); println!("{:?} {:?}", (0..3).flat_map(|x| 0..x).size_hint(), [[1, 2], [3, 4]].iter().flatten().size_hint()); println!("{:?}", (0..u64::MAX).chain(0..5).size_hint()); println!("{} {}", vec![1, 2].iter().len(), (0..7).rev().len()); let mut p = (0..3).peekable(); p.peek(); println!("{:?}", p.size_hint()); println!("{:?}", std::iter::from_fn(|| Some(1)).size_hint()); }
}
fn main() {
    std::panic::set_hook(Box::new(|i| { let m = i.payload_as_str().unwrap_or("?"); let l = i.location().unwrap(); println!("panic {}:{} {m}", l.line() * (l.file().ends_with(".rs") as u32), l.column()); }));
    let from: u32 = std::env::args().nth(1).map_or(0, |s| s.parse().unwrap());
    let cs: [(u32, &str, fn()); 15] = [(310, "P03", c310::run), (311, "P04", c311::run), (312, "P05", c312::run), (313, "P06", c313::run), (314, "P07", c314::run), (315, "O01", c315::run), (316, "O02", c316::run), (317, "O03", c317::run), (318, "F01", c318::run), (319, "F02", c319::run), (320, "F03", c320::run), (321, "F04", c321::run), (322, "L01", c322::run), (323, "L02", c323::run), (324, "H01", c324::run)];
    for (n, f, r) in cs { if n >= from { println!("== {n} {f}"); q(r); } }
    println!("== end");
}
