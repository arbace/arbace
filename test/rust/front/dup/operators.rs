// rust-deref-item-1225: the types operators, indexing and `*` see: an associated type an opaque type, a bound or a trait object tells; an operator owed by
// the body's end; a write through a type without DerefMut or IndexMut; a bound's other arguments; a parameter's associated type; rustc 1.99.1's answers
//# operators-accepted
// rf: bodies
// rf: lines
#![allow(warnings)]
mod opaque_item {
fn i(v: &[i32]) -> impl IntoIterator<Item = &i32> { v } fn a(v: &[i32]) -> i32 { let mut t = 0; for x in i(v) { t += *x; } t }
}
mod opaque_deref {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn d(v: &i32) -> impl Deref<Target = i32> { v } fn a(v: &i32) -> i32 { let x = *d(v); x + *d(v) } fn s(v: &str) -> impl Deref<Target = str> { v } fn b(v: &str) -> usize { s(v).len() + (*s(v)).len() }
}
mod bound_item {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn a<I>(i: I) -> i32 where I: IntoIterator, I::Item: Deref<Target = i32> { let mut t = 0; for x in i { t += *x; if *x > 3 { t -= 1; } } t } fn b<'a, I: IntoIterator<Item = &'a i32>>(i: I) -> i32 { let mut t = 0; for x in i { t += *x; t += x; if *x == 1 { t += x.abs(); } } t } fn c<I: Iterator>(mut i: I) -> usize where I: Iterator<Item = String> { let x = i.next().unwrap(); x.len() + (*x).len() }
}
mod object_item {
use std::{ops::*, fmt::Debug, collections::HashMap}; trait T { type O: Deref<Target = i32>; fn o(&self) -> Self::O; } fn a(t: &dyn T<O = Box<i32>>) -> i32 { *t.o() + t.o().abs() } fn b(t: &dyn T<O = &'static i32>) -> i32 { let x = t.o(); *x } fn c<X: T>(x: X) -> i32 { *x.o() } fn d(b: Box<dyn Iterator<Item = &'static i32>>) -> i32 { let mut t = 0; for x in b { t += *x; } t }
}
mod item_patterns {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn p<'a>(v: &'a [(i32, String)]) -> impl IntoIterator<Item = &'a (i32, String)> { v } fn a(v: &[(i32, String)]) -> usize { let mut t = 0; for (n, s) in p(v) { t += *n as usize + s.len(); } for x in p(v) { t += x.1.len(); if x.0 == 1 && x.0 < 2 { t *= 2; } match x { (0, _) => t += 1, (_, s) => t += s.len() } } t }
}
mod item_operators {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn n() -> impl IntoIterator<Item = i32> { [1] } fn a() -> i32 { let mut t = 0; for x in n() { t += x; t = t - x * 2; if x == 1 || x > 3 { t = -x; } let y = x as i64; let z = !x; t <<= x; t += [1, 2][x as usize]; } t } fn m<'a>(s: &'a str) -> impl IntoIterator<Item = Result<&'a str, String>> { vec![Ok(s)] } fn b(s: &str) -> Result<usize, String> { let mut t = 0; for x in m(s) { t += x?.len(); } Ok(t) }
}
mod item_index {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn f(v: &[Vec<i32>]) -> impl IntoIterator<Item = &Vec<i32>> { v } fn a(v: &[Vec<i32>]) -> i32 { let mut t = 0; for x in f(v) { t += x[0]; for y in x { t += y; } t += x.iter().sum::<i32>(); let [a, ..] = x[..] else { continue }; t += a; } t } fn g() -> impl IntoIterator<Item = Box<dyn Fn(i32) -> i32>> { vec![] } fn b() -> i32 { let mut t = 0; for k in g() { t += k(t); } t }
}
mod deref_mut {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn d(b: Box<i32>) -> impl DerefMut<Target = i32> { b }
fn a() -> i32 { let mut x = d(Box::new(1)); *x = 5; *x += 2; let r = &mut *x; *r += 1; *x }
fn v() -> impl DerefMut<Target = Vec<i32>> { Box::new(vec![1, 2]) }
fn b() -> i32 { let mut x = v(); x.push(3); x[0] = 4; (*x)[1] += 1; let s = &x[..]; s.len() as i32 + x[0] }
struct S { n: u8, t: (u16, u8) } fn s() -> impl DerefMut<Target = S> { Box::new(S { n: 1, t: (2, 3) }) }
fn c() -> u8 { let mut x = s(); x.n = 2; x.t.0 += 1; (*x).n + x.t.1 }
}
mod item_bounds {
use std::{ops::*, fmt::Debug, collections::HashMap}; trait T { type I: IntoIterator<Item = Self::E>; type E: Add<Output = Self::E> + Copy + PartialOrd + Default + AddAssign; fn i(&self) -> Self::I; }
fn a<X: T>(x: X) -> X::E { let mut t = X::E::default(); for e in x.i() { if e > t { t = e + t; } t += e; } t }
fn b<X>(x: X) -> i32 where X: T<E = i32> { let mut t = 0; for e in x.i() { t += e * 2; if e == 1 { t -= e; } } t }
fn c(x: impl T<E = u8>) -> usize { let mut n = 0; for e in x.i() { n += e as usize; n <<= e; } n }
fn d<X: T>(x: X) -> i64 where X::E: Into<i64> { let mut t = 0; for e in x.i() { t += e.into(); } t }
}
mod index_bounds {
use std::{ops::*, fmt::Debug, collections::HashMap}; trait N { type O; fn o(&self) -> Self::O; } trait M: N<O = Vec<u8>> { type P: Index<usize, Output = i32>; fn p(&self) -> Self::P; }
fn a(x: &dyn M<P = Vec<i32>>) -> i32 { x.p()[0] + x.o().len() as i32 + x.o()[1] as i32 }
fn b<X: M>(x: &X) -> i32 { let p = x.p(); let q = p[0] + p[1]; for b in x.o() { if b == 2 { return b as i32; } } -q }
fn c<X: M>(x: &X) -> i32 where X::P: Deref<Target = [i32]> { let p = x.p(); let mut t = 0; for i in p.iter() { t += *i; } t + p.len() as i32 + (*p).len() as i32 }
}
mod opaque_pairs {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn m<'a>(h: &'a HashMap<String, u32>) -> impl IntoIterator<Item = (&'a String, &'a u32)> { h }
fn a(h: &HashMap<String, u32>) -> u32 { let mut t = 0; for (k, v) in m(h) { t += *v + k.len() as u32; if *v > 1 && k == "a" { t += v; } } t }
fn s() -> impl IntoIterator<Item = String, IntoIter = std::vec::IntoIter<String>> { vec![String::new()] }
fn b() -> usize { let mut i = s().into_iter(); let n = i.as_slice().len(); let x = i.next().unwrap(); n + x.len() + i.len() }
fn c() -> String { let mut o = String::new(); for x in s() { o += &x; o.push_str(&x); if x < o { o = x + "b"; } } o }
fn e() -> Vec<String> { s().into_iter().map(|x| x + "c").filter(|x| *x != "d").collect() }
}
mod opaque_operators {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn f() -> impl Fn(u8) -> Option<(u8, String)> { |n| Some((n, String::new())) }
fn a() -> usize { let g = f(); let (n, s) = g(1).unwrap(); if let Some((k, t)) = g(n + 1) { return t.len() + k as usize; } s.len() }
#[derive(Clone, Copy, PartialEq, PartialOrd)] struct X(u16); impl Add<u8> for X { type Output = u16; fn add(self, o: u8) -> u16 { self.0 + o as u16 } } impl Neg for X { type Output = i32; fn neg(self) -> i32 { 1 } } impl Not for X { type Output = bool; fn not(self) -> bool { true } }
fn u() -> impl Add<u8, Output = u16> + Neg<Output = i32> + Not<Output = bool> + Copy + PartialOrd { X(3) }
fn b() -> i32 { let x = u(); let y = x + 1; let z = -x; if !x && x == x && x <= x { return z - 1; } (y + 1) as i32 + -x }
}
mod opaque_nested {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn it(v: &mut Vec<u8>) -> impl IntoIterator<Item = &mut u8> { v } fn a(v: &mut Vec<u8>) { for x in it(v) { *x += 1; *x = *x * 2; if *x > 4 { *x -= 1; } } }
fn n(v: Vec<Vec<u8>>) -> impl IntoIterator<Item = impl IntoIterator<Item = u8>> { v } fn b() -> u32 { let mut t = 0; for r in n(vec![]) { for x in r { t += x as u32; let k = x + 1; t |= k as u32; } } t }
fn o() -> impl IntoIterator<Item = impl Deref<Target = i32>> { vec![Box::new(1)] } fn c() -> i32 { let mut t = 0; for r in o() { t += *r; t += r.abs(); } t }
fn w(v: &[u8]) -> impl IntoIterator<Item = &[u8]> { v.chunks(2) } fn d(v: &[u8]) -> u8 { let mut t = 0; for c in w(v) { t += c[0]; if let [a, b] = c { t += a * b; } t += c[..1][0]; } t }
}
mod operators {
use std::{ops::*, fmt::Debug}; use std::{collections::*, time::*, borrow::Cow, rc::Rc, num::Wrapping, path::*, cmp::*};
fn a(d: Duration, i: Instant, s: &str, o: &String, c: Cow<str>, v: Vec<u8>) -> bool { let e = i + d * 2; let f = d / 3 + d; let mut g = d; g += f; g *= 2; let z = e - i > g; c == s || s == c || c == *o || *o == s || o == s || v == [1u8, 2] || v == b"ab" || &v[..] == b"ab" || z || v == &[1u8][..] }
fn b(x: &i32, y: &i32) -> i32 { let mut t = 1; t += x; t += *y; t <<= 2u8; t -= x * y; let u = 1 + x; let w = x - 1; t = t % x & y | 1 ^ x; t << x >> 1u64 }
fn c(x: f32, y: &f64) -> f64 { let mut t = 0.0; t += y; t *= 2.0 * y; t = 1.0 / y - t; -y + t + (x * 2.0) as f64 }
fn d(mut s: String, t: &String, c: char) -> String { s += t; s += &c.to_string(); s += "a"; s = s + t + "b" + &t[1..]; s }
fn e(mut x: Wrapping<u8>, a: HashSet<i32>, b: HashSet<i32>) -> usize { x += 1; x += Wrapping(2); x = x + Wrapping(3) * x; let c = &a | &b; let d = &c & &a; (&d - &b).len() + (&a ^ &b).len() + x.0 as usize }
fn f(x: Option<&str>, y: Rc<str>, p: &Path, q: PathBuf, r: Reverse<i32>, n: *const u8, m: *mut u8, k: fn(u8)) -> bool { x == Some("a") || &*y == "b" || p == q || q == p || r < Reverse(2) || n == m || n.is_null() || k == k || (1, 'a') < (2, 'b') || [1, 2] == [2, 1] || Some(1) > None || x == None || () == () }
fn g<T: Copy + Add<Output = T> + Mul<T, Output = T> + PartialEq + Default>(v: &[T], k: T) -> T { let mut t = T::default(); for &x in v { t = t + x * k; } if t == k { t } else { t + t } }
fn h<T>(a: T, b: &T) -> T where for<'x> &'x T: Sub<&'x T, Output = T>, T: AddAssign + PartialOrd<T> { let mut c = &a - b; c += &c - &a; if c > a { c } else { a } }
fn i<T: Into<f64> + Copy>(v: &[T]) -> f64 { let mut s = 0.; for x in v { s += (*x).into(); } let m: f64 = v.iter().map(|&x| x.into()).sum(); s / m * 2. }
fn j() -> u64 { let f = |a: u64, b: u64| a + b; let g = |x: u64, y| x * y; let mut n = 0; let mut h = |k| n += k; h(3u64); f(1, 2) + g(3, 4) + n }
fn k(v: &mut [u8], w: &[u8]) -> bool { v[0] += w[1]; v[1] ^= w[0] & !w[1]; for (a, b) in v.iter_mut().zip(w) { *a ^= b; *a |= *b; } v == w || w == v || v == [1, 2] || *w == [3] }
fn l(v: &mut Vec<u8>) -> bool { let mut p = Box::new(vec![1, 2]); let mut a = [1, 2]; let q = &raw mut a; let r = p.as_ptr() == p.as_mut_ptr(); let s = v.as_ptr() == v.as_mut_ptr() || v.as_ptr() < v.as_mut_ptr(); let mut n = 1; let t: *const _ = &n; r || s || t == &raw mut n || &raw const a == q || Some(1) == Some(n) || (1, 2) == (n, 2) || &a[..] == &[1, 2] || &a == &[1, 2] }
}
mod bound_arguments {
use std::{ops::*, rc::Rc, collections::HashMap, fmt::Debug, cell::{Ref, RefMut, RefCell}, sync::{Arc, Mutex}}; use std::{hash::Hash, borrow::Borrow, collections::*, any::Any};
fn p<T: PartialEq<u8> + PartialEq<u16>>(x: T) -> bool { x == 1u8 || x == 2u16 } fn q<T: PartialEq>(x: T, y: &T) -> bool { x == *y && p2(x) } fn p2<T: PartialEq<T>>(x: T) -> bool { true }
fn f1<T: for<'a> Fn(&'a str) -> &'a str>(x: T) -> usize { f2(&x) + f3(x) } fn f2(x: &dyn Fn(&str) -> &str) -> usize { x("a").len() } fn f3<T>(x: T) -> usize where T: Fn(&str) -> &str { x("b").len() }
trait Sup<A> { fn s(&self, a: A) -> A; } trait Sub1: Sup<u8> + Sup<<Self as Sub1>::Z> { type Z: Default; } fn g1<T: Sub1>(x: &T) -> u8 { g2(x); g3::<T, T::Z>(x); g2(x) } fn g2<T: Sup<u8>>(x: &T) -> u8 { x.s(1) } fn g3<T: Sup<Q>, Q: Default>(x: &T) -> Q { x.s(Q::default()) }
fn h1<K: Hash + Eq + Borrow<Q>, Q: Hash + Eq + ?Sized, V: Clone>(m: &HashMap<K, V>, q: &Q) -> Option<V> { m.get(q).cloned() } fn h2<K: Borrow<str> + Hash + Eq>(m: HashMap<K, i32>) -> Option<i32> { m.get("a").copied() }
fn i1<E: From<std::io::Error> + From<std::fmt::Error>>(a: Result<u8, std::io::Error>, b: Result<u8, std::fmt::Error>) -> Result<u8, E> { Ok(a? + b?) }
fn j1<T: Mul<Output = T> + Add<Output = T> + Copy + Mul<f32, Output = T>>(a: T, b: T) -> T { a * b + a * 2.0 * b } fn k1<T: AsRef<[u8]> + AsRef<str>>(x: T) -> usize { let a: &str = x.as_ref(); let b: &[u8] = x.as_ref(); k2::<str, T>(&x) + a.len() + b.len() } fn k2<A: ?Sized, T: AsRef<A>>(x: &T) -> usize { 1 }
fn l1<I>(i: I) -> Vec<I::Item> where I: IntoIterator, Vec<I::Item>: Extend<I::Item>, I::Item: PartialEq<I::Item> + Clone { let mut v = vec![]; for x in i { if v.contains(&x) || v.last() == Some(&x) { continue; } v.push(x.clone()); } v }
fn m1(k: fn(u8) -> u8, j: fn(u8) -> u8) -> bool { let mut h = HashSet::new(); h.insert(k); format!("{:?}", k); k == j && k < j && [k].contains(&j) && Some(k) == Some(j) }
fn n1(mut m: BTreeMap<u8, Vec<u8>>, mut v: VecDeque<u8>, mut s: String, r: &RefCell<Vec<Vec<u8>>>) { v[0] = 1; v[1] += 2; r.borrow_mut()[0][1] = 3; r.borrow_mut()[0].push(1); *r.borrow_mut() = vec![]; m.get_mut(&1).unwrap()[0] = 1; s[..1].make_ascii_uppercase(); if let Some(x) = m.get_mut(&2) { *x = vec![]; x[0..2][1] = 1; } }
fn o1<T: DerefMut<Target = Vec<u8>>, U: IndexMut<usize, Output = u8>>(mut t: T, mut u: U) { t.push(1); t[0] = 1; *t = vec![]; u[0] = 1; u[1] += 1; let r = &mut u[2]; *r = 1; }  fn o3(m: &Mutex<(u8, String)>) { let mut g = m.lock().unwrap(); g.0 = 1; g.1.push('a'); let (a, b) = &mut *g; *a = 2; b.clear(); }
}
mod generic_items {
use std::{ops::*, rc::Rc, fmt::Debug}; trait F { type P<T>: Deref<Target = T>; fn mk<T>(t: T) -> Self::P<T>; }
struct B; impl F for B { type P<T> = Box<T>; fn mk<T>(t: T) -> Box<T> { Box::new(t) } } struct R; impl F for R { type P<T> = Rc<T>; fn mk<T>(t: T) -> Rc<T> { Rc::new(t) } }
fn a<A: F>() -> u8 { *A::mk(3u8) } fn b<A: F>() -> u8 { let x = A::mk(3u8); *x + A::mk(4u8).wrapping_add(1) } fn c() -> u8 { *B::mk(3u8) + *R::mk(4) + *<R as F>::mk(1) }
struct T2<A: F> { l: A::P<i32>, r: A::P<Vec<u8>> } fn d<A: F>(t: &T2<A>) -> i32 { let s = &*t.l; let n: i32 = *t.l; if *t.l == 1 && t.r[0] == 2 { return *s; } n + t.r.len() as i32 + (*t.r).iter().map(|x| *x as i32).sum::<i32>() }
fn e<A: F, X: Copy + Add<Output = X>>(x: X) -> X { let p = A::mk(x); let q = A::mk::<X>(*p); *p + *q }
trait L { type I<'a>: Iterator<Item = &'a u8> where Self: 'a; fn i<'a>(&'a self) -> Self::I<'a>; } impl L for Vec<u8> { type I<'a> = std::slice::Iter<'a, u8>; fn i<'a>(&'a self) -> Self::I<'a> { self.iter() } } fn f<T: L>(t: &T) -> u8 { let mut n = 0; for x in t.i() { n += *x; } while let Some(x) = t.i().next() { return *x; } n }
}
mod item_paths {
use std::{ops::*, rc::Rc, fmt::Debug}; trait V { type O: N; } trait N { const C: u8 = 1; type Q: Default + PartialEq + Debug; fn nm() -> u8; fn q(&self) -> Self::Q; fn new() -> Self; } struct S; impl N for S { type Q = u16; fn nm() -> u8 { 2 } fn q(&self) -> u16 { 3 } fn new() -> S { S } } struct W; impl V for W { type O = S; }
fn a<T: V<O = S>>() -> u8 { T::O::nm() } fn b<T: V>() -> u8 { T::O::nm() + <T::O>::nm() + T::O::C } fn c<T: V>() -> bool { T::O::new().q() == <T::O as N>::Q::default() && T::O::q(&T::O::new()) != Default::default() }
fn d<T>() -> u16 where T: V, T::O: N<Q = u16> { T::O::new().q() + 1 } fn e() -> u8 { <W as V>::O::nm() } fn f<T: V<O = S>>() -> u16 { let s: T::O = S; let S = s; S.q() }
trait Y { type O: N; fn k(&self) -> u8 { Self::O::nm() } } impl Y for u8 { type O = S; fn k(&self) -> u8 { Self::O::nm() + <Self as Y>::O::C } }
}
mod object_operators {
use std::{ops::*, fmt::Debug};
fn a(x: &dyn Deref<Target = i32>) -> i32 { **x + x.abs() + (*x).pow(2) }
fn b(x: &dyn Index<u8, Output = i32>, y: Box<dyn Index<&'static str, Output = Vec<u8>>>) -> i32 { x[1u8] + x[2] + y["a"][0] as i32 + y["b"].len() as i32 }
fn c(mut b: Box<dyn IndexMut<u8, Output = u8>>, mut d: Box<dyn DerefMut<Target = Vec<u8>>>) -> u8 { b[1] = 2; b[2] += 1; d.push(1); **d = vec![]; d[0] = 1; let r = &mut **d; r.clear(); b[3] + d[0] }
trait Sup: Deref<Target = String> + Index<u16, Output = u8> { fn s(&self) -> u8; } fn d(x: &dyn Sup, y: Box<dyn Sup>) -> usize { x.len() + (**x).len() + x[1] as usize + y[2] as usize + y.s() as usize + y.is_empty() as usize }
fn e(v: Vec<Box<dyn Deref<Target = str>>>) -> usize { let mut t = 0; for x in &v { t += x.len(); if ***x == *"a" { t += 1; } } for x in v { t += (**x).len(); } t }
}
mod param_items {
use std::{ops::*, fmt::Debug, collections::HashMap, rc::Rc, cell::RefCell, pin::Pin};
fn a<T: Add<Output = T>>(x: T, y: T) -> T { x + y }
fn b<T: Add>(x: T, y: T) -> T::Output { x + y }
fn c<T: Iterator>(mut x: T) -> Option<T::Item> { let y: Option<T::Item> = x.next(); y }
trait Num: Add<Output = Self> + Neg<Output = Self> + Copy {} fn d<T: Num>(x: T) -> T { -(x + x) + x }
fn e<T>(x: T, y: T) -> T where T: Add<T, Output = T> + Mul<Output = T> + Copy { x * y + x }
fn f<'a, T>(x: &'a T, y: &'a T) -> T where &'a T: Add<&'a T, Output = T> { x + y }
fn g<T>(x: &T, y: &T) -> T where for<'a> &'a T: Add<&'a T, Output = T> { x + y }
fn h<I: Iterator<Item = (K, V)>, K: Eq + std::hash::Hash, V>(i: I) -> HashMap<K, V> { let mut m = HashMap::new(); for (k, v) in i { m.insert(k, v); } m }
fn i<I>(i: I) -> Vec<I::Item> where I: IntoIterator, I::Item: Clone { let mut v = vec![]; for x in i { v.push(x.clone()); } v }
trait Tr { type O; type P: From<u8>; fn o(&self) -> Self::O; fn p(&self) -> Self::P { 1u8.into() } fn q(&self) -> (Self::O, Self::P) { (self.o(), self.p()) } }
impl Tr for u8 { type O = String; type P = u32; fn o(&self) -> String { String::new() } fn p(&self) -> u32 { let x: Self::P = 1; x } } fn j<T: Tr<O = u8>>(x: T) -> u8 { let (a, b) = x.q(); a }
trait Sup: Tr<O = i32> { fn s(&self) -> i32 { self.o() + 1 } } fn k<T: Sup>(x: &T) -> i32 { x.o() + x.s() } fn l(x: &dyn Tr<O = u8, P = u8>) -> u8 { x.o() + x.p() }
struct W<I: Iterator> { i: I, n: Option<I::Item> } impl<I: Iterator> Iterator for W<I> { type Item = I::Item; fn next(&mut self) -> Option<I::Item> { let r = self.n.take(); self.n = self.i.next(); r } }
impl<I: Iterator> W<I> { fn n(mut i: I) -> Self { let n = i.next(); W { i, n } } fn peek(&self) -> Option<&I::Item> { self.n.as_ref() } fn t(&mut self) -> Option<<Self as Iterator>::Item> { let x: Option<I::Item> = self.next(); x } }
fn m<T: Tr>(x: T) -> T::O where T::O: Default { if true { x.o() } else { T::O::default() } } fn n<T: Deref<Target = U>, U: Copy>(x: T) -> U { *x } fn o<T: Deref>(x: &T) -> &T::Target { &**x }
fn p<T, U>(x: T) -> U where T: Into<U>, U: Tr<O = T> { x.into() } fn q<T: Tr<O = U>, U: Tr<O = T>>(x: T) -> T { x.o().o() } fn r<A: Tr, B: Tr<O = A::O>>(a: A, b: B) -> A::O { if true { a.o() } else { b.o() } }
fn s<F: Fn(i32) -> R, R>(f: F) -> R { f(1) } fn u<T: Index<usize>>(x: &T) -> &T::Output { &x[1] } fn v<T: Not<Output = bool> + Copy>(x: T) -> bool { !x || !!x }
fn w(x: impl Iterator<Item = impl Add<Output = u8>>) -> u8 { let mut n = 0; for y in x { n = n; } n } fn x(v: &[i32], w: &str, m: &HashMap<String, i32>, i: usize) -> i32 { let c = w[1..].len(); v[i] + v[..i][0] + m["a"] + m[&String::new()] }
fn y(mut p: Pin<Box<i32>>, mut q: Pin<&mut i32>, mut r: Pin<&mut Vec<u8>>) { *p = 1; *q += 1; r.push(1); r[0] = 1; p.as_mut().set(3); } fn z<T: Unpin>(mut p: Pin<&mut T>, x: T) { *p = x; }
}
mod literal_outputs {
use std::{ops::*, rc::Rc, collections::HashMap};
#[derive(Clone, Copy)] struct W<T>(T); impl<T: Add<U>, U> Add<W<U>> for W<T> { type Output = W<T::Output>; fn add(self, o: W<U>) -> Self::Output { W(self.0 + o.0) } }
impl<T: Neg> Neg for W<T> { type Output = W<T::Output>; fn neg(self) -> Self::Output { W(-self.0) } } impl<T> Deref for W<T> { type Target = T; fn deref(&self) -> &T { &self.0 } }
impl<T: Mul<U>, U: Copy> Mul<U> for W<T> { type Output = Vec<T::Output>; fn mul(self, o: U) -> Self::Output { vec![self.0 * o] } }
fn a() -> i32 { (W(1) + W(2)).0 } fn b() { let w = W(1) + W(2); let x = w.0; } fn c() { let w = W(1i32) + W(&3); let x: i32 = w.0; } fn d() -> i32 { (W(W(1)) + W(W(2))).0.0 }
fn e() -> u8 { (-W(1i8)).0 as u8 } fn f() -> i32 { *(W(1) + W(2)) } fn g() -> i32 { (W(2) * 3)[0] } fn g2() -> i32 { (-(W(1) + W(2))).0 } fn g3() -> usize { (W(2) * 3).len() } fn h() -> f64 { (W(1.5) + W(2.5)).0 * 2.0 }
fn i(v: &[u8]) -> u32 { let s = v.iter().map(|&x| W(x as u32)).fold(W(0), |a, b| a + b); s.0 }
}
mod subtrait_items {
fn sw<T>(a: &mut T, b: &mut T) {}
trait It { type Item; fn nx(&mut self) -> Option<Self::Item>;
  fn a<'a, T: 'a>(mut self) where Self: Sized + De<Item = &'a mut T> { while let Some(h) = self.nx() { if let Some(t) = self.nb() { sw(h, t); } } }
  fn b<'a, T: 'a>(mut self) where Self: Sized + It<Item = &'a mut T> { while let Some(h) = self.nx() { if let Some(t) = self.nx() { sw(h, t); } } }
  fn c(mut self) -> i32 where Self: Sized + De<Item = i32> { let x: i32 = self.nx().unwrap(); x + self.nb().unwrap() }
  fn d(mut self) -> i32 where Self: Sized, Self: It<Item = i32> { let x: i32 = self.nx().unwrap(); x } }
trait De: It { fn nb(&mut self) -> Option<Self::Item>; }
fn e<'a, T: 'a, I: DoubleEndedIterator<Item = &'a mut T>>(mut i: I) { while let Some(h) = i.next() { if let Some(t) = i.next_back() { sw(h, t); } } }
fn f<I: ExactSizeIterator<Item = i32>>(mut i: I) -> i32 { let x: i32 = i.next().unwrap(); x + i.next().unwrap() }
trait Sub: Iterator<Item = u8> { fn g(&mut self) -> u8 { let x: u8 = self.next().unwrap(); x } } fn h<S: Sub>(mut s: S) -> u8 { s.next().unwrap() }
trait P { type O; fn o(&self) -> Self::O; } trait Q: P<O = i32> {} fn i<X: Q>(x: X) -> i32 { x.o() } fn j<X>(x: X) -> i32 where X: P, X::O: Into<i32> { x.o().into() }
struct W<I>(I); impl<I: DoubleEndedIterator<Item = u8>> W<I> { fn k(&mut self) -> u8 { let x: Option<u8> = self.0.next(); x.or(self.0.next_back()).unwrap() } }
}
mod ref_mut_params {
fn a<P: FnMut(&i32) -> bool>(ref mut p: P) -> bool { fn g(p: &mut impl FnMut(&i32) -> bool) -> bool { p(&1) } g(p) && g(p) }
fn b<P: FnMut(&i32) -> bool>(ref mut p: P) -> bool { p(&1) }
fn c(ref mut p: i32) { *p += 1; let q = &mut *p; *q = 2; }
fn d<'a>(p: &'a mut impl FnMut(&i32) -> bool, n: &'a mut usize) -> impl FnMut(&i32) -> bool + 'a { move |x| { let r = p(x); *n += r as usize; !r } }
fn e(p: &mut impl FnMut(&i32) -> bool) -> impl FnMut(&i32) -> bool + '_ { move |x| p(x) }
fn f<P: FnMut(&i32) -> bool>(ref mut p: P) { let mut n = 0; fn h<'a>(p: &'a mut impl FnMut(&i32) -> bool, n: &'a mut usize) -> impl FnMut(&i32) -> bool + 'a { move |x| { *n += 1; p(x) } } while h(p, &mut n)(&2) { n += 1; } }
}
fn main() {}
//# operators-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
mod item_wrong {
use std::{ops::*, fmt::Debug}; fn i() -> impl IntoIterator<Item = i32> { [1] }
fn a() { for x in i() { let s: String = x; } } //~ E0308
fn c() { for x in i() { *x; } } //~ E0614
fn d() -> bool { for x in i() { if x == "a" { return true; } } false } //~ E0308
fn e() { for x in i() { let y: u8 = x + 1; } } //~ E0308
}
mod operators_wrong {
use std::{ops::*, fmt::Debug};
fn a<T>(x: T) -> i32 { let mut t = 0; t += x; t } //~ E0277
fn b<T>(x: T) -> i32 { let mut t = 0i32; t += x; t } //~ E0277
fn c<T>(x: T, y: T) { let z = x + y; } //~ E0369
fn d<T>(x: T, y: T) -> bool { x == y } //~ E0369
fn e<T>(mut x: T, y: T) { x += y; } //~ E0368
fn f(x: i32, y: String) { let z = x + y; } //~ E0277
fn h(x: String) -> String { x + 1 } //~ E0308
fn i(mut x: String) { x += 1; } //~ E0308
struct S; fn j(x: S) -> bool { x == S } //~ E0369
fn k(x: S) -> bool { x < S } //~ E0369
fn l(x: Vec<S>, y: Vec<S>) -> bool { x == y } //~ E0369
fn m(x: &i32) -> bool { x == 1 } //~ E0277
fn n(x: u32) -> f32 { x as f32 * 2 } //~ E0277
fn o(x: S) { let y = 1 + x; } //~ E0277
fn p(x: i32) { let y = 1.0 + x; } //~ E0277
fn q<T: Add<Output = T>>(x: T) -> T { x + 1 } //~ E0308
fn r(x: Option<S>) -> bool { x == None } //~ E0369
fn s(x: S) { let y = x & 1; } //~ E0369
fn t(x: bool) { let y = x + x; } //~ E0369
fn u(mut x: [u8; 2]) { x += 1; } //~ E0368
fn v(x: char) { let y = x - 'a'; } //~ E0369
}
mod bounds_wrong {
use std::{ops::*, rc::Rc, collections::HashMap, fmt::Debug, cell::{Ref, RefMut, RefCell}, sync::{Arc, Mutex}};
fn pa<T: PartialEq<u16>>(x: T) {} fn a<T: PartialEq<u8>>(x: T) { pa(x) } //~ E0277
fn pb<T: Into<String>>(x: T) {} fn b<T: Into<Vec<u8>>>(x: T) { pb(x) } //~ E0277
fn pc<T: Fn(u8)>(x: T) {} fn c<T: Fn(u16)>(x: T) { pc(x) } //~ E0277
fn d<T: PartialEq<u8>>(x: T) -> bool { x == 1u16 } //~ E0308
}
mod outputs_wrong {
use std::{ops::*, fmt::Debug, collections::HashMap};
fn a() -> impl IntoIterator<Item = u8> { vec![1u16] } //~ E0271
fn b<I: IntoIterator>(i: I) -> i32 { let mut t = 0; for x in i { t += x; } t } //~ E0277
fn c<I: IntoIterator<Item = String>>(i: I) -> usize { let mut t = 0; for x in i { t += x; } t } //~ E0277
fn d(b: Box<dyn Iterator<Item = u8>>) -> char { for x in b { return x; } 'a' } //~ E0308
}
mod codes_wrong {
use std::ops::*;
fn a(mut x: f32) { x += 1; } //~ E0277
fn b(mut x: i32) { x += 1.0; } //~ E0277
fn c(x: &i32, y: i32) -> bool { x < y } //~ E0308
fn d(x: &i32, y: i32) -> bool { x == y } //~ E0277
fn e(mut x: f64) { x <<= 1; } //~ E0368
fn f(x: f64) -> f64 { x & 1.0 } //~ E0369
fn g(mut x: bool) { x += 1; } //~ E0368
fn i(x: &str, y: String) -> bool { x < y } //~ E0308
fn j(x: Vec<i32>, y: i32) -> bool { x == y } //~ E0277
fn k(x: &mut i32, y: i32) -> bool { x >= y } //~ E0308
}
fn main() {}
//# places-refused
// rf: bodies
// rf: lines
#![allow(warnings)]
mod deref_wrong {
use std::{ops::*, fmt::Debug, collections::HashMap}; fn d(v: &i32) -> impl Deref<Target = i32> { v }
fn a(v: &i32) { let mut x = d(v); *x = 5; } //~ E0594
fn b(v: &i32) -> u8 { *d(v) } //~ E0308
fn c<T: Copy>(t: T) { *t; } //~ E0614
fn e(x: impl Debug) { *x; } //~ E0614
fn f<I: Iterator>(mut i: I) { let x = i.next().unwrap(); *x; } //~ E0614
fn g(v: Box<String>) -> impl Deref<Target = String> { v }
fn h(v: Box<String>) -> String { *g(v) } //~ E0507
}
mod shared_wrong {
use std::{ops::*, rc::Rc, collections::HashMap, fmt::Debug, cell::{Ref, RefMut, RefCell}, sync::{Arc, Mutex}};
fn a(mut x: Rc<i32>) { *x = 5; } //~ E0594
fn b(mut x: Rc<Vec<i32>>) { x.push(1); } //~ E0596
struct S { f: u8, g: Vec<u8> } fn c(mut x: Rc<S>) { x.f = 1; } //~ E0594
fn d(mut x: Rc<i32>) { let r = &mut *x; } //~ E0596
fn e(mut x: Rc<S>) { let r = &mut x.f; } //~ E0596
fn f(mut x: Rc<Vec<i32>>) { x[0] = 1; } //~ E0596
fn g(mut x: HashMap<i32, i32>) { x[&1] = 1; } //~ E0594
fn h(mut x: HashMap<i32, i32>) { let r = &mut x[&1]; } //~ E0596
fn i(x: Ref<S>) { x.g[0] += 1; } //~ E0596
fn j(mut x: Arc<String>) { x.push_str("a"); } //~ E0596
fn k(mut x: impl Index<usize, Output = i32>) { x[0] = 1; } //~ E0594
fn l<T: Deref<Target = i32>>(mut x: T) { *x += 1; } //~ E0594
fn m(mut x: Rc<Rc<i32>>) { **x = 1; } //~ E0594
fn n(mut x: RefMut<Rc<S>>) { x.g.push(1); } //~ E0596
fn o(x: Arc<Mutex<Rc<i32>>>) { **x.lock().unwrap() = 1; } //~ E0594
}
mod object_wrong {
use std::{ops::*, fmt::Debug};
fn a(x: &dyn Debug) { **x; } //~ E0614
fn b(x: &mut dyn Deref<Target = i32>) { **x = 1; } //~ E0594
fn c(x: &mut dyn Index<u8, Output = i32>) { x[1] = 1; } //~ E0594
fn e(x: Box<dyn Deref<Target = i32>>) -> u8 { **x } //~ E0308
fn d(x: &dyn Index<u8, Output = i32>) -> i32 { x["a"] } //~ E0308
}
mod param_items_wrong {
use std::{ops::*, rc::Rc, pin::Pin, marker::PhantomPinned, collections::HashMap};
fn a<T: Add>(x: T, y: T) -> T { x + y } //~ E0308
fn b<T: Iterator>(mut x: T) -> T { x.next().unwrap() } //~ E0308
fn c<T: Neg>(x: T) -> T { -x } //~ E0308
fn d<T: Index<usize>>(x: &T) -> &T { &x[1] } //~ E0308
fn e<T: Add>(x: T, y: T) -> i32 { x + y } //~ E0308
fn f<T: Add>(x: T, y: T) -> u8 { let z: <T as Add>::Output = x + y; z } //~ E0308
fn g<T: Add + Sub + Copy>(x: T, y: T) -> <T as Add>::Output { x - y } //~ E0308
fn h<I: Iterator, J: Iterator>(mut i: I, mut j: J) { let mut x = i.next(); x = j.next(); } //~ E0308
fn i<T: Iterator>(mut x: T) -> Vec<T> { vec![x.next().unwrap()] } //~ E0308
trait Tr { type O; fn o_(&self) -> Self::O; fn p_(&self) -> u8 { self.o_() } } //~ E0308
fn j<T: Tr>(x: T) -> String { x.o_() } //~ E0308
fn k<T: Deref>(x: T) -> T { *x } //~ E0308
fn l(mut p: Pin<Rc<i32>>) { *p = 1; } //~ E0594
fn m(mut p: Pin<&mut PhantomPinned>, mut q: Pin<&i32>) { *p = PhantomPinned; } //~ E0594
fn n(mut q: Pin<&i32>) { *q = 1; } //~ E0594
fn o(v: &Vec<i32>, i: i32) -> i32 { v[i] } //~ E0277
fn p(v: &[i32], i: u8) -> i32 { v[i] } //~ E0277
fn q(v: [i32; 2], i: i64) -> i32 { v[i] } //~ E0277
fn r(v: i32) -> i32 { v[0] } //~ E0608
fn s(v: (i32, i32)) { v[0]; } //~ E0608
fn s2(w: String) { w[0]; } //~ E0277
fn t(m: &HashMap<String, i32>) -> i32 { m[1] } //~ E0308
fn u<T>(v: T) { v["a"]; } //~ E0608
}
fn main() {}
