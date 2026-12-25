//# regions-accepted-10
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-regions-3-1224: a trait object held by an inferred local, called more than once: the lifetimes its binder binds are each call's own
use std::{cell::{RefCell, RefMut}, collections::HashMap, rc::Rc};
fn sa<'c>(cs: &[Rc<RefCell<dyn FnMut(&mut Vec<&'c str>) + 'c>>], v: &mut Vec<&'c str>) { for c in cs { (c.borrow_mut())(v); } }
fn sb<'c>(cs: &mut [Box<dyn FnMut(&mut Vec<&'c str>) + 'c>], v: &mut Vec<&'c str>) { for c in cs { c(v); } }
fn sc<'c>(cs: &[&dyn Fn(&mut Vec<&'c str>)], v: &mut Vec<&'c str>) { for c in cs { c(v); } }
fn sd(c: &RefCell<dyn FnMut(&mut i32)>, v: &mut i32) { (c.borrow_mut())(v); (c.borrow_mut())(v); }
fn se(c: &RefCell<Box<dyn FnMut(&mut i32)>>, v: &mut i32) { (c.borrow_mut())(v); (c.borrow_mut())(v); }
fn sf(c: &RefCell<fn(&mut i32)>, v: &mut i32) { (c.borrow())(v); (c.borrow())(v); }
fn sg(c: &mut dyn FnMut(&mut i32), v: &mut i32) { c(v); c(v); }
fn sh(c: RefMut<'_, dyn FnMut(&mut i32)>, v: &mut i32) { let mut c = c; c(v); c(v); }
fn ta(c: &&dyn Fn(&mut i32), v: &mut i32) { c(v); c(v); }
fn tb(c: &dyn Fn(&mut i32), v: &mut i32) { c(v); c(v); }
fn tc(c: &Box<dyn Fn(&mut i32)>, v: &mut i32) { c(v); c(v); }
fn td(c: Rc<dyn Fn(&mut i32)>, v: &mut i32) { c(v); c(v); }
fn te(mut c: RefMut<'_, dyn FnMut(&mut i32)>, v: &mut i32) { (*c)(v); (*c)(v); }
fn tf(c: Rc<Box<dyn Fn(&mut i32)>>, v: &mut i32) { c(v); c(v); }
fn tg(c: &mut &mut dyn FnMut(&mut i32), v: &mut i32) { c(v); c(v); }
trait Tk { fn t(&self, x: &mut i32); } fn th(c: Rc<dyn Tk>, v: &mut i32) { c.t(v); c.t(v); }
fn ti(c: Rc<dyn Fn(&str) -> usize>) -> usize { let n = { let t = String::new(); c(&t) }; let u = String::new(); n + c(&u) }
fn ua(c: &dyn Fn(&mut i32), v: &mut i32) { let c = c; c(v); c(v); }
fn ub(c: Box<dyn Fn(&mut i32)>, v: &mut i32) { let c = c; c(v); c(v); }
fn uc(c: &mut dyn FnMut(&mut i32), v: &mut i32) { let c = &mut *c; c(v); c(v); }
fn ud(c: Rc<dyn Fn(&mut i32)>, v: &mut i32) { let c = c.clone(); c(v); c(v); }
fn ue(c: &[Box<dyn Fn(&mut i32)>], v: &mut i32) { let c = &c[0]; c(v); c(v); }
fn uf(c: Rc<dyn Fn(&mut i32)>, v: &mut i32) { let c: Rc<dyn Fn(&mut i32)> = c; c(v); c(v); }
trait T<'a> { fn t(&self, x: &'a mut i32); } fn ug(c: Rc<dyn for<'a> T<'a>>, v: &mut i32) { let c = c; c.t(v); c.t(v); }
fn uh(c: Option<&dyn Fn(&mut i32)>, v: &mut i32) { if let Some(c) = c { c(v); c(v); } }
fn ui(c: Rc<dyn Fn(&str) -> usize>) -> usize { let c = c; let n = { let t = String::new(); c(&t) }; let u = String::new(); n + c(&u) }
fn wa(m: &HashMap<u8, Box<dyn Fn(&mut i32)>>, l: &[Box<dyn Fn(&mut i32)>], v: &mut i32) { for f in l { f(v); f(v); } let f = &m[&1]; f(v); f(v); if let Some(f) = m.get(&2) { f(v); f(v); } }
struct Bus { on: Vec<Box<dyn Fn(&mut Vec<String>, &str)>> } impl Bus { fn send(&self, log: &mut Vec<String>) { for h in self.on.iter() { let t = String::from("a"); h(log, &t); } let h = &self.on[0]; h(log, "b"); h(log, "c"); } }
fn wb(b: bool, x: &dyn Fn(&mut i32), y: &dyn Fn(&mut i32), v: &mut i32) { let c = if b { x } else { y }; c(v); c(v); let d = match b { true => y, false => x }; d(v); d(v); }
fn wc(f: impl Fn(&mut i32), v: &mut i32) { let g = f; g(v); g(v); let h = &g; h(v); h(v); }
fn wd<F: FnMut(&mut i32)>(f: F, v: &mut i32) { let mut g = f; g(v); g(v); let h = &mut g; h(v); h(v); }
fn we(f: fn(&mut i32), v: &mut i32) { let g = f; g(v); g(v); let t = (g, 1); (t.0)(v); (t.0)(v); }
fn wf(p: &dyn for<'x> Fn(&'x str) -> &'x str) -> usize { let q = p; let n = { let t = String::from("ab"); q(&t).len() }; let u = String::from("c"); n + q(&u).len() }
fn wg(v: &mut i32) { let c: Box<dyn Fn(&mut i32)> = Box::new(|x| *x += 1); let d = c; d(v); d(v); let o = Some(d); let e = o.unwrap(); e(v); e(v); }
fn wh(mut c: Vec<Box<dyn FnMut(&mut i32) + '_>>, v: &mut i32) { let mut a = c.pop().unwrap(); a(v); a(v); let b = &mut c[0]; b(v); b(v); while let Some(mut f) = c.pop() { f(v); f(v); } }
fn main() {}
