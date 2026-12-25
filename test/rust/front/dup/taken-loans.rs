//# taken-loans
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
// a closure's tail given to a known type: whether it borrows the variable or what the variable points to
fn d1<'a>(b: &'a str) -> Box<dyn Fn() -> &'a str + 'a> { Box::new(|| b) } //~ E0373
// (rust-closure-objects-1225) the lifetimes of a closure whose expected result holds an object with a lifetime are not known
use std::fmt::Debug;
fn i1<F>(f: F) where F: Fn(&str) -> Box<dyn Iterator<Item = &str> + '_> {}
fn i2<F>(f: F) where F: Fn(&str) -> Box<dyn Debug + '_> {}
fn i3(f: &dyn Fn(&str) -> Box<dyn Debug + '_>) {}
fn i4(f: impl Fn(&str) -> Box<dyn Debug + '_>) {}
fn o1<'a>(k: &'a str) { i2(|b| { let mut l = vec![k]; l.push(b); let z: Vec<&'a str> = l; Box::new(1) }); } //~ codeless
fn o2(k: String) { i2(move |b| Box::new(&k)); } //~ codeless
fn o3(k: String) { i3(&move |b| Box::new(&k)); } //~ codeless
fn o4(k: String) { i4(move |b| Box::new(&k)); } //~ codeless
fn o5(k: String) { i1(move |b| Box::new(k.split(','))); } //~ codeless
fn i5<'a, F>(f: F) where F: Fn(&str) -> Box<dyn Debug + 'a> {}
fn o6<'a>(k: &'a str) { i5::<'a, _>(|s| Box::new(s)); } //~ codeless
// (and where inference has a variable for the bound that `&dyn Tr` leaves out among the parameters)
fn i6<'a>(f: Box<dyn FnMut(&str, &dyn Debug) + 'a>) {}
fn o7(k: &str) { let mut l = vec![k]; i6(Box::new(|s, _| l.push(s))); } //~ E0521
// (a29f's) a lifetime written in a call's turbofish is not asked
fn g2<'a: 'a>(s: &'a str) {}
fn o8() { let k = String::new(); g2::<'static>(&k); } //~ E0597
// (a29f's) a closure that keeps a parameter whose type is the trait's own, with the bound's lifetime in it
trait Lend { type Item<'q> where Self: 'q; fn each<F: for<'q> FnMut(Self::Item<'q>)>(&mut self, f: F) where Self: Sized {} }
struct St(Vec<String>);
impl Lend for St { type Item<'q> = &'q str; }
fn o9(b: &mut St) { let mut l = vec![]; b.each(|s| l.push(s)); println!("{}", l.len()); } //~ E0521
fn main() {}
