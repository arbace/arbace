//# regions-accepted-13
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-4-1225: regions-refused-9's neighbours that hold
use std::{fmt::Debug, any::Any};
fn eat<T>(t: T) {}
struct R<'a> { x: &'a i32 } struct R2<'a, 'b> { x: &'a i32, y: &'b i32 }
fn a<'a>(x: &'a i32) { let v = Vec::<&'a i32>::from([x]); let w = Vec::<&i32>::from([x]); eat::<&'a i32>(x); eat::<&i32>(x); let y = x as &'a i32; let z = x as *const i32; }
fn b<'a>(x: &'a i32) -> R<'a> { let r = R::<'a> { x }; let q: R = R::<'static> { x: &1 }; r }
fn c<'a, 'b: 'a>(x: &'a i32, y: &'b i32) -> R2<'a, 'a> { let r = R2::<'a, 'b> { x, y }; let l = 3; let s = R2::<'a, '_> { x, y: &l }; r }
fn d() { let x = 1; let v = Vec::<&i32>::from([&x]); let s = std::iter::empty::<&'static str>().chain(["a"]).collect::<Vec<&'static str>>(); let o = Some::<&'static i32>(&5); let n = None::<&'static str>; let e = Err::<u8, &'static str>("a"); }
trait Tr { type O; fn mk(&self) -> Self::O; }
trait Ts { type O: 'static + Debug; fn mk(&self) -> Self::O; }
fn f1<T: Tr>(t: T) -> Box<dyn Any> where T::O: 'static { Box::new(t.mk()) }
fn f2<T: Tr + 'static>(t: T) -> Box<dyn Any> { Box::new(t.mk()) }
fn f3<'a, T: Tr + 'a>(t: T, x: &'a u8) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(t.mk()) }
fn f4<T: Ts>(t: T) -> Box<dyn Any> { Box::new(t.mk()) }
fn f5<'a, T: Tr>(x: &'a T::O) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(x) }
fn f6<'a, T: Tr>(t: T, x: &'a T::O) -> Box<dyn Debug + 'a> where T::O: Debug { Box::new(t.mk()) }
fn f7<'a, T: Tr<O = &'a u8>>(t: T) -> Box<dyn Debug + 'a> { Box::new(t.mk()) }
fn f8<I: Iterator>(i: I) -> Box<dyn Any> where I::Item: Any { let mut i = i; Box::new(i.next().unwrap()) }
fn f9<I: Iterator + 'static>(i: I) -> Vec<Box<dyn Any>> { i.map(|x| Box::new(x) as Box<dyn Any>).collect() }
fn f10<'a, I: IntoIterator>(i: I) -> Box<dyn Iterator<Item = I::Item> + 'a> where I::IntoIter: 'a { Box::new(i.into_iter()) }
fn f11<I: Iterator<Item: 'static>>(mut i: I) -> Box<dyn Any> { Box::new(i.next()) }
fn f12<T: Tr>(t: &T) -> Vec<Box<dyn Fn() -> u8 + '_>> { let o = t.mk(); drop(o); vec![Box::new(|| { t.mk(); 1 })] }
trait Ev<E> { fn g(&self) -> E; }
trait Su<E>: Ev<E> {} trait Sv<'a>: Ev<&'a str> {} trait Sw<A, B>: Ev<B> {}
fn u1<'a>(x: Box<dyn Su<&'a u8> + 'a>) -> Box<dyn Ev<&'a u8> + 'a> { x }
fn u2<'a>(x: Box<dyn Sv<'a>>) -> Box<dyn Ev<&'a str>> { x } fn u3<'a>(x: &'a dyn Sw<&'a u8, &'static u8>) -> &'a dyn Ev<&'static u8> { x }
fn w1<K: for<'x> Fn(&'x u8) -> &'x u8>(k: K) -> u8 { let r; { let z = 1; r = *k(&z); } r }
fn w2<K: Fn(&u8, u8) -> u8, L: for<'x> Fn(&'x str) -> Option<&'x str>>(k: K, l: L) -> usize { let s = String::from("a"); let n = l(&s).map(|x| x.len()); { let z = 1; k(&z, 2); } drop(s); n.unwrap_or(0) }
fn w3<'a, K: Fn(&u8) -> &'a u8>(k: K) -> &'a u8 { let r; { let z = 1; r = k(&z); } r }
fn w4<A, B, F: Fn(A) -> B>(f: F, a: A) -> B { f(a) }
fn id(x: &u8) -> &u8 { x } fn st(x: &u8) -> &'static u8 { &3 } fn sh<'a>(x: &'a u8, y: &'a u8) -> &'a u8 { x }
fn x1() -> fn(&u8) -> &u8 { st } fn x2(f: fn(&u8) -> &'static u8) -> fn(&u8) -> &u8 { f } fn x3() -> [fn(&u8) -> &u8; 3] { [id, id, |x| x] }
fn x4(f: for<'x> fn(&'x u8, &'x u8) -> &'x u8) -> for<'x> fn(&'x u8, &'x u8) -> &'x u8 { f } fn x5() { let g = x4(sh); let mut v: Vec<fn(&u8) -> &u8> = Vec::new(); v.push(id); v.push(|x| x); for f in &v { let t = 1; f(&t); } }
fn x6<'a>(f: fn(&'a u8) -> &'a u8, y: &'a u8) -> &'a u8 { f(y) } fn x7<'a>(y: &'a u8) -> &'a u8 { x6(id, y) } fn x8(f: fn(fn(&u8) -> &u8)) { f(id) }
fn x9(f: fn(&u8) -> _2) {} type _2 = u8; fn x10() { let f: fn(&u8) -> _ = |x: &u8| "s"; let r; { let x = 1; r = f(&x); } eat(r); }
struct Tb { f: Vec<(u8, fn(&mut Tb, &str) -> bool)> } fn x11(t: &mut Tb) { let f = t.f[0].1; f(t, "a"); t.f.push((1, |t, s| { t.f.clear(); s.is_empty() })); let n = t.f.iter().filter(|(_, f)| f as *const _ as usize != 0).count(); }
fn e11() { let x = 1; let v = Vec::<&'static i32>::new(); let mut v = v; v.push(&x); }
trait Li { type It<'x>: Iterator<Item = u8> where Self: 'x; fn it<'x>(&'x mut self) -> Self::It<'x>; } fn wrap<I: Iterator>(i: I) -> impl Iterator<Item = I::Item> { i }
fn y1<T: Li>(t: &mut T) -> usize { let n = { let i = wrap(t.it()); i.count() }; n + wrap(t.it()).count() }
fn y2<'a, T: Li + 'a>(t: &'a mut T) -> impl Iterator<Item = u8> + use<'a, T> { let r = &mut *t; let i = wrap(r.it()); i }
fn y3<'a, T: Li + 'a>(t: &'a mut T) -> impl Iterator<Item = u8> + use<'a, T> { let r = &mut *t; r.it() }
fn main() {}
