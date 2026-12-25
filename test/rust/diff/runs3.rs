#![allow(arithmetic_overflow, unconditional_panic, warnings)]
fn zz() -> i32 { 42 }
fn q<F: FnOnce()>(f: F) { let _ = std::panic::catch_unwind(std::panic::AssertUnwindSafe(f)); }
mod c325 { // H02
struct C(u32); impl Iterator for C { type Item = u32; fn next(&mut self) -> Option<u32> { if self.0 == 0 { None } else { self.0 -= 1; Some(self.0) } } }
pub fn run() { println!("{:?}", C(3).size_hint()); println!("{:?} {:?} {:?}", C(5).nth(2), C(5).last(), C(5).count()); println!("{:?} {:?}", C(5).min(), C(5).max_by_key(|x| x % 3)); println!("{:?}", C(6).scan(0, |s, x| { *s += x; Some(*s) }).collect::<Vec<_>>()); println!("{:?}", C(6).skip_while(|x| *x > 3).take_while(|x| *x > 0).collect::<Vec<_>>()); println!("{:?}", C(4).partition::<Vec<_>, _>(|x| x % 2 == 0)); println!("{:?} {:?}", C(4).fold(String::new(), |s, x| s + &x.to_string()), C(4).reduce(|a, b| a * 10 + b)); println!("{:?}", C(4).map(|x| if x > 1 { Ok(x) } else { Err(x) }).collect::<Result<Vec<_>, _>>()); println!("{:?} {:?}", C(3).eq([2, 1, 0]), C(3).cmp(C(2))); println!("{:?}", C(3).enumerate().map(|(i, x)| i as u32 * x).unzip_check()); trait U { fn unzip_check(self) -> (Vec<u32>, Vec<u32>); } impl<I: Iterator<Item = u32>> U for I { fn unzip_check(self) -> (Vec<u32>, Vec<u32>) { self.map(|x| (x, x + 1)).unzip() } } println!("{:?}", C(9).try_fold(0u8, |a, x| a.checked_add(x as u8 * 10))); }
}
mod c326 { // S01
use crate::q;
pub fn run() { let s = "héllo wörld"; println!("{} {} {:?}", s.len(), s.chars().count(), s.char_indices().nth(2)); println!("{:?} {:?} {:?}", s.find('w'), s.find("zz"), s.rfind(|c: char| c == 'l')); println!("{:?}", s.split(' ').map(str::to_uppercase).collect::<Vec<_>>()); println!("{} {}", s.replace("l", "L"), s.chars().rev().collect::<String>()); println!("{:?} {:?}", s.split_once('w'), s.bytes().nth(1)); println!("{:?}", " a  b ".split_whitespace().chain(" a  b ".split(' ')).collect::<Vec<_>>()); println!("{:?} {:?}", "x=1;y".trim_end_matches('y'), "abc".strip_prefix("ab")); let mut t = String::from("abc"); t.insert(1, 'é'); println!("{t} {}", t.capacity() >= 3); println!("{:?}", t.pop()); q(|| { t.remove(2); }); println!("{t:?}"); println!("{:?}", "a\nb\r\nc".lines().collect::<Vec<_>>()); println!("{} {}", "ab" < "b", "Zebra".cmp("apple") as i8); println!("{:?}", "1,2,x".split(',').map(|x| x.parse::<u8>()).collect::<Vec<_>>()); }
}
mod c327 { // M01
use std::collections::*;
pub fn run() { let mut m = BTreeMap::new(); for w in "a b a c b a".split(' ') { *m.entry(w).or_insert(0) += 1; } println!("{:?} {:?} {:?}", m, m.first_key_value(), m.range("b"..).count()); let mut h = HashMap::new(); h.insert(1, "x"); println!("{:?}", h.insert(1, "y")); println!("{:?}", h.get(&1)); println!("{:?}", h.remove(&2)); let s: BTreeSet<_> = [3, 1, 2].into(); let t: BTreeSet<_> = [2, 3, 4].into(); println!("{:?} {:?}", s.intersection(&t).collect::<Vec<_>>(), &s - &t); let mut q = VecDeque::from([1, 2]); q.push_front(0); q.rotate_left(1); println!("{:?} {:?}", q, q.iter().rev().next()); let mut b = BinaryHeap::from([2, 9, 4]); println!("{:?}", b.pop()); println!("{:?}", b.peek()); println!("{:?}", b.into_sorted_vec()); }
}
mod c328 { // X01
use crate::q;
pub fn run() { q(|| { vec![1].remove(3); }); let mut v = vec![1]; q(move || { v.remove(4); }); }
}
mod c329 { // X02
use crate::q; use std::hint::black_box as b;
pub fn run() { let mut a = [250u8, 1]; q(|| { a[0] += b(5); a[0] += b(1); }); q(|| { let mut i = 0; a[{ i += 1; i }] += b(255); }); }
}
mod c330 { // X03
#[track_caller] fn w() -> u32 { std::panic::Location::caller().line() }
pub fn run() { let f: fn() -> u32 = w; println!("{}", f() > 0); }
}
mod c331 { // X04

pub fn run() { println!("{:?}", " a  b ".split_whitespace().chain(" a  b ".split(' ')).collect::<Vec<_>>()); }
}
mod c332 { // X05
use crate::q;
pub fn run() { q(|| assert_eq!(1, 2, "msg {}", 3)); }
}
mod c333 { // X06
#[repr(C)] struct R { a: u8, b: u32 }
pub fn run() { println!("{}", std::mem::offset_of!(R, b)); }
}
mod c334 { // X07

pub fn run() { let w = vec![1, 2]; println!("{:?}", w.iter().position(|x| *x == 2)); }
}
mod c335 { // X08

pub fn run() { println!("{:?} {:?}", [1, 2].iter().filter(|x| **x > 1).size_hint(), (0..5).size_hint()); }
}
mod c336 { // X09

pub fn run() { let d: &dyn std::fmt::Debug = &5u64; println!("{:?}", d); }
}
mod c337 { // X10
trait T { #[track_caller] fn a(&self) -> (u32, u32); fn b(&self) -> (u32, u32); } struct S; impl T for S { fn a(&self) -> (u32, u32) { let l = std::panic::Location::caller(); (l.line(), l.column()) } #[track_caller] fn b(&self) -> (u32, u32) { let l = std::panic::Location::caller(); (l.line(), l.column()) } }
pub fn run() { let d: &dyn T = &S; println!("{:?} {:?} {:?} {:?}", d.a(), d.b(), S.a(), S.b()); let f: fn(&S) -> (u32, u32) = S::b; let g: for<'a> fn(&'a (dyn T + 'static)) -> (u32, u32) = <dyn T as T>::a; println!("{:?} {:?}", f(&S), g(&S)); }
}
mod c338 { // X11
use crate::q; #[track_caller] pub fn w<A: std::fmt::Debug>(a: A) -> A { let l = std::panic::Location::caller(); println!("{:?} {} {}", a, l.line(), l.column()); a }
pub fn run() { let f: fn(u8) -> u8 = w; let g: fn(&'static str) -> &'static str = w::<&str>; println!("{} {}", f(3), g("q")); println!("{:?}", [1u8, 2].into_iter().map(w).collect::<Vec<_>>()); let u: fn(Option<u8>) -> u8 = Option::unwrap; q(move || { u(None); }); q(|| { [None::<u8>].into_iter().map(Option::unwrap).count(); }); }
}
mod c339 { // X12
#[derive(Debug, Clone)] struct N(u8); impl Drop for N { fn drop(&mut self) { print!("~{} ", self.0); } } fn seen<T: std::fmt::Debug>(t: T) -> T { print!("{:?} ", t); t }
pub fn run() { println!("{:?}", vec![1u8, 2, 3].into_iter().map(seen).zip(vec![4u8, 5].into_iter().map(seen)).collect::<Vec<_>>()); println!("{:?}", vec![N(1), N(2), N(3)].into_iter().map(seen).zip(vec![N(4), N(5)].into_iter().map(seen)).map(|(a, b)| a.0 + b.0).collect::<Vec<_>>()); println!("{:?}", [1, 0, 2].split(|x| *x == 0).rev().collect::<Vec<_>>()); }
}
fn main() {
    std::panic::set_hook(Box::new(|i| { let m = i.payload_as_str().unwrap_or("?"); let l = i.location().unwrap(); println!("panic {}:{} {m}", l.line() * (l.file().ends_with(".rs") as u32), l.column()); }));
    let from: u32 = std::env::args().nth(1).map_or(0, |s| s.parse().unwrap());
    let cs: [(u32, &str, fn()); 15] = [(325, "H02", c325::run), (326, "S01", c326::run), (327, "M01", c327::run), (328, "X01", c328::run), (329, "X02", c329::run), (330, "X03", c330::run), (331, "X04", c331::run), (332, "X05", c332::run), (333, "X06", c333::run), (334, "X07", c334::run), (335, "X08", c335::run), (336, "X09", c336::run), (337, "X10", c337::run), (338, "X11", c338::run), (339, "X12", c339::run)];
    for (n, f, r) in cs { if n >= from { println!("== {n} {f}"); q(r); } }
    println!("== end");
}
