//# regions-accepted-2
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::collections::*; use std::cell::*; use std::rc::Rc; use std::sync::*;
struct P { x: i32, s: String, k: Vec<P> } impl P { fn m(&mut self) -> &mut i32 { &mut self.x } fn r(&self) -> &str { &self.s } fn two(&mut self, k: usize) -> &mut P { &mut self.k[k] } }
struct It<'a> { v: &'a [i32], i: usize } impl<'a> Iterator for It<'a> { type Item = &'a i32; fn next(&mut self) -> Option<&'a i32> { self.i += 1; self.v.get(self.i - 1) } }
trait T { type A; fn g(&self) -> &i32; fn w(&mut self, a: Self::A) -> Self::A; } union U { a: u32, b: [u8; 4] } struct Ar<'a>(Cell<&'a [u8]>, RefCell<Vec<&'a str>>);
impl<'a> Ar<'a> { fn take(&self, n: usize) -> &'a [u8] { let v = self.0.get(); let (a, b) = v.split_at(n); self.0.set(b); a } fn see(&mut self, s: &'a str) -> &mut Self { self.1.borrow_mut().push(s); self } }
fn a1() { let mut p = P { x: 1, s: String::new(), k: vec![] }; let n = p.r().len(); p.k.push(P { x: 2, s: "b".into(), k: vec![] }); *p.two(n).m() = 3; let q = p.two(0); q.x += 1; p.x = q.x; }
fn a2() { let s = String::from("a"); let h = std::thread::spawn(move || s.len()); h.join().unwrap(); let mut v = vec![1, 2]; std::thread::scope(|c| { for x in v.iter_mut() { c.spawn(move || *x += 1); } }); v.push(3); }
fn a3() { let v = vec![1, 2]; let mut i = It { v: &v, i: 0 }; let f = i.next(); let g = i.next(); drop(i); println!("{f:?}{g:?}"); drop(v); }
fn a4<X: T>(mut x: X, y: X, a: X::A) -> X::A { let r = *x.g(); x = y; let a = x.w(a); let a = x.w(a); let _ = x.g() == y0(&x); a } fn y0<X: T>(x: &X) -> &i32 { x.g() }
fn a5() { let mut u = U { a: 1 }; unsafe { let r = &mut u.b; r[0] = 2; let q = &mut u.a; *q = 1; u.b = [0; 4]; } }
fn a6() { let b = [1u8, 2, 3]; let mut a = Ar(Cell::new(&b), RefCell::new(vec![])); let x = a.take(1); let s = String::from("z"); let y = a.take(1); a.see("a").see("b").see(&s); println!("{x:?}{y:?}"); }
fn a7(v: &mut [i32]) { let mut r = v; while !r.is_empty() { let (h, t) = r.split_first_mut().unwrap(); *h = 1; r = t; } } fn a8(v: &mut [i32]) { let mut r = v; loop { match r { [] => break, [a, t @ ..] => { *a += 1; r = t; } } } }
fn a9() { let m = Mutex::new(vec![1]); { let g = m.lock().unwrap(); let r = &g[0]; println!("{r}"); } m.lock().unwrap().push(2); let n = m.lock().unwrap().len(); let q = m.into_inner().unwrap(); }
fn b1() { let mut q = VecDeque::from([1]); while let Some(x) = q.pop_front() { if x < 3 { q.push_back(x + 1); q.push_back(x + 2); } } let e = q.front().copied().unwrap_or(q.len()); }
fn b2(s: &mut String) -> &str { if s.is_empty() { s.push('a'); } let l = s.len(); s.insert(l, 'b'); s.as_str() } fn b3(v: &mut Vec<i32>, i: usize) -> &mut i32 { if i >= v.len() { v.resize(i + 1, 0); } &mut v[i] }
fn b4() { let mut fs: Vec<Box<dyn FnMut(i32) -> i32>> = vec![]; let mut t = 0; fs.push(Box::new(move |x| { t += x; t })); for f in fs.iter_mut() { f(1); } let g = &mut fs[0]; g(2); t = 1; }
fn b5(x: &mut Option<Box<i32>>) -> i32 { if let Some(b) = x { **b += 1; } let t = x.take(); *x = Some(Box::new(1)); match x { Some(b) if **b > 1 => **b, _ => t.map_or(0, |b| *b) } }
fn b6<'a>(m: &'a BTreeMap<String, String>, k: &str) -> &'a str { let mut k = k; while let Some(n) = m.get(k) { k = n; } m.get(k).map(|s| s.as_str()).unwrap_or("none") }
fn b7() { let mut a = [String::from("a"), String::from("b")]; let [x, y] = &mut a; std::mem::swap(x, y); let t = std::mem::replace(&mut a[0], String::new()); a[1] = t; let s: String = a.iter().map(|s| s.as_str()).collect(); a[0] = s; }
fn b8() -> Rc<RefCell<Vec<i32>>> { let r = Rc::new(RefCell::new(vec![1])); let w = Rc::downgrade(&r); if let Some(s) = w.upgrade() { s.borrow_mut().push(2); let n = s.borrow().iter().sum(); s.borrow_mut().push(n); } r }
fn b9() { let words = ["a", "b", "a"]; let mut c: HashMap<&str, i32> = HashMap::new(); for w in words { *c.entry(w).or_insert(0) += 1; } let mut v: Vec<_> = c.iter().collect(); v.sort_by(|a, b| b.1.cmp(a.1).then(a.0.cmp(b.0))); let k: Vec<String> = v.iter().map(|(k, n)| format!("{k}{n}")).collect(); c.clear(); }
fn c1() { let mut s = String::new(); { let mut add = |x: &str| s.push_str(x); add("a"); let t = String::from("b"); add(&t); } s.push('c'); let mut f = { let r = &mut s; move || r.push('d') }; f(); f(); println!("{s}"); }
fn c2<'a, F: Fn(&'a str) -> R, R>(s: &'a str, f: F) -> R { f(s) } fn c3() { let s = String::from("a b"); let v = c2(&s, |x| x.split(' ').collect::<Vec<_>>()); println!("{v:?}"); drop(v); drop(s); }
fn c4() { let mut x = 5; let r = &mut x; let p = r as *mut i32; unsafe { *p = 6; } x = 7; let y = unsafe { &mut *p }; x = 8; *y = 1; }
fn c5(p: &mut P) { let P { x, s, k } = p; *x = 1; s.push('a'); for c in k.iter_mut() { c5(c); *x += c.x; } p.s.clear(); let mut st = vec![&mut *p]; while let Some(n) = st.pop() { n.x += 1; st.extend(n.k.iter_mut()); } p.x = 0; }
fn c6() { let v = vec![3, 1, 2]; let mut ix: Vec<usize> = (0..3).collect(); ix.sort_by_key(|&i| &v[i]); let w: Vec<&i32> = ix.iter().map(|&i| &v[i]).collect(); println!("{w:?}"); drop(ix); println!("{w:?}"); }
fn c7(mut l: Option<Box<(i32, Option<Box<(i32, Option<Box<i32>>)>>)>>) -> i32 { let mut c = &l; let n = match c { Some(b) => match &b.1 { Some(d) => d.0, None => b.0 }, None => 0 }; l = None; n }
fn d1() { let m = Mutex::new(vec![1]); let r = &m.lock().unwrap()[0]; println!("{r}"); }
fn main() {}
// rust-regions-1224 (doc/core/SPEC.md §15.5): programs right by the regions of their loans, most of them wrong by lexical lifetimes (bin/rust-front dup-check; nll-check)
