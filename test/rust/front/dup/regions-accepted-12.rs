//# regions-accepted-12
// rf: bodies
// rf: lines
#![allow(warnings)]
// rust-closure-regions-1225: right programs whose closures lend, give back and keep what they are given
use std::{cell::{Cell, RefCell}, collections::{BTreeMap, HashMap}, fmt::Debug, rc::Rc};
fn eat<T>(t: T) {}
struct P<'a> { v: Vec<&'a str>, f: Box<dyn Fn(&str) -> bool + 'a> }
struct C { n: Vec<i32>, s: String }
// what a closure gives back holds a loan, and ends in time
fn a1() { let mut v = vec![1]; let f = |i: usize| &v[i]; let r = f(0); eat(r); eat(f(0)); v.push(2); }
fn a2() { let mut s = String::from("a"); let n = (|| s.as_str())().len(); s.push('b'); eat(n); }
fn a3() { let x = 1; let f = || &x; let r; { r = f(); } eat(r); }
fn a4() { let mut m = HashMap::new(); m.insert(1, 2); let r = Some(&1).and_then(|k| m.get(k)).copied(); m.clear(); eat(r); }
fn a5() { let mut v = vec![1, 2]; let l: Vec<&i32> = v.iter().map(|x| &v[0]).collect(); eat(l); v.clear(); }
fn a6() { let mut v = vec![1]; let g = |w: &mut Vec<i32>| { w.push(1); w.len() }; g(&mut v); g(&mut v); v.push(2); }
fn a7() { let mut n = 0; let mut inc = || { n += 1; n }; inc(); inc(); n += 1; }
fn a8() { let mut s = String::new(); let mut f = |c: char| s.push(c); f('a'); f('b'); s.push('c'); }
// parameters' own lifetimes: one for each call
fn b1() { let f = |x: &i32| *x + 1; { let a = 1; f(&a); } { let b = 2; f(&b); } let g = |s: &str, t: &str| s.len() < t.len(); let t = String::new(); g(&t, "a"); }
fn b2() { let f = |v: &mut Vec<i32>, i: i32| v.push(i); let mut v = vec![]; f(&mut v, 1); f(&mut v, 2); let mut w = vec![]; f(&mut w, 1); v.push(3); w.push(1); }
fn b3() -> bool { let f: &dyn Fn(&str) -> &str = &|s| s.trim(); let a = f("a").len(); let t = String::from(" b"); f(&t).len() == a }
fn b4() { fn ap<F: Fn(&str) -> &str>(f: F) -> usize { let s = String::from("ab"); f(&s).len() } ap(|s| &s[1..]); ap(|s: &str| s); ap(|s: &str| -> &str { s.trim() }); ap(str::trim); }
fn b5() { let f: fn(&i32) -> &i32 = |x| x; let a = 1; f(&a); { let b = 2; f(&b); } let g: Box<dyn for<'x> Fn(&'x [i32], usize) -> &'x i32> = Box::new(|v, i| &v[i]); g(&[1], 0); }
fn b6(v: &mut Vec<(i32, String)>) { v.sort_by(|a, b| a.0.cmp(&b.0)); v.sort_by_key(|p| p.0); v.retain(|(n, s)| *n > 0 && s.len() > 1); v.iter_mut().for_each(|(n, s)| { *n += 1; s.push('a') }); v.dedup_by(|a, b| a.1 == b.1); }
// what a closure asks, granted where it is made
fn c1<'a>(x: &'a i32) -> Vec<&'a i32> { let mut l: Vec<&'a i32> = vec![]; let mut f = |y| l.push(y); f(x); f(&2); l }
fn c2<'a>(x: &'a [i32], k: &i32) -> Vec<&'a i32> { x.iter().filter(|a| **a > *k).map(|a| a).collect() }
fn c3<'a>(x: &'a str) -> impl Fn(&str) -> bool + 'a { move |s| s == x }
fn c4<'a>(x: &'a str) -> impl Fn() -> &'a str { move || x }
fn c5<'a>(x: &'a [String]) -> Box<dyn Iterator<Item = (usize, &'a str)> + 'a> { Box::new(x.iter().enumerate().map(|(i, s)| (i, s.as_str())).filter(|(i, s)| s.len() > *i)) }
fn c6<'a>(p: &mut P<'a>, s: &'a str) { let mut add = |t: &'a str| p.v.push(t); add(s); add("b"); p.f = Box::new(move |u| u == s); }
fn c7(x: &'static i32) { fn keep<T: 'static>(t: T) {} let f = || keep(x); f(); std::thread::spawn(move || *x).join(); }
fn c8<'a, T: Debug>(m: &'a HashMap<String, T>, d: &'a T) -> impl Fn(&str) -> &'a T { move |k| m.get(k).unwrap_or(d) }
fn c9<'a>(s: &'a str) -> Vec<(char, Vec<&'a str>)> { let mut m: BTreeMap<char, Vec<&'a str>> = BTreeMap::new(); s.split(' ').filter(|w| !w.is_empty()).for_each(|w| m.entry(w.chars().next().unwrap()).or_default().push(w)); m.into_iter().collect() }
// a closure within a closure, closures held and passed on
fn d1(x: &mut Vec<String>) { let mut g = |s: &str, t: String| { x.push(s.to_string()); x.last().map(|l| l.len() + t.len()) }; g("a", String::new()); g("b", String::new()); }
fn d2(v: &[Vec<i32>]) -> Vec<&i32> { v.iter().flat_map(|w| w.iter().filter(|n| **n > 1)).collect() }
fn d3(v: &[Vec<i32>], k: &i32) -> i32 { v.iter().map(|w| w.iter().map(|n| n * k).sum::<i32>()).sum() }
fn d4() { let v = vec![1, 2]; let f = |i: usize| &v[i]; let g = |i: usize, j: usize| (f(i), f(j)); let (a, b) = g(0, 1); eat((a, b)); let h = |k: &dyn Fn(usize) -> i32| k(0) + k(1); h(&|i| *f(i)); }
fn d5() -> impl Fn(i32) -> Box<dyn Fn(i32) -> i32> { |a| Box::new(move |b| a + b) }
fn d6() { let mut fs: Vec<Box<dyn FnMut(&str) -> usize>> = vec![]; let mut n = 0; fs.push(Box::new(move |s| { n += s.len(); n })); for f in &mut fs { f("a"); let t = String::new(); f(&t); } }
fn d7<F: FnMut(&mut C)>(mut f: F) { let mut c = C { n: vec![], s: String::new() }; f(&mut c); f(&mut c); }
fn d8() { let mut k = 0; d7(|c| { k += 1; c.n.push(k); let C { n, s } = c; n.iter_mut().for_each(|x| { *x += 1; s.push('a') }); }); eat(k); }
fn d9<'a>(x: &'a RefCell<Vec<&'a str>>) { let add = |s: &'a str| x.borrow_mut().push(s); add("a"); let n = || x.borrow().iter().map(|s| s.len()).sum::<usize>(); n(); }
// errors, options, scopes
fn e1(s: &str) -> Result<Vec<i32>, String> { s.split(',').map(|t| t.trim().parse::<i32>().map_err(|e| format!("{t}: {e}"))).collect() }
fn e2(v: &mut Vec<i32>) -> Option<&mut i32> { v.iter_mut().find(|x| **x > 1).map(|x| { *x += 1; x }) }
fn e3(m: &mut HashMap<String, Vec<i32>>, k: &str) -> usize { let e = m.entry(k.to_string()).or_insert_with(|| vec![k.len() as i32]); e.push(1); e.len() }
fn e4(v: &mut [i32]) { let n = std::sync::Mutex::new(0); std::thread::scope(|s| { for c in v.chunks_mut(2) { let n = &n; s.spawn(move || { c[0] += 1; *n.lock().unwrap() += c[0]; }); } }); let t = *n.lock().unwrap(); }
fn e5<'a>(a: Option<&'a str>, b: &'a str) -> &'a str { a.or_else(|| Some(b)).filter(|s| s.len() > 1).unwrap_or(b) }
fn e6() { let c = Cell::new(1); let f = |x: &Cell<i32>| x.set(c.get() + 1); f(&c); let r = Rc::new(RefCell::new(vec![1])); let q = r.clone(); let g = move || q.borrow_mut().push(2); g(); g(); eat(r); }
fn e7(c: &mut C) { let n = &mut c.n; let mut f = |x| { n.push(x); n.len() }; f(1); f(2); let s = &c.s; let g = || s.len(); g(); c.n.push(1); }
fn e8<'a>(v: &'a [i32]) -> impl Iterator<Item = &'a i32> + 'a { let mut last = None; v.iter().filter(move |x| { let k = last != Some(**x); last = Some(**x); k }) }
fn e9<'a>(w: &[&'a str]) -> &'a str { let f = |a: &'a str, b: &'a str| if a.len() > b.len() { a } else { b }; let pick = |i: usize| f(w[i], w[0]); pick(1) }
trait Mk { type O; fn mk(&self) -> Self::O; }
trait Ms { type O: 'static; fn mk(&self) -> Self::O; }
fn h1<T: Mk>(t: T) where T::O: 'static { let f = || { let b: Box<dyn std::any::Any> = Box::new(t.mk()); }; f(); }
fn h2<T: Ms>(t: T) -> impl Fn() -> Box<dyn std::any::Any> { move || Box::new(t.mk()) }
fn h3<'a, T: Mk>(t: &'a T) -> impl Fn() -> Box<dyn Debug + 'a> + 'a where T::O: Debug + 'a { move || Box::new(t.mk()) }
fn h4<'a, I: Iterator + 'a>(i: I) -> Box<dyn FnOnce() -> Box<dyn Iterator<Item = I::Item> + 'a> + 'a> { Box::new(move || Box::new(i.fuse())) }
fn h5(f: for<'x> fn(&'x u8) -> &'x u8) { let g = |k: u8| { let h: fn(&'static u8) -> &'static u8 = f; let i: for<'x> fn(&'x u8) -> &'x u8 = f; *i(&k) }; g(1); }
fn h6<'a>(m: &HashMap<&'a str, for<'x> fn(&'x [&'a str]) -> Option<&'x &'a str>>, a: &[&'a str]) -> Option<&'a str> { m.get("k").and_then(|f| f(a)).copied() }
fn h7<'a>(m: Option<fn(&&'a str) -> &'a str>, a: &&'a str) -> &'a str { let g = |f: for<'x> fn(&'x &'a str) -> &'x &'a str| *f(a); g(|x| x); m.map(|f| f(a)).unwrap() }
fn h8<'a>(v: &'a [i32]) -> Vec<Box<dyn Debug + 'a>> { let b = Box::new(1) as Box<dyn Debug + 'static>; let c = Box::new(&b) as Box<dyn Debug + '_>; eat(c); let l: Vec<_> = v.iter().map(|x| Box::new(x) as Box<dyn Debug + 'a>).collect(); eat(b); l }
trait Oa { fn a(&self) -> u8; }
fn i3<'a>(v: &[&'a str], w: &'a [String]) -> Vec<&'a str> { let mut l: Vec<&'a str> = v.iter().copied().map(first).collect(); l.extend(w.iter().map(|s| first(s))); l } fn first(s: &str) -> &str { s }
fn i4<'a, F: Fn(&'a str) -> bool + 'a>(v: &'a [String], f: F) -> impl Iterator<Item = &'a str> + 'a { v.iter().map(|s| s.as_str()).filter(move |s| f(s)) }
fn h9(x: &(dyn Oa + 'static)) -> u8 { let g: for<'a> fn(&'a (dyn Oa + 'static)) -> u8 = <dyn Oa as Oa>::a; let h: fn(&dyn Oa) -> u8 = |x| x.a(); g(x) + h(x) }
fn i1<'a>(v: &'a [String], m: &HashMap<&str, usize>) -> Vec<&'a str> { let mut s = vec![1i32]; let n = s.iter().filter_map(|x| x.checked_add(1)).max(); s.push(2); let k: Vec<usize> = v.iter().filter_map(|x| m.get(x.as_str()).copied()).collect(); let mut l = v.iter().filter_map(|x| x.strip_prefix("a")).collect::<Vec<_>>(); { let t = String::from("b"); l.extend(v.iter().map_while(|x| x.strip_prefix(t.as_str()))); } l }
fn i2(mut s: Vec<String>) -> Vec<String> { let c = s.iter().scan(0, |n, x| { *n += x.len(); Some((*n, x)) }).filter_map(|(n, x)| if n > 1 { Some(x.clone()) } else { None }).collect::<Vec<_>>(); s.clear(); let mut i = 0; s.extend(std::iter::from_fn(|| { i += 1; c.get(i).map(|x| x.clone()) })); s }
fn main() {}
