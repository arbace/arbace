//# opaque-2021-refused
// rf: bodies
// rf: lines
// rf: edition 2021
#![allow(warnings)]
use std::fmt::Debug;
struct R<'a> { x: &'a i32, v: Vec<i32> }
trait Tr<'a> {} impl<'a> Tr<'a> for &'a i32 {}
fn a1(x: &i32) -> impl Debug { x } //~ E0700
fn a2<'a>(x: &'a i32) -> impl Debug { x } //~ E0700
fn a3<'a, 'b>(x: &'a i32, y: &'b i32) -> impl Debug + 'a { (x, y) } //~ codeless
fn a4<'a>(v: &'a [i32]) -> impl Iterator<Item = i32> { v.iter().copied() } //~ E0700
fn a5(x: &str) -> impl Fn() -> usize { move || x.len() } //~ E0700
impl<'a> R<'a> {
    fn b1(&self) -> impl Iterator<Item = &'a i32> + 'a { let s = self; std::iter::once(s.x).filter(move |y| s.v.contains(y)) } //~ codeless
    fn b2(&self) -> impl Debug + '_ { self.x }
    fn b3(&self) -> impl Iterator<Item = i32> { self.v.iter().copied() } //~ E0700
}
fn main() {}
//# opaque-2021-accepted
// rf: bodies
// rf: lines
// rf: edition 2021
#![allow(warnings)]
use std::fmt::Debug;
struct R<'a> { x: &'a i32, v: Vec<i32> }
trait Tr<'a> {} impl<'a> Tr<'a> for &'a i32 {} impl<'a, 'b> Tr<'a> for (&'a i32, &'b i32) {}
fn a1(x: &i32) -> impl Debug + '_ { x }
fn a2<'a>(x: &'a i32) -> impl Debug + 'a { x }
fn a3<'a, 'b: 'a>(x: &'a i32, y: &'b i32) -> impl Debug + 'a { [x, y] }
fn a4<'a>(v: &'a [i32]) -> impl Iterator<Item = i32> + 'a { v.iter().copied() }
fn a5(x: &str) -> impl Fn() -> usize { let n = x.len(); move || n }
fn a6<'a>(x: &'a i32) -> impl Tr<'a> { x }
fn a7<'a>(x: &'a i32) -> impl Iterator<Item = &'a i32> { std::iter::once(x) }
fn a8(x: &i32) -> impl Debug { let y: &'static i32 = &5; (*x, y) }
fn a9<T: Debug>(x: T) -> impl Debug { x }
fn c1(x: &'static i32) -> impl Debug { x }
fn c2(x: &i32) -> impl Debug { "a".to_string() + &x.to_string() }
impl<'a> R<'a> {
    fn b1(&self) -> impl Iterator<Item = &'a i32> { std::iter::once(self.x) }
    fn b2<'s>(&'s self) -> impl Iterator<Item = i32> + 's { self.v.iter().copied() }
    fn b4(self) -> impl Iterator<Item = i32> { self.v.into_iter() }
    fn b5(&self) -> impl Debug { self.v.len() }
}
fn main() {}
