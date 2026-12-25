//# regions-refused-5
// rf: bodies
// rf: lines
#![allow(warnings)]
// what an opaque type hides holds what an opaque type within it holds; an opaque iterator is its own IntoIter (a29f)
fn ev<'a>(v: &'a [i32]) -> impl Iterator<Item = &'a i32> + Clone { v.iter() }
fn st(v: &[i32]) -> impl Iterator<Item = i32> + 'static { let n = v.len() as i32; 0..n }
fn bo<'a, 'b>(v: &'a [i32], w: &'b i32) -> impl Iterator<Item = &'a i32> + 'a where 'b: 'a { v.iter().chain(Some(w)) }
fn w1<'b>(v: &'b [i32]) -> impl Iterator<Item = &'b i32> { let w = vec![1]; ev(&w) } //~ E0515
fn w2(v: &[i32]) -> impl Iterator<Item = &i32> + 'static { ev(v) } //~ codeless
fn w3() -> impl Iterator<Item = i32> { let w = vec![1]; st(&w) } //~ E0597
fn w4<'a>(v: &'a [i32]) -> impl Iterator<Item = &'a i32> + 'a { let k = 1; bo(v, &k) } //~ E0515
fn w6<'a, 'b>(v: &'a [i32], w: &'b [i32]) -> impl Iterator<Item = &'a i32> + 'b { ev(v) } //~ codeless
fn w7<'b>(v: &'b [i32]) -> Option<impl Iterator<Item = &'b i32>> { let w = vec![1]; Some(ev(&w)) } //~ E0515
fn w8<'b>(v: &'b [i32]) -> impl Iterator<Item = &'b i32> { let w = vec![1]; ev(v).chain(ev(&w)) } //~ E0515
fn x4<'b>(v: &'b [i32]) -> impl Iterator<Item = &'b i32> { let w = vec![1]; Some(ev(&w)).into_iter().flatten() } //~ E0515
fn x5<'b>(v: &'b [i32]) -> impl Iterator<Item = &'b i32> { let k = 1; Some(&k).into_iter() } //~ E0515
struct S(Vec<i32>);
impl S { fn i(&self) -> impl Iterator<Item = &i32> { self.0.iter() } fn a(&mut self) { for x in self.i() { self.0.push(*x); } } } //~ E0502
fn f(s: &str) -> impl Fn() -> usize { move || s.len() }
fn x6() -> impl Fn() -> usize { let s = String::new(); f(&s) } //~ E0597
fn main() {}
