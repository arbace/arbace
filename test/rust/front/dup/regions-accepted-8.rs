//# regions-accepted-8
// rf: bodies
// rf: lines
#![allow(warnings)]
// opaque types compared: one that another hides, through several functions, with a lifetime of the function's own arguments in its bound
fn both<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T]) -> impl Iterator<Item = (&'a str, &'b T)> { v.iter().map(String::as_str).zip(w) }
fn o1<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T]) -> impl Iterator<Item = (&'a str, &'b T)> { both(v, w) }
fn o2<'a, 'b>(v: &'a [String], w: &'b [u8]) -> impl Iterator<Item = (&'a str, &'b u8)> { let x = both(v, w); x }
struct Hold<I>(I);
fn o3<'a, 'b>(v: &'a [String], w: &'b [u8]) -> Hold<impl Iterator<Item = (&'a str, &'b u8)>> { Hold(both(v, w)) }
fn o4<'a, 'b>(v: &'a [String], w: &'b [u8]) -> Vec<Box<dyn Iterator<Item = (&'a str, &'b u8)> + 'b>> where 'a: 'b { vec![Box::new(both(v, w))] }
fn o5(w: &[u8]) -> usize { let mut s = vec![String::from("a")]; let mut keep = Vec::new(); let n = both(&s, w).map(|x| { keep.push(x.1); 1 }).count(); s.push(String::new()); n + keep.len() }
fn three<'a, 'b, 'c, T: 'b + 'c>(v: &'a [String], w: &'b [T], z: &'c [T]) -> impl Iterator<Item = (&'c T, &'a str, &'b T)> + use<'a, 'b, 'c, T> { z.iter().zip(v).zip(w).map(|((a, b), c)| (a, b.as_str(), c)) }
fn o6<'a, 'b, 'c>(v: &'a [String], w: &'b [u8], z: &'c [u8]) -> impl Iterator<Item = (&'c u8, &'a str, &'b u8)> { three(v, w, z) }
fn o7(w: &[u8]) -> usize { let mut t = vec![1u8]; let mut s = vec![String::new()]; let a = three(&s, w, &t).count(); t.push(1); s.clear(); a }
trait Tr<'b> { fn t(&self) -> &'b str; }
#[derive(Clone)] struct Nm<'n>(&'n str); impl<'n> Tr<'n> for Nm<'n> { fn t(&self) -> &'n str { self.0 } }
fn p1<'a, 'b, T: 'b>(v: &'a [T], w: &'b [T]) -> impl Iterator<Item = &'a T> + 'b where 'a: 'b { let n = w.len(); v.iter().take(n) }
fn p2<'a, T: 'a>(v: &'a [T]) -> impl Iterator<Item = &'a T> + Clone + 'a { v.iter() }
fn p3<'a, 'b, T: 'b>(v: &'a [T], w: &'b [T]) -> impl Iterator<Item = &'a T> + 'b where 'a: 'b { p1(v, w) }
fn p4<'a, T: 'a>(v: &'a [T]) -> impl Iterator<Item = &'a T> + Clone + 'a { let x = p2(v); let y = x.clone(); y.chain(x) }
fn p5<'a, 'b, T: 'b>(v: &'a [Vec<T>], w: &'b [T]) -> impl Iterator<Item = impl Iterator<Item = &'a T>> { v.iter().map(|x| x.iter()) }
fn p6<'a, 'b, T: 'b>(v: &'a [Vec<T>], w: &'b [T]) -> impl Iterator<Item = impl Iterator<Item = &'a T>> { p5(v, w) }
fn p7<'a, 'b, T: 'b>(v: &'a [Vec<T>], w: &'b [T]) -> impl Iterator<Item = &'a T> { p6(v, w).flatten() }
fn p8<'a, 'b, T: 'b>(v: &'a [Vec<T>], w: &'b [T]) -> impl Iterator<Item = &'a T> { let r = p7(v, w); r }
fn q1<'a, 'b: 'a, T: Tr<'b>>(v: &'a [T]) -> impl Iterator<Item = &'b str> + use<'a, 'b, T> { v.iter().map(|x| x.t()) }
fn q2<'a, 'b: 'a, T: Tr<'b>>(v: &'a [T]) -> impl Iterator<Item = &'b str> + use<'a, 'b, T> { q1(v) }
fn q3<'a, 'b: 'a>(v: &'a [Nm<'b>]) -> impl Iterator<Item = &'b str> + use<'a, 'b> { q2(v) }
fn q4<'b>(s: &'b str) -> Vec<&'b str> { let v = vec![Nm(s), Nm(s)]; let r = q3(&v).collect(); drop(v); r }
fn q5<'a, 'b, T: 'a>(v: &'a [T], n: &'b usize) -> impl Iterator<Item = &'a T> + use<'a, T> { let n = *n; v.iter().skip(n) }
fn q6<'a, T: 'a>(v: &'a [T]) -> impl Iterator<Item = &'a T> { let n = 1; q5(v, &n) }
fn q7<'a, 'b: 'a, T: Tr<'b> + Clone + 'a>(t: &'a T) -> impl Fn(usize) -> &'b str + Clone + 'a { move |n| t.t() }
fn q8<'a, 'b: 'a, T: Tr<'b> + Clone + 'a>(t: &'a T) -> impl Fn(usize) -> &'b str + 'a { let f = q7(t); let g = f.clone(); move |n| if n > 0 { f(n) } else { g(n) } }
fn q9<'b>(s: &'b str) -> &'b str { let t = Nm(s); let f = q8(&t); f(1) }
struct Bx<'k, K> { k: &'k [K] } impl<'k, K: PartialEq + 'k> Bx<'k, K> { fn it<'s, 'q>(&'s self, q: &'q K) -> impl Iterator<Item = (&'q K, &'k K)> + use<'s, 'q, 'k, K> { self.k.iter().filter(move |x| *x == q).map(move |x| (q, x)) } fn fst<'q>(&self, q: &'q K) -> Option<&'k K> { self.it(q).next().map(|x| x.1) } }
fn r1(v: &mut Vec<Vec<u8>>, w: &[u8]) -> usize { let n = p8(v, w).count(); v.push(vec![]); let m = p3(v, v).count(); v.clear(); n + m }
mod held {
    fn ev<'a>(v: &'a [i32]) -> impl Iterator<Item = &'a i32> + Clone { v.iter() }
    fn st(v: &[i32]) -> impl Iterator<Item = i32> + 'static { let n = v.len() as i32; 0..n }
    fn r1(v: &[i32]) -> impl Iterator<Item = i32> + 'static { st(v) }
    fn r2() -> usize { let w = vec![1]; let i = st(&w); drop(w); i.count() }
    fn us(v: &[i32]) -> impl Iterator<Item = i32> + use<> { let n = v.len() as i32; 0..n }
    fn r3() -> impl Iterator<Item = i32> { let w = vec![1]; us(&w) }
    fn r4() -> impl Iterator<Item = i32> + 'static { let w = vec![1]; us(&w) }
    fn bo<'a, 'b>(v: &'a [i32], w: &'b i32) -> impl Iterator<Item = &'a i32> + 'a where 'b: 'a { v.iter().chain(Some(w)) }
    fn r5<'a>(v: &'a [i32], w: &'a i32) -> impl Iterator<Item = &'a i32> + 'a { bo(v, w) }
    fn w5<'a, 'b>(v: &'a [i32], w: &'b i32) -> impl Iterator<Item = &'a i32> + use<'a> where 'b: 'a { bo(v, w) }
    fn r6<'a, 'b>(v: &'a [i32], w: &'b i32) -> Box<dyn Iterator<Item = &'a i32> + 'a> where 'b: 'a { Box::new(bo(v, w)) }
    fn r7<'b>(v: &'b [i32]) -> impl Iterator<Item = &'b i32> { let w = vec![1]; let n = ev(&w).count(); ev(v).chain(ev(v)).take(n) }
    struct S(Vec<i32>);
    impl S { fn i(&self) -> impl Iterator<Item = &i32> { self.0.iter() } fn b(&mut self) -> usize { let mut n = 0; for x in self.i() { n += *x as usize; } self.0.push(1); n } }
}
// an opaque type beside the function's own, out of its own call (acd0)
mod own {
    use super::both;
    fn pipe<'a>(v: &'a [String]) -> impl Iterator<Item = &'a str> + 'a { v.iter().map(String::as_str) }
    fn rec<'a>(v: &'a [String], n: u8) -> impl Iterator<Item = &'a str> + 'a { let mut x = pipe(v); if n > 0 { x = rec(v, n - 1); } x }
    fn rec3<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T], n: u8) -> impl Iterator<Item = (&'a str, &'b T)> { let r = both(v, w); if n > 0 { return rec3(v, w, n - 1); } r }
    fn rec4<'a>(v: &'a [String], n: u8) -> impl Iterator<Item = &'a str> { if n > 0 { let s = vec![String::from("a")]; let c = rec4(&s, n - 1).count(); } v.iter().map(String::as_str) }
    fn rec5<'a, 'b, T: 'b>(v: &'a [String], w: &'b [T], n: u8) -> impl Iterator<Item = (&'a str, &'b T)> { let mut x = both(v, w); if n > 0 { x = rec5(v, w, n - 1); } x }
}
// a projection that a clause or an impl makes a type without a lifetime (acd0)
mod projected {
    use std::fmt::Debug;
    trait Tr<'x> { type O; fn get(&self, s: &'x str) -> Self::O; }
    fn wrap<T: Debug>(t: T) -> impl Debug { t }
    fn g1<T: for<'x> Tr<'x, O = u32>>(t: T) -> impl Debug { let s = String::new(); t.get(&s) }
    fn g2<T: for<'x> Tr<'x, O = u32>>(t: T) -> impl Debug { let s = String::new(); wrap(t.get(&s)) }
    struct Z; impl<'x> Tr<'x> for Z { type O = u8; fn get(&self, s: &'x str) -> u8 { 1 } }
    fn g3() -> impl Debug { let s = String::new(); Z.get(&s) }
    fn g4() -> impl Debug { let s = String::new(); wrap(Z.get(&s)) }
    fn ob<'x, T: Tr<'x>>(t: &T, s: &'x str) -> T::O { t.get(s) }
    fn g5<T: for<'x> Tr<'x, O = u32>>(t: T) -> impl Debug { let s = String::new(); ob(&t, &s) }
    fn g6() -> impl Debug { let s = String::new(); wrap(ob(&Z, &s)) }
    fn mk<'x, T: Tr<'x>>(t: &T, s: &'x str) -> Option<T::O> { Some(t.get(s)) }
    fn g7<T: for<'x> Tr<'x, O = u32>>(t: T) -> impl Iterator<Item = u32> { let s = String::new(); mk(&t, &s).into_iter() }
    fn g8<T: for<'x> Tr<'x, O = u32>>(t: T) -> impl Iterator<Item = impl Debug> { let s = String::new(); mk(&t, &s).into_iter().map(|x| wrap(x)) }
}
fn main() {}
