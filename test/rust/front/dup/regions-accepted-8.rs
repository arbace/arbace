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
fn main() {}
