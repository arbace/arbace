//# regions-accepted-1
// rf: bodies
// rf: lines
#![allow(warnings)]
use std::collections::HashMap; use std::cell::{Cell, RefCell};
#[derive(Debug, Default)] struct S { a: i32, b: String, v: Vec<i32> } struct L { next: Option<Box<L>>, v: i32 } struct D<'a>(&'a i32);
fn a1() { let mut s = String::from("a"); let r = &s; println!("{r}"); let m = &mut s; m.push('b'); }
fn a2() { let mut v = vec![1]; v.push(v.len()); let n = v.len(); v[n - 1] = 2; let mut w = vec![vec![1]]; w[0].push(3); let l = w[0].len(); }
fn a3(m: &mut HashMap<i32, i32>) -> i32 { match m.get(&1) { Some(x) => *x, None => { m.insert(1, 2); 2 } } }
fn a4(m: &mut HashMap<i32, String>) -> &mut String { if m.contains_key(&1) { return m.get_mut(&1).unwrap(); } m.insert(1, String::new()); m.get_mut(&1).unwrap() }
fn a5(mut l: &mut L) -> i32 { let mut n = 0; while let Some(ref mut x) = l.next { n += x.v; l = x; } l.v = n; n }
fn a6(l: &mut L) { let mut c = l; loop { c.v += 1; match c.next { Some(ref mut n) => c = n, None => break } } }
fn a7(s: &mut S) { let a = &mut s.a; let b = &mut s.b; *a = 1; b.push('a'); let v = &s.v; *a = v.len() as i32; }
fn a8() { let (mut a, mut b) = (1, 2); let (x, y) = (&mut a, &mut b); *y = 3; b += 1; *x = 4; println!("{a}{b}"); }
fn a9() { let mut a = [1, 2, 3]; let [x, _, z] = &mut a; std::mem::swap(x, z); let (l, r) = a.split_at_mut(1); l[0] = r[0]; }
fn b1() { let mut x = 1; let mut r = &mut x; *r = 2; let mut y = 3; r = &mut y; x = 5; *r = 4; println!("{x}{y}"); }
fn b2() { let mut n = 0; { let mut f = || n += 1; f(); f(); } n += 1; let mut g = |x: i32| { n += x; n }; g(1); println!("{n}"); }
fn b3() { let v = vec![1, 2, 3]; let mut o: Vec<&i32> = v.iter().filter(|x| **x > 1).collect(); o.push(&v[0]); o.sort(); println!("{o:?}"); }
fn b4(s: &str) -> &str { let t = s.trim(); if t.is_empty() { return s; } &t[1..] }
fn b5<'a>(x: &'a [i32], y: &[i32]) -> &'a i32 { let m = x.iter().max().unwrap(); if y.contains(m) { &x[0] } else { m } }
fn b6() { let c = Cell::new(1); let r = &c; c.set(2); r.set(3); let q = RefCell::new(vec![1]); q.borrow_mut().push(2); let n = q.borrow().len(); q.borrow_mut().push(n as i32); }
fn b7() { let mut v = vec![1, 2, 3]; let mut i = 0; while let Some(x) = v.pop() { if x > 1 { v.push(x - 2); } i += 1; if i > 9 { break; } } v.retain(|x| *x > 0); }
fn b8() { let mut s = S::default(); let S { a, ref mut b, ref v } = s; b.push('x'); println!("{a}{}", v.len()); s.v.push(1); }
fn b9() { let mut o = Some(3); if let Some(x) = o.as_mut() { *x += 1; } o = None; while let Some(x) = o { o = if x > 0 { Some(x - 1) } else { None }; } }
fn c1() { let mut b = Box::new((1, String::new())); let x = &mut b.0; let y = &mut b.1; *x = 1; y.push('a'); let t = b.1; }
fn c2() { let s = String::from("a b"); let w: Vec<&str> = s.split(' ').collect(); let m: HashMap<&str, usize> = w.iter().map(|x| (*x, x.len())).collect(); println!("{m:?}"); }
fn c3() { let x; let y = 1; x = &y; let d = D(&y); println!("{x}{}", d.0); }
fn c4<'a>(v: &mut Vec<&'a str>, s: &'a str) { v.push(s); v.push(&s[1..]); let t = String::from("q"); let mut w: Vec<&str> = v.clone(); w.push(&t); }
fn c5() { let mut v = vec![String::from("a")]; for s in v.iter_mut() { s.push('b'); } for s in &v { print!("{s}"); } let f = v.remove(0); v.push(f); }
fn c6() { let mut a = String::from("x"); let b = std::mem::take(&mut a); a.push_str(&b); let c = a; a = String::new(); a.push('d'); println!("{a}{c}"); }
fn c7(x: Option<&mut S>) -> usize { let Some(s) = x else { return 0 }; s.v.push(1); let r = &mut *s; r.a = 2; s.v.len() }
fn c8() { let mut g = vec![vec![0; 3]; 3]; for i in 0..3 { for j in 0..3 { g[i][j] = if i > 0 { g[i - 1][j] + 1 } else { 1 }; } } let (a, b) = g.split_at_mut(1); a[0][0] = b[0][0]; }
fn c9(e: &mut Result<i32, String>) -> &str { match e { Ok(n) if *n > 0 => { *n += 1; "ok" } Ok(_) => "zero", Err(s) => { s.push('!'); s } } }
fn d1() { let mut m: HashMap<String, Vec<i32>> = HashMap::new(); m.entry("a".into()).or_default().push(1); *m.entry("b".into()).or_insert(vec![]) = vec![2]; for (_, v) in m.iter_mut() { v.push(3); } }
fn d2() -> impl Iterator<Item = i32> { let v = vec![1, 2]; v.into_iter().map(|x| x + 1) } fn d3(v: &[i32]) -> impl Iterator<Item = &i32> + '_ { v.iter().rev() }
fn d4<'a>(x: &'a mut i32) -> Box<dyn FnMut() -> i32 + 'a> { Box::new(move || { *x += 1; *x }) } fn d5() { let mut n = 1; { let mut f = d4(&mut n); f(); } n += 1; }
fn d6() { let mut s = String::from("a"); let mut p = s.as_mut_str(); p.make_ascii_uppercase(); let q = &*p; println!("{q}"); s.clear(); let mut c = s.chars().peekable(); while let Some(x) = c.next() { if c.peek() == Some(&x) { c.next(); } } }
fn main() {}
// rust-regions-1224 (doc/core/SPEC.md §15.5): programs right by the regions of their loans, most of them wrong by lexical lifetimes (bin/rust-front dup-check; nll-check)
