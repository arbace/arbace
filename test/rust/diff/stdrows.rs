// rf: overflow-checks
// A std program whose own bodies must be rustc's (bin/rust-front std-rows; rustc's MIR of them beside it, stdrows.mir). Each function
// one difference of the random programs, named by what was wrong.
#![feature(coerce_unsized, unsize)] #![allow(warnings)]
use std::collections::{BTreeMap, HashMap};

// a clone of a type no impl names was `impl Clone for &T`'s, through a reference, and none by value
struct NotClone;
fn pair(s: &(i32, String)) -> (i32, String) { s.clone() }
fn unit(s: &()) { s.clone() }
fn pointer(s: &fn(i32) -> i32) -> fn(i32) -> i32 { s.clone() }
fn closure() -> i32 { let c = |x: i32| x + 1; let r = &c; r.clone()(1) }
fn by_value(x: i32) -> (i32, u8) { (x, 1).clone() }
fn by_path(s: &(i32, u8)) -> (i32, u8) { <(i32, u8)>::clone(s) }
fn bounded<T: Clone>(s: &(T, u8)) -> (T, u8) { s.clone() }
// (the reference's, here)
fn unbounded<T>(s: &(T, u8)) { let t = s.clone(); }
fn not_clone(s: &(NotClone, i32)) { let t = s.clone(); }

// an index of a reference was not reborrowed
fn index(m: &BTreeMap<i32, String>, h: &HashMap<String, i32>) -> i32 { println!("{}", m[&12]); h["a"] + h[&String::new()] }

// the closures in macros' arguments and in macros' text had the numbers of the text's order
macro_rules! both { ($e:expr) => { ($e, |y: i32| y + 1) } }
fn numbers() {
    let v: Vec<Box<dyn Fn(i64) -> i64>> = vec![Box::new(|x| x + 1), Box::new(|x| x * 2)];
    let a = |x: i64| x - 1;
    println!("{} {}", v[0](1), (|| 5)());
    let (b, c) = both!(|z: i32| z);
    both!(|a: i32| a);
    println!("{}", vec![1].iter().map(|x| x + 1).count() + (|| assert!((|| true)(), "{}", (|| 3)()))().eq(&()) as usize);
    let last = |x: i64| a(x);
    if let 3 = last(b(c(1)) as i64) { fn inner() { let c = |x: i32| x; } }
    assert_eq!((|| 1)(), 1, "{:?}", (|x: i32| x)(1))
}

// the derives of an enum of one variant wrote a discriminant (Hash's in silence), a raw name was printed with its r#
#[derive(Debug, Clone, PartialEq, Eq, PartialOrd, Ord, Hash)] enum One { V { r#type: i32, b: String } }
#[derive(Debug, Clone, PartialEq, Hash)] enum Alone { r#fn }
#[derive(Debug, Clone, PartialEq, Eq, PartialOrd, Ord, Hash)] enum Never { }

// a name's type was its last binding's of that name, a macro's own too
macro_rules! one { ($e:expr) => { { let x = 1u8; let p = $e; p } } }
fn hygiene(x: i32) -> i32 { one!(x + 1) }
fn hygiene_closure(mut x: i32) -> i32 { one!((|| { x += 1; })()); x }

// of two functions or closures in one place the first was called
fn id(x: i32) -> i32 { x }
fn id3(x: i32) -> i32 { x + 3 }
fn either(b: bool) -> i32 { let f = if b { id } else { id3 }; f(1) }
fn arms(b: u8) -> i32 { let f = match b { 0 => id, 1 => id3, _ => |x: i32| x }; f(1) + [id3, id][b as usize](2) }
fn behind(b: bool) -> i32 { let c = |x: i32| x * 2; let g = &&c; let f = &id; f(1) + g(2) + (&&id)(3) }

// the text of tokens and of a condition is rustc's pretty printer's (compiler/rustc_ast_pretty)
macro_rules! toks { ($($t:tt)*) => { stringify!($($t)*) } }
macro_rules! frag { ($e:expr) => { stringify!($e) } }
macro_rules! call { ($e:expr, $f:ident, $t:ty, $p:pat, $l:literal, $q:path) => { stringify!($f($e) + $l, $e.$f, let $p : $t = $q($l);) } }
macro_rules! own { ($e:expr) => { stringify!($crate::h::f($e) == 1 && !x.y[0], #[a] fn g<T>(self) -> &'a T { return $e; } if (a) { }) } }
macro_rules! st { ($s:stmt; $b:block $i:item $v:vis, $m:meta $w:lifetime) => { stringify!($s; $b $i $v $m $w) } }
macro_rules! at_crate { ($e:expr) => { assert!($crate::h::f($e) == 1) } }
macro_rules! product { ($e:expr, $m:expr) => { assert!($e * $m == 6) } }
mod h { pub fn f(x: i32) -> i32 { x } }
struct P { x: i32, y: i32 }
enum E { A(i32), B { q: i32 }, C }
fn texts() -> Vec<&'static str> {
    vec![stringify!(a  +b), stringify!(f (x) , y ;z), stringify!({ a }), stringify!({a}), stringify!({}), stringify!(a :: < T >), toks!(a+b * c), toks!(f (x)), toks!(vec ! [1 , 2]),
         frag!(1+2), frag!(h::f( 3 )), frag!({ let x = 1; x+1 }), call!(1+2, f, Vec< i32 >, Some( x ), "a", E::A), call!(a, r#fn, &str, _, -1, E :: A), own!(1 -2),
         st!(let x = 1; { 2 } fn f(){ } pub(crate), a = "b" 'a), stringify!(#[doc] /// x
             struct S;), stringify!('a' b"c" r#"d"# 1.5f32 0xFFu8 'l: loop{}), toks!(if !x{ y }else{z}), toks!($crate $ x), stringify!(a.0.1 ..= b, -> => |x| x&&y)]
}
fn assertions(n: i32) {
    let a = [1, 2, 3]; let p = P { x: 1, y: 2 }; let e = E::B { q: 1 }; let mut m = 1; let o = Some(1); let t = (1, (2, 3)); let s = "é";
    match n {
        0 => at_crate!(2),
        1 => product!(1 + 1, 2 + 3),
        2 => assert!(match e { E::A(x) if x > 1 => true, E::A(_) | E::C => { let z = 2; z == 3 } E::B { q, .. } => { q == 7 } }),
        3 => assert!( a.iter().map( |x|x+1 ).filter(|&x: &i32| -> bool { x > 2 }).collect::<Vec<_>>().len() == size_of::<[u8 ; 4]>() ),
        4 => assert!((P { x: 1, .. p }).x == p.y && ! ( m > 1 ) || (1..=3).contains(&(m as i64 as i32 + 40))),
        5 => assert!(if let Some(ref x @ 2..=5) = o { *x == 1 } else if m == 2 { false } else { unsafe { *(&raw const m) == 9 } }),
        6 => assert!({ m += 1; m = m * (2 + 3); let P { x, y: ref z } = p else { return }; for i in 0..3 { if i == 2 { break } } 'l: while m < 100 { m <<= 1; continue 'l; } m == *z }),
        7 => assert!(<i32 as Into<i64>>::into(t.1.0) == -(-1_i64) && matches!(o, Some(2)) && [0u8; 2] == [1, 2] && "a\n" == r"b" && 'c' == '\''),
        8 => assert!(std::mem::size_of::<fn(i32, &'static str) -> Box<dyn Fn(i32) -> i32 + Send>>() == 0 && std::any::type_name::<(i32,)>() == "very long, so that the line is broken here"),
        9 => assert!((|| -> Result<i32, std::num::ParseIntError> { Ok("4".parse::<i32>()? + 1) })().unwrap() == 4, ),
        10 => assert!(P { x: 1, y: 2 }.x == 2),
        11 => assert!(s == "ééééééééééééééééééééééééééééé" && s != "ééééééééééééééééééééééé"),
        12 => assert!((m, ).0 == 2 && &mut m == &mut 2 && !!false && (loop { break m; }) == 1),
        _ => assert!(m == 0 && vec![1 , 2].len() == 1 && format!("{:>4}" , m) == ""),
    }
}

// a path a macro was given stood for no expression, pattern or bound, and `<$t>::v()` was refused
mod paths {
mod a { pub mod b { pub struct S; impl S { pub fn v() -> i32 { 7 } } } }
struct S; impl S { fn v() -> i32 { 3 } }
fn id(x: i32) -> i32 { x }
struct T3(i32); enum En { A(i32), B { q: i32 } }
macro_rules! mf { ($t:path) => { <$t>::v() } }
macro_rules! cp { ($p:path) => { $p(3) } }
macro_rules! pp { ($p:path, $e:expr) => { match $e { $p(n) => n, _ => 0 } } }
macro_rules! vp { ($p:path) => { { let f = $p; f(5) } } }
macro_rules! tt { ($t:ty) => { <$t>::v() } }
fn q9() -> i32 { mf!(S) + { use a::b::S; mf!(S) } }
fn q9t() -> i32 { tt!(S) + { use a::b::S; tt!(S) } }
fn c1() -> i32 { cp!(id) + cp!(T3).0 + cp!(self::id) }
fn c2() -> i32 { pp!(En::A, cp!(En::A)) }
fn c3() -> i32 { vp!(id) }
fn c4() -> Option<Vec<i32>> { let v = cp!(Some); cp!(Vec<i32>::with_capacity); cp!(Vec::<Vec<i32>>::with_capacity); v.map(|x| vec![x]) }
trait Tr { const K: i32; fn g(&self) -> i32 { Self::K } } impl Tr for S { const K: i32 = 8; }
macro_rules! bd { ($b:path, $t:path) => { fn bd<T: $b>(t: T) -> i32 { t.g() + <T as $b>::K } fn mk(x: $t) -> i32 { bd(x) } } }
bd!(self::Tr, S);
macro_rules! two { ($q:ident) => { 1 }; ($q:path) => { 2 } } macro_rules! one1 { ($p:path) => { two!($p) } } fn c5() -> i32 { one1!(S) + two!(S) }
macro_rules! tx { ($p:path) => { (stringify!($p), stringify!($p::<u8> x)) } } fn c6() -> (&'static str, &'static str) { tx!(Vec<i32>) }
mod k { pub const K: i32 = 5; pub mod z { pub fn w() -> i32 { 9 } } } macro_rules! im { ($p:path, $q:path) => { { use $p; use $q as qq; w() + qq } } } fn c7() -> i32 { im!(k::z::w, crate::paths::k::K) }
macro_rules! pc { ($p:path, $e:expr) => { match $e { $p => 1, _ => 0 } } } fn c8(x: i32) -> i32 { pc!(k::K, x) + pc!(k::K, 5) }
macro_rules! ar { ($p:path) => { 1 }; ($($t:tt)*) => { 2 } } fn c9() -> i32 { ar!(<S as Tr>::K) + ar!(S) * 10 }
macro_rules! ex { ($e:expr) => { $e } } macro_rules! ey2 { ($p:path) => { ex!($p) + ex!(-$p) } } fn c10() -> i32 { T3(4).0 + { let k = k::K; ey2!(k::K) } }
pub fn run() { println!("{} {} {}", mk(S), c5(), c6().0); println!("{} {} {} {}", c7(), c8(5), c9(), c10());
    println!("{} {} {} {} {} {:?}", q9(), q9t(), c1(), c2(), c3(), c4()); }
}

// a loop's and a labeled block's `break`s coerced to the first one's type where another was expected: the first function for both
mod breaks {
fn sz<T>() -> usize { std::mem::size_of::<T>() } fn gn<T>(x: T) -> T { x } fn it<T: Fn(i32) -> i32, const N: usize>(x: [T; N]) -> i32 { x[N - 1](1) }
fn one_definition(b: bool) -> usize { let f = if b { sz::<u8> } else { sz::<u32> }; let g = [sz::<u8>, sz::<u32>, sz::<u8>]; let h = if b { gn::<i32> } else { gn }; f() + g[1]() + h(1) as usize }
fn elements(b: bool) -> i32 { let v = vec![id, id3]; let w = vec![|x: i32| x, |x: i32| x + 1]; v[1](1) + w[1](1) + it([id, id3]) }
fn id(x: i32) -> i32 { x }
fn id3(x: i32) -> i32 { x + 3 }
fn ap<T>(f: impl Fn(bool) -> T) -> T { f(false) }
fn b1(b: bool) -> i32 { let f: fn(i32) -> i32 = loop { if b { break id } break id3 }; f(1) }
fn b2(b: bool) -> i32 { let f: fn(i32) -> i32 = 'a: { if b { break 'a id } id3 }; f(1) }
fn b3(b: bool, v: &[i32; 3], w: &Vec<i32>) -> usize { let s: &[i32] = loop { if b { break v } break w }; s.len() }
fn b4(b: bool) -> usize { let s: Box<dyn Fn(i32) -> i32> = 'q: { if b { break 'q Box::new(id) } if s2() { break 'q Box::new(|x| x) } Box::new(id3) }; s(2) as usize }
fn s2() -> bool { false }
fn b5(b: bool) -> i32 { let x = loop { if b { break 5 } break 7 }; let y: i64 = 'a: { if b { break 'a 3 } 4 }; x + y as i32 }
fn b6(b: bool) -> Option<i32> { 'a: { if b { break 'a None } if s2() { break 'a Some(3) } Some(loop { break 2 }) } }
fn b7() -> i32 { let k = ap::<fn(i32) -> i32>(|b| { if b { return id; } id3 }); let j = || -> fn(i32) -> i32 { if k(1) == 1 { return id } id3 }; let l = |b: bool| { if b { id } else { id3 } }; k(1) + j()(1) + l(false)(2) }
fn b8(b: bool) -> i32 { 'a: { if b { break 'a; } return 2; } 3 }
fn b9(b: bool) -> Result<u8, String> { let v: u8 = loop { if b { break 1 } let x: Result<u8, &str> = Err("x"); break x?; }; Ok(v) }
fn c1(v: &[i32; 3], w: &Vec<i32>, b: bool) -> usize { let s: &[i32] = { v }; let t: &[i32] = if b { v } else { w }; let u: &[i32] = { w }; let q: &[i32] = 'a: { if b { break 'a w } v }; s.len() + t.len() + u.len() + q.len() }
fn c2(v: &'static str, b: bool) -> &'static str { let s: &'static str = loop { if b { break "x" } break v }; s }
fn c3(v: &mut i32, b: bool) { let s: &mut i32 = loop { if b { break v } }; *s += 1; }
}

// a Box (an Rc) of a function item, a pointer or a closure was called as the function itself, and moved
mod boxes {
fn id(x: i32) -> i32 { x } fn id3(x: i32) -> i32 { x + 3 }
fn a1(b: bool) -> i32 { Box::new(if b { id } else { id3 })(1) }
fn a2(b: bool) -> i32 { let f = Box::new(if b { id } else { id3 }); f(1) }
fn a3() -> i32 { let f = Box::new(id as fn(i32) -> i32); f(1) }
fn a4() -> i32 { Box::new(id as fn(i32) -> i32)(1) }
fn a5() -> i32 { let f = Box::new(id); f(1) }
fn a6() -> i32 { let f = Box::new(|x: i32| x + 1); f(1) }
fn a7(f: Box<fn(i32) -> i32>) -> i32 { f(1) }
fn a8(f: &Box<fn(i32) -> i32>) -> i32 { f(1) }
fn a9(f: std::rc::Rc<fn(i32) -> i32>) -> i32 { f(1) }
fn b1(f: &std::rc::Rc<Box<fn(i32) -> i32>>) -> i32 { f(1) }
fn b2(f: Box<Box<dyn Fn(i32) -> i32>>, g: Box<Box<fn(i32) -> i32>>) -> i32 { f(1) + g(2) }
fn b3<F: Fn(i32) -> i32>(f: Box<F>, g: std::rc::Rc<F>, h: &&std::rc::Rc<F>) -> i32 { f(1) + g(2) + h(3) }
fn b4() -> i32 { let k = 4; let f = std::rc::Rc::new(move |x: i32| x + k); let g = f.clone(); f(1) + g(2) }
struct Hd { f: Box<fn(i32) -> i32>, g: Box<dyn Fn(i32) -> i32> }
fn b5(s: &Hd) -> i32 { (s.f)(1) + (s.g)(2) + (*s.f)(3) }
fn b6(v: Vec<Box<fn(i32) -> i32>>) -> i32 { v[0](1) + v.iter().map(|f| f(2)).sum::<i32>() }
fn b7(m: std::sync::MutexGuard<'_, fn(i32) -> i32>) -> i32 { m(1) }
fn c1<F: FnMut(i32) -> i32, G: FnOnce(i32) -> i32>(mut f: Box<F>, g: Box<G>, mut h: Box<dyn FnMut(i32) -> i32>, i: Box<dyn FnOnce(i32) -> i32>) -> i32 { f(1) + g(2) + h(3) + i(4) }
}

// a program's own constant named MAX was the type's in a range pattern; constants of any shape as patterns
mod pats {
struct W; impl W { const MAX: u8 = 9; const MIN: i32 = 3; } trait L { const MAX: u16; } impl L for W2 { const MAX: u16 = 77; } struct W2;
#[derive(PartialEq, Eq)] struct Dw(u16); #[derive(PartialEq, Eq)] struct P2 { a: u8, b: Option<(i8, char)> } #[derive(PartialEq, Eq)] enum En { A, B(u8), C { x: &'static str } }
fn a1(x: u8) -> i32 { match x { 0..=W::MAX => 1, _ => 2 } }
fn a2(x: i32) -> i32 { match x { W::MIN..=7 => 1, W::MIN => 3, _ => 2 } }
fn a4(x: u8, y: i64) -> i32 { match (x, y) { (u8::MAX, _) => 1, (_, i64::MIN) => 2, (3, i64::MAX) => 3, _ => 4 } }
fn a5(x: Option<i64>) -> i32 { const NO: Option<i64> = None; const S5: Option<i64> = Some(5); match x { NO => 1, S5 => 2, Some(i64::MIN..0) => 3, _ => 4 } }
fn a6(x: P2) -> i32 { const Q: P2 = P2 { b: Some((-3, 'c')), a: 4 }; const R: P2 = P2 { a: 1, b: None }; match x { Q => 1, R => 2, _ => 3 } }
fn a7(x: En) -> i32 { const E1: En = En::A; const E2: En = En::B(7); const E3: En = En::C { x: "hy" }; match x { E1 => 1, E2 => 2, E3 => 3, _ => 4 } }
fn a8(x: (i32, bool)) -> i32 { const T: (i32, bool) = (4 * 5, true); match x { T => 1, _ => 2 } }
fn a9(x: u32) -> i32 { match x { u32::BITS => 1, std::u32::MAX => 2, _ => 3 } }
fn b1(x: Dw) -> i32 { const D: Dw = Dw(0x11); match x { D => 1, _ => 2 } }
fn b2(x: [u8; 3]) -> i32 { const A: [u8; 3] = [1, 2, 3]; match x { A => 1, _ => 2 } }
fn b3(x: &[u8]) -> i32 { const A: &[u8] = &[1, 2]; const B: &[u8] = b"xyz"; match x { A => 1, B => 2, _ => 3 } }
fn b4(x: std::cmp::Ordering) -> i32 { const L: std::cmp::Ordering = std::cmp::Ordering::Less; match x { L => 1, _ => 2 } }
fn b6(x: Option<&str>) -> i32 { const K: Option<&str> = Some("k"); match x { K => 1, _ => 2 } }
fn b7(x: char) -> i32 { match x { char::MAX => 1, _ => 2 } }
fn raw() -> i32 { let r#y = 1; let mut r#abc = 2; abc += y; y + abc }
fn twice(g: &Box<dyn Fn(i32) -> i32>, x: &mut i32) -> i32 { let mut inc = || { *x += 1; }; inc(); (&&g)(4) + (&&*g)(5) }
// rust-regions-4-1225: a pattern's lifetimes are its own
struct Pr<'s>(&'s str, u8); fn e1<'a>(x: Pr<'a>) -> &'a str { let Pr(r, _): Pr<'a> = x; r } fn e2<'b>(x: std::borrow::Cow<'b, str>) -> &'b str { match x { std::borrow::Cow::Borrowed(b) => b, _ => "" } }
fn e3<'a>(x: std::borrow::Cow<'a, str>) -> &'a str { match x { std::borrow::Cow::Borrowed(b) => b, _ => "" } }
}

// a call through the first step with a Fn trait (a29f's nw.rs, br.rs), and which of a loop's references is reborrowed
mod calls {
use std::rc::Rc; use std::sync::{Arc, Mutex}; use std::cell::RefCell; use std::ops::Deref;
fn sz<T>() -> usize { std::mem::size_of::<T>() } fn gn<T>(x: T) -> T { x } fn id(x: i32) -> i32 { x } fn id3(x: i32) -> i32 { x + 3 }
struct Dr(fn(i32) -> i32); impl Deref for Dr { type Target = fn(i32) -> i32; fn deref(&self) -> &Self::Target { &self.0 } }
fn t5(f: Rc<Box<fn(i32) -> i32>>, g: Box<Rc<fn(i32) -> i32>>) -> i32 { f(1) }
fn t6(g: Box<Rc<fn(i32) -> i32>>) -> i32 { g(1) }
fn t7(f: Rc<dyn Fn(i32) -> i32>, g: &Rc<dyn Fn(i32) -> i32>, h: Arc<Box<dyn Fn(i32) -> i32>>) -> i32 { f(1) + g(2) + h(3) }
fn t8(f: &Rc<fn(i32) -> i32>, g: &&Rc<fn(i32) -> i32>, h: Rc<Rc<fn(i32) -> i32>>) -> i32 { f(1) + g(2) + h(3) }
fn t9(f: Dr, g: &Dr, h: Rc<Dr>) -> i32 { f(1) + g(2) + h(3) }
fn t10(f: Box<Dr>) -> i32 { f(1) }
fn t11(f: Rc<&fn(i32) -> i32>) -> i32 { f(1) }
fn t13(m: &Mutex<fn(i32) -> i32>, r: &RefCell<Box<fn(i32) -> i32>>) -> i32 { m.lock().unwrap()(1) + r.borrow()(2) }
fn t18(f: Box<Box<fn(i32) -> i32>>, g: Box<&fn(i32) -> i32>, h: Box<&dyn Fn(i32) -> i32>) -> i32 { f(1) + g(2) + h(3) }
fn t20(f: Box<unsafe fn(i32) -> i32>) -> i32 { unsafe { f(1) } }
fn t21(f: Box<extern "C" fn(i32) -> i32>) -> i32 { f(1) }
fn t22(f: Box<impl Fn(i32) -> i32>, g: Rc<impl Fn(i32) -> i32>) -> i32 { f(1) + g(2) }
fn t45(b: bool) { let f: fn(i32) -> i32 = loop { if b { break id } break id3 }; f(1); }
fn t51(b: bool) { let f = || -> fn(i32) -> i32 { if b { return id } id3 }; f()(1); }
fn t53(b: bool) { let f: fn(i32) -> i32 = 'a: { if b { break 'a id } id3 }; f(1); let g: &dyn Fn(i32) -> i32 = 'a: { if b { break 'a &id } &id3 }; g(1); }
fn t55(b: bool, s: &String) -> &str { let t: &str = loop { if b { break s } break "a" }; let u: Box<dyn Fn()> = loop { if b { break Box::new(|| ()) } break Box::new(super::main) }; let v: Option<&str> = loop { if b { break None } break Some(s) }; loop { if b { break t } break s } }
fn t56(b: bool) -> Option<u64> { let x: u64 = loop { if b { break 1 } break 2 }; let y: &[u8] = loop { if b { break &[1] } break &[1, 2] }; let z = Some(loop { if b { break 1 } break 2 }); let w = loop { if b { break None } break Some(3) }; if b { z } else { w } }
fn a1(g: &&Rc<fn(i32) -> i32>) -> i32 { g(2) }
fn a2(g: &&Rc<fn(i32) -> i32>) -> i32 { g(2) + 1 }
fn a3(g: &&&Dr) -> i32 { g(2) }
fn a4(g: &Rc<&fn(i32) -> i32>) -> i32 { g(2) + 1 }
fn a5(b: bool, s: &String) { let t: &str = loop { if b { break s } break "a" }; }
fn a6(b: bool, s: &String) { let t: &str = loop { if b { break "a" } break s }; }
fn a7(b: bool, s: &str) -> &str { loop { if b { break "a" } break s } }
fn a8(b: bool) { let u: Box<dyn Fn()> = loop { if b { break Box::new(|| ()) } break Box::new(super::main) }; }
fn a9(b: bool, s: &String) { let v: Option<&str> = loop { if b { break None } break Some(s) }; }
fn b1(b: bool, s: &String) -> &str { let t: &str = "b"; loop { if b { break t } break s } }
fn b2(b: bool, s: &String) -> &str { 'a: { if b { break 'a s } "a" } }
fn b3(b: bool, s: &'static str) { let t: &'static str = loop { if b { break s } break "a" }; let x: &str = loop { break s }; let y: &[u8] = loop { break b"ab" }; let z: &i32 = loop { break &1 }; }
fn b4<'a>(b: bool, s: &'a str) -> &'a str { let t: &'a str = loop { if b { break s } break "a" }; t }
fn b5(m: &mut Vec<i32>) -> &mut [i32] { let r: &mut [i32] = loop { break m }; r }
fn b6(m: &mut Vec<i32>) -> &[i32] { let r: &[i32] = loop { break m }; let q: *const i32 = loop { break r.as_ptr() }; r }
fn c1(b: bool) { let g: &dyn Fn(i32) -> i32 = loop { if b { break &id } break &id3 }; let h: &dyn Fn(i32) -> i32 = loop { break &id3 }; let i: &[u8] = 'a: { if b { break 'a &[1] } &[1, 2] }; let j: &[u8] = 'a: { &[1, 2] }; g(1) + h(1); }
fn c2(b: bool, s: &String, t: &str) { let g: &str = 'a: { if b { break 'a s } t }; let h: &str = 'a: { if b { break 'a t } s }; let i: &str = 'a: { if b { break 'a t } return }; let j: &str = 'a: { if b { break 'a "x" } "a" }; }
fn c4(b: bool, s: &mut String) -> &mut str { let r: &mut str = 'a: { if b { break 'a s } return s }; r }
fn sp_a(x: Option<&str>) -> i32 { match x { Some("k") => 1, _ => 2 } }
fn sp_b(x: &str) -> i32 { const A: &str = "aa"; match x { A => 1, "b" => 2, _ => 3 } }
fn sp_c(x: (u8, &str)) -> i32 { const A: (u8, &str) = (1, "aa"); match x { A => 1, (2, "zz") => 2, _ => 3 } }
}

// std's functions have Fn too (their ABI is written), `|x| n += x` with x an integer only later is builtin (gen.py's calls)
mod items {
use std::rc::Rc;
fn id(x: i32) -> i32 { x }
fn a1() -> i32 { let f = Box::new(id); (&f)(1) }
fn a2() -> i32 { let f = &&id; f(1) + (&&f)(2) }
fn a3() -> i32 { let f = &&&(id as fn(i32) -> i32); f(1) }
fn a4() -> i32 { let f = Rc::new(Rc::new(id)); f(1) + (&f)(2) + (&&f)(3) }
fn a5() -> i32 { let f = &&&|x: i32| x + 1; f(1) + (&f)(2) }
fn a6() -> i32 { let f = Rc::new(&&id); f(1) }
fn a7() -> i32 { let mut n = 3; let mut f: Box<dyn FnMut(i32) -> i32> = Box::new(|x| { n += x; n }); f(1); f(1) }
fn a8() -> i64 { let mut n = 3; let mut g = |x| { n += x; n = n + x; n -= x * 2; n }; g(1i64); let mut m = 0; m += 1; m = m << 2; g(m) }
fn a9() { let mut v = vec![1, 2]; let mut s = 0; v.iter().for_each(|x| s += x); v.iter_mut().for_each(|x| *x += 1); let t: u8 = (0..3).fold(0, |mut a, b| { a += b; a }); let u = [1u8, 2].iter().fold(0u8, |mut a, b| { a += *b; a }); let mut k = 7; let mut fs: Vec<Box<dyn FnMut(u16)>> = vec![]; fs.push(Box::new(|q| k ^= q)); }
fn b1(b: bool) -> i64 { let f = Box::new(i64::from); let g = &&i32::wrapping_abs; let h: i32 = (&&g)(-3); let k = if b { id } else { i32::wrapping_abs }; let l = [id, i32::wrapping_neg]; f(2i32) + (&f)(k(l[1](h))) as i64 }
}

// a literal's Box is unsized (its integer variable is no unknown type), a merged return reference's region (gen.py's breaks)
mod lits {
use std::fmt::Debug;
fn bb<T>(t: T) -> T { t }
fn g1(x: i32) -> i32 { x } fn g2(x: i32) -> i32 { x - 5 }
fn d1(c: i32) -> Box<dyn Fn(i32) -> i32> { if c > 1 { return Box::new(g2); } Box::new(move |x| x * c) }
fn d2(c: i32) -> Box<dyn Debug> { { if c > 1 { return Box::new(1); } Box::new('c') } }
fn d3(c: i32) -> Vec<Box<dyn Debug>> { if c == 1 { return vec![Box::new(1), Box::new('x')]; } vec![] }
fn d4(c: i32) -> Vec<Box<dyn Debug>> { vec![Box::new(1), Box::new('x')] }
fn d5(s: &String) { let f = || -> &dyn Debug { s }; f(); }
fn d6(c: i32) { let f = || -> &i32 { &c }; f(); }
fn d7(c: i32) { let f = || -> &[i32] { &[1, 2] }; f(); let g = || -> &[i32] { if c > 2 { &[1, 2] } else { &[] } }; g(); }
fn d8<'a>(v: &'a Vec<i32>, c: i32) -> &'a [i32] { if c > 1 { return &[7, 8, 9][1..]; } if c > 0 { return &[1, 2]; } v }
fn d9<'a>(v: &'a Vec<i32>, c: i32) -> &'a [i32] { if c > 1 { return &[7, 8, 9][1..]; } if c > 0 { v } else { v.as_slice() } }
fn e1(c: i32) { let r: fn(i32) -> i32 = if c == 1 { 'l1: loop { if c > 2 { break 'l1 ('l2: loop { if c > 3 { break 'l2 (i32::wrapping_neg); } break (g1); }); } break (g2); } } else { g2 }; }
fn e2(c: i32) { let r: Vec<Box<dyn Debug>> = loop { if c > 1 { break vec![Box::new(1), Box::new('x')]; } break vec![]; }; }
fn e3(c: i32) { let r: Vec<Box<dyn Debug>> = match c { 0 => vec![Box::new(1), Box::new('x')], 1 => { vec![] } _ => vec![Box::new(3)] }; }
fn e4(v: &Vec<i32>, s: &String, c: i32) { let r: &[i32] = loop { if c > 1 { break &[7, 8, 9][1..]; } if c > 0 { break &[]; } break v; }; let q: &dyn Debug = loop { if c > 1 { break s; } if c > 0 { break &1; } break v; }; }
fn e5(v: &Vec<i32>, s: &String, c: i32) { let q: &dyn Debug = 'a: { if c > 1 { break 'a s; } if c > 0 { break 'a &c; } v }; let z: &dyn Debug = if c > 3 { s } else { v }; let y: &dyn Debug = match c { 0 => s, 1 => &c, _ => v }; }
fn e6(s: &String, c: i32) { let f = || -> &dyn Debug { if c > 1 { return s; } if c > 2 { return &1; } &c }; f(); }
fn e7(s: &String, c: i32) { let f = || -> &str { if c > 1 { return s; } 'a: { if c > 2 { break 'a "x"; } s } }; f(); }
fn e8(c: i32) { let f = || -> Box<dyn Fn(i32) -> i32> { if c > 1 { return Box::new(g2); } Box::new(move |x| x * c) }; f(); }
trait One { fn sz(&self) -> usize; } impl One for u8 { fn sz(&self) -> usize { std::mem::size_of_val(self) } }
trait Two<T> { fn two(&self, t: T); } impl Two<u8> for i64 { fn two(&self, t: u8) {} } impl Two<u16> for i64 { fn two(&self, t: u16) {} }
fn h1() { let b: Box<dyn One> = Box::new(1); b.sz(); let r: &dyn One = &2; r.sz(); let v: Vec<Box<dyn One>> = vec![Box::new(1), Box::new(3)]; }
fn h2() { let b: std::rc::Rc<dyn Debug> = std::rc::Rc::new(1.5); let x: Box<dyn Two<u8>> = Box::new(5); x.two(3); let p: *const dyn Debug = &1 as *const i32; let q: Box<dyn Debug> = Box::new(None::<u8>.map_or(1, |x| 2)); }
fn h3() { let x = 7; let b: Box<dyn Debug> = Box::new(x); let y: u8 = x; let z = 9; let r: &dyn Debug = &z; let w: i64 = z; let m: Option<Box<dyn Debug>> = Some(Box::new(4)); }
}

// CoerceUnsized and Unsize as their impls have them: Rc<RefCell<dyn Tr>>, Weak, Pin, Ref, a struct's tail, pointers
mod unsz {
use std::fmt::Debug; use std::rc::{Rc, Weak}; use std::sync::{self, Arc, Mutex, RwLock}; use std::cell::{Cell, RefCell, Ref, RefMut}; use std::pin::Pin; use std::ptr::NonNull;
trait Tr { fn n(&self) -> i32; fn set(&mut self, x: i32) {} } struct S(i32); impl Tr for S { fn n(&self) -> i32 { self.0 } fn set(&mut self, x: i32) { self.0 = x; } } impl Tr for i64 { fn n(&self) -> i32 { *self as i32 } }
struct T3<'a, K, T: ?Sized> { k: K, r: &'a str, t: T } struct Tup<T: ?Sized>(u8, RefCell<T>);
fn q1(a: Rc<RefCell<S>>) -> Rc<RefCell<dyn Tr>> { a } fn q2(a: &Rc<RefCell<S>>) -> i32 { let b: Rc<RefCell<dyn Tr>> = a.clone(); let c = b.clone(); c.borrow_mut().set(4); let r = b.borrow().n(); r }
fn q3(x: &RefCell<dyn Tr>, m: &mut Mutex<dyn Tr>) { q3(x, m); let y: &RefCell<dyn Tr> = x; }
fn q4() -> Vec<Rc<RefCell<dyn Tr>>> { let v: Vec<Rc<RefCell<dyn Tr>>> = vec![Rc::new(RefCell::new(S(1))), Rc::new(RefCell::new(5))]; for x in &v { x.borrow_mut().set(3); } v }
fn q5() { let a: Arc<Mutex<dyn Tr>> = Arc::new(Mutex::new(S(1))); let b: Arc<RwLock<dyn Tr>> = Arc::new(RwLock::new(S(2))); a.lock().unwrap().set(3); let w: sync::Weak<Mutex<dyn Tr>> = Arc::downgrade(&a); let x: sync::Weak<S> = sync::Weak::new(); let y: sync::Weak<dyn Tr> = x; }
fn q6(a: &Rc<S>) { let w0 = Rc::downgrade(a); let w: Weak<dyn Tr> = w0; let v = Rc::downgrade(a) as Weak<dyn Tr>; let u: Rc<dyn Tr> = a.clone(); let t = Rc::clone(a) as Rc<dyn Tr>; }
fn q7() { let p: Pin<Box<dyn Tr>> = Box::pin(S(1)); let q: Pin<Box<dyn Tr>> = Box::pin(5); let r: Pin<Rc<dyn Tr>> = Rc::pin(S(3)); } fn q8(mut p: Pin<&mut S>) { let q: Pin<&mut dyn Tr> = p.as_mut(); let r: Pin<&dyn Tr> = p.as_ref(); }
fn q9(s: &S) { let c: Cell<&dyn Tr> = Cell::new(s); let d: Cell<&S> = Cell::new(s); let e: Cell<&dyn Tr> = d; let f: RefCell<Box<dyn Tr>> = RefCell::new(Box::new(S(1))); let g = RefCell::new(Box::new(S(1))); let h: RefCell<Box<dyn Tr>> = g; }
fn r1(x: &RefCell<S>) { let b: Ref<dyn Tr> = x.borrow(); drop(b); let m: RefMut<dyn Tr> = x.borrow_mut(); let n: NonNull<dyn Tr> = NonNull::<S>::dangling(); }
fn r2(a: &[u8; 3], s: &S, m: &mut [i32; 2], p: *const S, q: *mut [u8; 4], c: *const RefCell<S>) { let x: *const [u8] = a; let y: *const dyn Tr = s; let z: *mut [i32] = m; let w: *const dyn Tr = p; let v: *const [u8] = q; let u = s as *const dyn Tr; let t: *const RefCell<dyn Tr> = c; let k = c as *const RefCell<dyn Tr>; let l = a as *const [u8]; }
fn r3(t: &T3<u8, [i32; 3]>, u: &T3<u8, S>, v: Box<Tup<S>>) { let a: &T3<u8, [i32]> = t; let b: &T3<u8, dyn Tr> = u; let c: Box<Tup<dyn Tr>> = v; let d: Rc<T3<u8, [i32]>> = Rc::new(T3 { k: 1, r: "x", t: [1, 2] }); let e: &T3<u8, dyn Tr> = &T3 { k: 2, r: "", t: S(3) }; }
fn r4(b: bool, s: Rc<RefCell<S>>) { let r: Rc<RefCell<dyn Tr>> = if b { s.clone() } else { Rc::new(RefCell::new(7i64)) }; let o: Option<Rc<RefCell<dyn Tr>>> = Some(s.clone()); let m: Rc<RefCell<dyn Tr>> = match b { true => s, _ => r }; }
struct H { h: Rc<RefCell<dyn Tr>>, w: Option<Weak<RefCell<dyn Tr>>> } fn r5(s: Rc<RefCell<S>>) -> H { let w: Weak<RefCell<S>> = Rc::downgrade(&s); H { h: s, w: Some(w) } } fn r6(h: &mut H, s: Rc<RefCell<S>>) { h.h = s; h.w = None; r7(h.h.clone()); r7(Rc::new(RefCell::new(S(2)))); } fn r7(x: Rc<RefCell<dyn Tr>>) {}
fn s1(b: bool, x: Box<dyn Tr>, y: Box<dyn Tr>) { let r: Box<dyn Tr> = if b { Box::new(S(1)) } else { x }; let q: Box<dyn Tr> = Box::new(S(2)); let p: Box<dyn Tr> = if b { r } else { q }; let o = if b { p } else { y }; }
fn s2<'a>(b: bool, x: &'a dyn Tr, s: &'a S) -> &'a dyn Tr { let r: &dyn Tr = if b { s } else { x }; let q = match b { true => r, _ => x }; let p: &dyn Tr = match b { true => x, _ => if b { s } else { q } }; if b { return s; } if b { x } else { p } }
fn s3(b: bool) -> Box<dyn Tr> { let r: Box<dyn Tr> = Box::new(S(1)); if b { return r; } let q: Box<dyn Tr> = loop { if b { break Box::new(3); } break r; }; if b { Box::new(S(4)) } else { q } }
}

// a type variable known to be Sized is unsized to a trait object, never one itself
mod sized {
use std::fmt::Debug; use std::rc::Rc; use std::cell::RefCell;
trait Uno { fn u(&self) -> i32 { 1 } } impl Uno for Vec<u8> {}
fn t1() { let x = Default::default(); let b: Box<dyn Debug> = Box::new(x); let y: u8 = x; let z = None; let c: &dyn Debug = &z; let w: Option<u8> = z; }
fn t2() { let v = Vec::new(); let b: Rc<dyn Uno> = Rc::new(v); let e = Vec::new(); let r: &dyn Uno = &e; let k: Rc<RefCell<dyn Uno>> = Rc::new(RefCell::new(vec![])); }
fn t3(p: *mut dyn Debug) { let b = unsafe { Box::from_raw(p) }; let c: Box<dyn Debug> = b; }
fn t4(s: &str) { let x = s.parse().unwrap(); let b: Box<dyn Debug> = Box::new(x); let y: i32 = x; }
}

// an integer's or a float's variable where a trait, a trait object or an operator is asked
mod nums {
use std::fmt::{Debug, Display}; use std::rc::{Rc, Weak}; use std::sync::{Arc, Mutex, RwLock}; use std::cell::{Cell, RefCell}; use std::pin::Pin;
fn bb<T>(t: T) -> T { t }
trait One { fn sz(&self) -> usize { std::mem::size_of_val(self) } fn me(self) -> Self where Self: Sized { self } } impl One for u8 {}
trait Two { fn tw(&self) -> usize { 1 } } impl Two for u8 {} impl Two for i64 {}
trait Out { type A; fn out(self) -> Self::A; } impl Out for u16 { type A = String; fn out(self) -> String { String::new() } }
trait Fl { fn fl(&self) -> usize { 2 } } impl Fl for f32 {}
trait Bl { fn bl(&self) -> usize { 3 } } impl<T: Debug> Bl for T {}
struct S(i32); impl Debug for S { fn fmt(&self, f: &mut std::fmt::Formatter) -> std::fmt::Result { Ok(()) } }
fn one<T: One>(t: T) -> usize { t.sz() } fn two<T: Two + Copy>(t: T) -> usize { t.tw() } fn out<T: Out>(t: T) -> T::A { t.out() } fn fl(t: impl Fl) -> usize { t.fl() }
fn a1() -> usize { one(1) + fl(1.5) + out(3).len() + one(bb(2)) }
fn a2() -> usize { let x = 1; let y = 2.0; let r = &x; let d: &dyn One = r; let e: &dyn Fl = &y; d.sz() + e.fl() + 1.bl() + 2.5.bl() + x.bl() }
fn a3() { let a: [Box<dyn Debug>; 2] = [Box::new(1), Box::new(2.5)]; let b: Option<Box<dyn Debug>> = Some(Box::new(1)); let c: (Rc<dyn Debug>, Arc<dyn Debug>) = (Rc::new(1), Arc::new(2.5)); }
fn a4() { let a: Rc<RefCell<dyn Debug>> = Rc::new(RefCell::new(S(1))); let b: Rc<RefCell<dyn Debug>> = Rc::new(RefCell::new(1)); let c: Arc<Mutex<dyn Debug>> = Arc::new(Mutex::new(vec![1])); let r: &RefCell<dyn Debug> = &RefCell::new(2); }
fn a5() { let p: Pin<Box<dyn Debug>> = Box::pin(1); let q: Pin<Box<dyn Debug>> = Box::pin(S(1)); let w: Weak<dyn Debug> = Rc::downgrade(&Rc::new(1)) as Weak<dyn Debug>; let x: Rc<[i32]> = Rc::new([1, 2]); let y: Box<[Box<dyn Debug>]> = Box::new([Box::new(1), Box::new('c')]); }
fn a6() { let c: Cell<&dyn Debug> = Cell::new(&1); let v: Vec<&dyn Debug> = vec![&1, &2.5, &"x"]; let w: &[&dyn Debug] = &[&1, &'c']; let m: &mut dyn Debug = &mut 3; let o: Option<&dyn Debug> = Some(&4); }
fn a7(b: bool) { let mut n = 1; n = if b { 2 } else { 3 }; n = match n { 0 => 5, _ => n + 1 }; let k: u8 = n; let mut f = 1.0; f = if b { 2.0 } else { -f }; let g: f32 = f; n += 1; f *= 3.0; let z = loop { break 7; }; let q: i64 = z; }
fn a8(v: &[u8], n: u64) -> bool { let c = |a, b| a < b; let i = 1; let j = v[i]; let s = 1 << n; let t: u64 = s; let h = 3 << 2; let l: i16 = h; c(1, 2u8) && v.contains(&1) && &1 == &j && v.iter().any(|x| *x == 1 && x > &0) && v.len() == 3 }
fn a9(t: f32, y: u8) -> f32 { let a = 2.0 * t + -1.0 * t / 2.0; let m = Some(1).map(|x| x + y).unwrap_or(0).min(5); let k = 1.0f32.max(2.0); let s: f32 = [1.0, 2.0].iter().sum(); let p: u8 = (1..4).map(|x| x * 2).sum(); a + k + s + (3 as f32) + (m as f32) }
fn b1() { let x: i64 = 1.into(); let f: f64 = 2.into(); let s = 1.to_string() + &2.5.to_string(); let c = 3.clone(); let d: u8 = c; let e = 1.eq(&2); let o = 1.cmp(&2u16); let h = format!("{}", 1.max(2)); let u: u8 = 255.try_into().unwrap(); }
fn b2() -> (impl Debug, impl Display) { (1, 2.5) }
fn b3() -> Box<dyn Debug> { let x = if bb(true) { 1 } else { 2 }; Box::new(x) }
fn b4() { let f = || -> Box<dyn Debug> { Box::new(-1) }; f(); let r = Box::new(5) as Box<dyn Debug>; let e: Box<dyn std::any::Any> = Box::new(3); let p = &1 as *const i32; let q = &mut 2 as *mut _ as *mut i32; let z = Rc::new(2.5) as Rc<dyn Debug>; }
fn b5() { let mut v = Vec::new(); v.push(1); v.push(2u8); let mut m = std::collections::HashMap::new(); m.insert("a", 1); *m.entry("b").or_insert(0) += 1; let t: Option<&i64> = m.get("a"); let a = [0; 3]; let b: [u16; 3] = a; let (x, y) = (1, 2.0); let k: (u8, f32) = (x, y); for i in 0..3 { let _ = b[i]; } let w = [[0; 2]; 2]; let z: &[[u8; 2]] = &w; }
fn b6() { let a = Some(1); let b: Option<u8> = a; let e = if let Some(3) = a { 1 } else { 2 }; let n = -5; let m: i8 = n; let q = !0; let r: u32 = q; let v = (1, 2) == (3, 4u8); let c = 7 % 4 * 2 - 1; let d: i64 = c; let g = (1 + 2) as u8 as char; }
}

// projections of a literal's type, and literals settled later
mod outs {
use std::fmt::Debug; use std::ops::*; use std::collections::*;
trait Out { type A; fn out(self) -> Self::A; fn nx(&self, o: Self::A) {} } impl Out for u16 { type A = P; fn out(self) -> P { P { a: 1, b: vec![2] } } } struct P { a: i32, b: Vec<u8> } impl Deref for P { type Target = [i32; 2]; fn deref(&self) -> &[i32; 2] { &[1, 2] } }
trait It { type I: Iterator; fn it(self) -> Self::I; } impl It for i8 { type I = std::ops::Range<i64>; fn it(self) -> Range<i64> { 0..3 } }
trait Fo { type R; fn fo(self) -> Option<Self::R>; } impl Fo for u32 { type R = u8; fn fo(self) -> Option<u8> { None } } impl Fo for f32 { type R = (u8, String); fn fo(self) -> Option<(u8, String)> { None } }
trait Fr<T> { fn fr(t: T) -> Self; } impl Fr<u8> for P { fn fr(t: u8) -> P { t.fro() } } trait FrO { fn fro(self) -> P; } impl FrO for u8 { fn fro(self) -> P { P { a: 0, b: vec![] } } }
fn out<T: Out>(t: T) -> T::A { t.out() } fn it<T: It>(t: T) -> T::I { t.it() } fn fo<T: Fo>(t: T) -> Option<T::R> { t.fo() } fn pr<T: Out>(t: T) -> (T::A, T) where T: Copy { (t.out(), t) } fn sm<T: Add<Output = T>>(a: T, b: T) -> T { a + b } fn md<T, U>(a: T, b: U) -> T::Output where T: Mul<U> { a * b }
fn a1() -> i32 { let x = out(3).a; let y = out(4).b[0]; let z = out(5)[1]; let v = pr(6).0.b; let (p, q) = pr(7); let P { a, .. } = out(8); x + z + p.a + a }
fn a2() { for i in it(1) { let k = i + 1; } let s: i64 = it(2).map(|x| x * 2).sum(); let n = it(3).next().unwrap() + 1; let m = match fo(4) { Some(x) => x, None => 9 }; let w = fo(5).unwrap_or(1) + 2; if let Some((a, b)) = fo(1.5) { let l = b.len(); } }
fn a3() -> Option<u8> { let r = fo(3)?; let e = fo(2)?.wrapping_add(1); Some(r) }
fn a4() { let a = sm(1, 2); let b: u8 = sm(3, 4); let c = sm(1.5, 2.0) * 2.0; let d = md(2, 3); let e = md(1.0, 2.0); let f: i32 = md(4, 5); let g = P::fr(6).a; let h: P = Fr::fr(7); let i = md(std::time::Duration::new(1, 0), 3); }
fn a5() { let mut m: BTreeMap<_, Vec<_>> = BTreeMap::new(); m.entry(1).or_default().push(2.5); let k = m[&1][0]; let mut h = HashMap::new(); for (i, w) in ["a", "b"].iter().enumerate() { h.entry(*w).or_insert(0); *h.get_mut(w).unwrap() += i; } let t = (0..5).filter(|x| x % 2 == 0).map(|x| x as f64 * 0.5).fold(0.0, |a, b| a + b); let z = [3, 1, 2].iter().copied().max().unwrap(); let mut s = [3, 1]; s.sort_by(|a, b| b.cmp(a)); let i = [1.5, 2.5].iter().cloned().fold(f32::MIN, f32::max); }
fn a6() { let c = |x| x; let y = c(1); let f = |a: &mut Vec<_>| a.push(1); let mut v = vec![]; f(&mut v); v.push(3u8); let g = move || { let mut n = 0; n += 1; n }; let k: u16 = g(); let mut acc = 0; (1..=3).for_each(|i| acc += i * i); let r: i8 = acc; let o = Some(3).filter(|&x| x > 1).map_or(0, |x| -x); let p = [1, 2].map(|x| x + 1); let q: [u8; 2] = p; let st = vec![(1, 'a'), (2, 'b')].into_iter().unzip::<i32, char, Vec<_>, String>(); }
fn a7(n: usize) { let v = vec![0; n]; let s: &[u8] = &v; let i = 2; let w = &v[i..]; let x = v[i - 1] << 1; let y = v.iter().map(|x| *x as u32).sum::<u32>() + 1; let mut j = 0; while j < n { j += 1; } let z = 10 - 3 * j; let b = -(1 << 3) as i64; let c = 1 as f64 / 3.0; let d = 2.0_f32.powi(2) + 1.; let e = (1.0f64).max(2.0); let f = i32::pow(2, 3); let g = u8::from(true) + 1; }
}

// rust-front-diff-4-1224: one type of a struct's unsized tail unsized again; a closure's signature and kind by the bounds of the struct it is put in
mod again {
use std::sync::RwLock; trait Tr { fn n(&self) -> i32; } struct S(i32); impl Tr for S { fn n(&self) -> i32 { self.0 } } impl Tr for u8 { fn n(&self) -> i32 { 1 } } fn bb(b: bool) -> bool { b } struct T3<T: ?Sized> { k: u8, t: T }
fn a1() { let x: &'static T3<dyn Tr> = if bb(false) { &T3 { k: 1, t: 1u8 } } else { &T3 { k: 6, t: S(6) } }; }
fn a3() { let x: &T3<dyn Tr> = if bb(false) { &T3 { k: 1, t: 1u8 } } else { &T3 { k: 6, t: S(6) } }; }
fn a4() { let x: Box<RwLock<T3<dyn Tr>>> = loop { if bb(false) { break Box::new(RwLock::new(T3 { k: 1, t: 2u8 })); } break Box::new(RwLock::new(T3 { k: 71, t: S(71) })); }; }
fn a5() { let x: Box<T3<dyn Tr>> = loop { if bb(false) { break Box::new(T3 { k: 1, t: 2u8 }); } break Box::new(T3 { k: 71, t: S(71) }); }; }
struct Hold<F: Fn(&str) -> usize> { f: F } fn i1() -> usize { let h = Hold { f: |s| s.len() }; (h.f)("x") } struct Ht<F: Fn(&str) -> usize>(F); fn i2() -> usize { let h = Ht(|s| s.len()); (h.0)("x") }
struct Hw<A, F> where F: FnMut(A) -> A { a: A, f: F } fn i3() -> i32 { let mut h = Hw { a: 3, f: |x| x + 1 }; (h.f)(h.a) } enum En<F: Fn(u8) -> u8> { V { f: F }, W(F) } fn i4() { let e = En::V { f: |x| x }; let g = En::W(|x| x + 1); }
}

// rust-front-diff-4-1224: items of one name in two blocks, named in a format macro's arguments; the derives of a type inside a function's body
mod blocks {
fn a1() { { fn tw(k: u8) -> impl Fn(u8) -> u8 { move |x| x + k } println!("{}", tw(1)(2)); } { fn tw(k: i32) -> impl Fn(i32) -> i32 { move |x| x + k } println!("{}", tw(1)(2)); } }
fn a3() { { fn ev(k: u8) -> Option<u8> { Some(k) } println!("{:?} {:?}", ev(1), ev(2)); } { fn ev(k: i32) -> Option<i32> { Some(k) } println!("{:?} {:?}", ev(1), ev(2)); } }
fn a5() { { struct A(u8); impl A { fn n(&self) -> u8 { self.0 } const C: u8 = 1; } println!("{:?} {}", A(1).n(), A::C); } { struct A(i32); impl A { fn n(&self) -> i32 { self.0 } const C: i32 = 2; } println!("{:?} {}", A(1).n(), A::C); } }
fn a7() { { const K: u8 = 3; println!("{}", K); } { const K: i32 = 4; println!("{}", K); } }
fn d1() { #[derive(Clone, Copy, Debug, PartialEq)] struct A(i32); let a = A(1); let b = a; let c = a.clone(); println!("{:?} {}", a, b == c); }
fn d3(x: i32) { if x > 1 { #[derive(Debug, Default)] struct A { v: i32 } println!("{:?}", A::default()); } let f = || { #[derive(Clone)] enum B { X, Y(i32) } let b = B::Y(1); b.clone(); }; match x { 1 => { #[derive(PartialOrd, PartialEq)] struct C(u8); let y = C(1) < C(2); } _ => {} } }
fn d4() { let v = { #[derive(Clone, Copy)] struct A(i32); let a = A(1); let b = a; a.0 + b.0 }; for i in 0..2 { #[derive(Debug)] struct Q; println!("{:?}", Q); } unsafe { #[derive(Clone)] struct Z; Z.clone(); } }
fn d5() { mod k { #[derive(Debug, Clone)] pub struct M(pub u8); } let m = k::M(1); println!("{:?}", m.clone()); { fn inner() { #[derive(Debug)] struct I(u8); println!("{:?}", I(1)); } inner(); } }
fn ow(k: u8) -> impl std::fmt::Debug { k } fn o1() { println!("{:?} {:?}", ow(1), ow(2)); let x = ow(3); println!("{x:?}"); }
macro_rules! t4 { ($f:ident, $v:expr) => { fn $f() { fn h() -> i32 { $v } let z = $v; println!("{z} {}", h()); } } } t4!(j1, 3); t4!(j2, 4);
fn e2() { let k = 2; println!("{:?} {}", [1, 2].map(|x| x + k), { fn f() -> i32 { 1 } struct S(i32); f() + S(k).0 }); println!("{}", { fn f() -> u8 { 1 } struct S(u8); f() + S(2).0 }); }
struct Rv<'a, I: Iterator>(I, std::marker::PhantomData<&'a ()>); fn e1() { println!("{:?}", Rv([1u8].iter(), std::marker::PhantomData).0.next()); }
// a macro whose own body writes the path, in two blocks with an item of that name each
macro_rules! mf { () => { println!("{}", f()) } } macro_rules! mg { ($e:expr) => { println!("{} {}", $e, g()) } } macro_rules! mc { () => { println!("{} {}", A::C, A::n(1)) } }
macro_rules! ms { () => { println!("{:?} {}", A { v: 1 }, Vec::<A>::new().len() + std::mem::size_of::<A>()) } }
fn m1() { { fn f() -> i32 { 1 } mf!(); } { fn f() -> u8 { 2 } mf!(); } } fn m2() { { fn g() -> i32 { 1 } mg!(g()); } { fn g() -> u8 { 2 } mg!(g()); } } fn m3() { let f = || 1u16; { fn f() -> i64 { 6 } mf!(); println!("{}", f()); } println!("{}", f()); }
fn m4() { { struct A(u8); impl A { const C: u8 = 1; fn n(k: u8) -> u8 { k } } mc!(); } { struct A(i32); impl A { const C: i32 = 2; fn n(k: i32) -> i32 { k } } mc!(); } }
fn m5() { { #[derive(Debug)] struct A { v: u8 } ms!(); } { #[derive(Debug)] struct A { v: i32 } ms!(); } }
struct Hd<T>(T, u8); enum En<T> { A { t: T }, B } fn im() -> impl std::fmt::Debug + Clone { (1, "a") } fn o2() { let h = Hd(im(), 1); let e = En::A { t: im() }; let s = Some(im()); println!("{:?}", s.clone()); }
trait Tr { fn t(&self) -> i32; } impl Tr for i32 { fn t(&self) -> i32 { *self } } struct W<A, T: ?Sized> { a: A, t: T }
fn w1(p: *mut W<u8, [i32; 2]>) -> *const W<u8, [i32]> { p } fn w2(p: *mut W<u8, i32>) -> *const W<u8, dyn Tr> { p } fn w3(p: *mut W<u8, dyn Tr>) -> *const W<u8, dyn Tr> { p } fn w4(p: *mut W<u8, i32>) -> *const W<u8, i32> { p }
}

// rust-silent-1224: what the front did not know, or knew wrong, and went on with a default
mod quiet { use std::fmt::Debug;
pub struct S(pub i32); impl Drop for S { fn drop(&mut self) {} } #[derive(Clone)] pub struct K(i32); pub struct N { value: i32, ptr: u8 } fn eat(s: S) -> i32 { s.0 } type B<T> = Box<T>;
#[repr(i8)] pub enum E { A(S) = -1, B(S, S) = 1, C = 5 }
fn e1(e: E) -> i32 { match e { E::A(s) => eat(s), E::B(s, _) => eat(s), E::C => 0 } } fn e2(e: E, b: bool) -> i32 { match e { E::A(s) if b => eat(s), E::B(_, _) => 2, _ => 0 } }
#[repr(packed)] pub struct P(pub u8, pub S, pub S); #[repr(C, packed(2))] pub struct Q { a: u8, s: S, t: S } #[repr(packed)] pub struct R(pub u8, pub i32);
fn p1(p: P) {} fn p2(p: P) -> i32 { let P(_, a, _) = p; eat(a) } fn p3(q: Q, b: bool) -> i32 { if b { eat(q.t) } else { 0 } }
fn r1(r: R) -> i32 { let f = || r.1 + 1; f() } fn r2(mut r: R) -> i32 { let mut f = || { r.1 += 1; }; f(); r.1 }
#[repr(packed)] #[derive(Clone, Copy, Debug, PartialEq, PartialOrd, Default)] pub struct D { a: u8, b: u32 } #[repr(packed)] #[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)] pub struct T(u8, u32);
fn h1(a: Box<K>) -> i32 { a.0 } fn h2(a: std::rc::Rc<N>) -> u8 { a.ptr } fn h3(a: &std::cell::RefCell<N>) -> i32 { a.borrow().value } fn h4(b: Box<(fn(i32) -> i32, u8)>) -> i32 { (b.0)(3) } fn h5(a: Box<K>) -> i32 { let f = || a.0; f() }
pub mod inner { pub struct W<T>(pub T, u8); impl<T> std::ops::Deref for W<T> { type Target = T; fn deref(&self) -> &T { &self.0 } } } fn h6(w: inner::W<(i32, u16)>) -> u16 { w.1 }
fn d1(a: &B<B<B<B<B<B<B<B<B<B<K>>>>>>>>>>) -> i32 { let c = a.clone(); std::mem::size_of_val(&c) as i32 } fn d2(p: (i32, u8)) -> u8 { let r = &&&&&&&&&&&&p; r.1 }
fn c1() -> usize { c"\u{e9}\u{1F600}\x80".count_bytes() } fn c2() -> char { '\u{1_F6_00}' } const L7: usize = b'7' as usize; const LN: usize = b'\n' as usize; fn c3() -> [u8; L7] { [1; L7] } fn c4() -> [u8; LN] { [1; LN] }
mod own { pub const fn size_of<T>() -> usize { 3 } } const LS: usize = own::size_of::<u64>(); fn c5() -> [u8; LS] { [1; LS] }
fn mk_copy() -> impl Copy + Debug { 5u8 } fn show<T: Debug>(t: T) {} fn o1() { let a = mk_copy(); show(a); show(a); }
pub trait Cb: Fn(&str) -> usize {} impl<F: Fn(&str) -> usize> Cb for F {} fn cbt<F: Cb>(f: F) -> usize { f("abc") } fn b1() -> usize { cbt(|s| s.len()) }
}
// rust-silent-2-1224: a Fn trait by the supertraits of an expectation and of an object's or an opaque type's bounds; const fns run
mod supers {
trait Cm<T>: FnMut(T) -> T {} impl<T, F: FnMut(T) -> T> Cm<T> for F {}
trait Co: FnOnce() -> String {} impl<F: FnOnce() -> String> Co for F {}
trait Cb: Fn(&str) -> usize {} impl<F: Fn(&str) -> usize + ?Sized> Cb for F {}
trait Cx: Cb + Clone {} impl<F: Cb + Clone> Cx for F {}
trait Two: FnMut(i32) -> i32 {} impl<F: FnMut(i32) -> i32> Two for F {}
struct Dr(i32); impl Drop for Dr { fn drop(&mut self) {} }
fn rm(mut f: impl Cm<i32>) -> i32 { f(1); f(2) } fn ro(f: impl Co) -> String { f() } fn rt<F: Two>(mut f: F) -> i32 { f(1) + f(2) } fn rx<F: Cx>(f: F) -> usize { f.clone()("a") + f("bc") }
fn a1() -> i32 { let mut n = 0; rm(|x| { n += x; n }) + n } fn a2() -> i32 { rm(|x| x) } fn a3(d: Dr) -> i32 { rt(move |x| x + d.0) }
fn a4() -> String { let s = String::new(); ro(|| s) } fn a5(s: String) -> String { ro(|| s.clone()) } fn a6(s: String) -> String { ro(move || String::from("a")) }
fn a7(k: usize) -> usize { rx(|s| s.len() + k) } fn a8() -> i32 { let mut v = vec![1]; rt(|x| { v.push(x); v.len() as i32 }) }
fn b1(f: &dyn Cb) -> usize { f("abc") } fn b2(f: Box<dyn Cb>) -> usize { f("abc") } fn b3(f: &mut dyn Cm<i32>) -> i32 { f(1) + f(2) } fn b4(mut f: Box<dyn Two>) -> i32 { f(1) } fn b5(f: Box<dyn Co>) -> String { f() }
fn b6() -> usize { b1(&|s: &str| s.len()) + b2(Box::new(|s: &str| s.len())) } fn b7() -> usize { b1(&|s| s.len()) + b2(Box::new(|s| s.len())) }
fn c1() -> impl Cb { |s: &str| s.len() } fn c2() -> usize { c1()("abc") } fn c3() -> impl Two { let mut n = 0; move |x| { n += x; n } } fn c4() -> i32 { let mut f = c3(); f(1); f(2) } fn c5() -> impl Cb + Clone { |s| s.len() } fn c6() -> usize { let f = c5(); f("a") + f.clone()("b") }
fn c7(f: std::rc::Rc<dyn Cb>) -> usize { f("abc") } struct H { f: Box<dyn Cb>, g: Box<dyn Two> } fn c8(h: &mut H) -> i32 { (h.f)("a") as i32 + (h.g)(2) }
const fn three(n: usize) -> usize { let mut i = 0; let mut s = 0u8 as usize; while i < n { i += 1; if i == 2 { continue; } s += i; } s }
const fn fact(n: u32) -> u32 { if n == 0 { 1 } else { n * fact(n - 1) } }
const fn lp(n: u64) -> usize { let mut k = n; let r = loop { if k > 100 { break k; } k *= 2; }; return r as usize; }
const fn bits(mut x: u32) -> u8 { let mut n = 0; while x != 0 { n += (x & 1) as u8; x >>= 1; } n }
const fn neg(a: i32) -> i32 { let b: bool = a < 0; if !b && a % 2 == 1 { -a } else { a << 1 } }
const fn nest(n: usize) -> usize { let mut t = 0usize; let mut a = 0; 'o: loop { a += 1; let mut b = 0; while b < n { b += 1; if a * b > 6 { continue 'o; } if a > 4 { break 'o; } t += 1; } if a == n { break; } } t }
struct G<const N: usize>; struct Sc<const I: i32>; struct Dn<const N: usize> { v: [u8; N] }
impl<const N: usize> G<N> { fn n(&self) -> usize { N } }
const K: usize = three(5); const F: u32 = fact(5);
fn k1() -> [u8; K] { [0; K] } fn k2(g: G<{ three(4) }>) -> usize { g.n() } fn k3() -> [u8; fact(4) as usize] { [1; fact(4) as usize] } fn k4() -> [u8; lp(3)] { [2; lp(3)] }
fn k5() -> [u8; bits(0xff0f) as usize] { [3; 12] } fn k6(s: Sc<{ neg(3) }>, t: Sc<{ neg(-2) }>) -> i32 { 1 } fn k7() -> [u8; F as usize] { [0; F as usize] } fn k8() -> Dn<{ nest(4) }> { Dn { v: [1; nest(4)] } }
fn k9() -> usize { let x = [0u16; three(3)]; x.len() }
}

// `$crate` of a std macro was core's: println!, vec! had no meaning
// (rust-front-diff-4-1224: the merged type of blocks, arms, breaks and returns, and its region)
mod merged {
use std::fmt::Debug;
fn bb<T>(t: T) -> T { t }
fn g1(x: i32) -> i32 { x } fn g2(x: i32) -> i32 { x - 5 }
fn a1<'a>(s: &String, v: &'a Vec<i32>, c: i32) -> &'a [i32] { if c > 1 { return &[7, 8, 9][1..]; } if c > 0 { match c { 0 => v.as_slice(), 1 | 2 => { v } _ if c == 1 => &v[..1], _ => v.as_slice() } } else { if c < 0 { return &[1, 2]; } v } }
fn a2(s: &String, t: &str, c: i32) { let f = || -> Box<dyn Fn(i32) -> i32> { { if s.is_empty() { return Box::new(g2); } { if t.len() > 3 { return Box::new(g1); } Box::new(move |x| x * c) } } }; f(); }
fn a3(s: &String, c: i32) -> Box<dyn Fn(i32) -> i32> { { if s.is_empty() { return Box::new(g2); } Box::new(move |x| x * c) } }
fn a4(s: &String, c: i32) -> Box<dyn Fn(i32) -> i32> { if s.is_empty() { return Box::new(g2); } if c > 1 { return Box::new(g1); } Box::new(move |x| x * c) }
fn a5(s: &String, c: i32) -> Box<dyn Fn(i32) -> i32> { if s.is_empty() { return Box::new(g2); } if c > 1 { Box::new(g1) } else { Box::new(move |x| x * c) } }
fn a6(s: &String, t: &str, v: &Vec<i32>, c: i32) { let r: &dyn Debug = match c { 0 => s, 1 => &c, _ => { if c > 4 { v } else { &t } } }; let q: &dyn Debug = loop { if c > 1 { break match c { 0 => s, _ => &t }; } if c > 2 { break { let z: &dyn Debug = &c; z }; } break v; }; }
fn a7(s: &String, t: &str, v: &Vec<i32>, c: i32) { let f = || -> &dyn Debug { if c > 1 { return s; } if c > 3 { let z: &dyn Debug = v; return z; } if c > 7 { v } else { s } }; f(); let g = || -> &dyn Debug { if c > 1 { return s; } v }; let h = || -> &dyn Debug { { if c > 1 { return s; } } v }; }
fn b1<'a>(c: i32) -> &'a [i32] { if c > 2 { &[1, 2] } else { &[] } }
fn b2<'a>(c: i32) -> &'a [i32] { if c > 2 { &[1, 2] } else { &[3] } }
fn b3<'a>(c: i32) -> &'a [i32] { match c { 1 => &[1, 2], 2 => &[3], _ => &[4, 5] } }
fn b4(c: i32) { let g = || -> &[i32] { if c > 2 { &[1, 2] } else { &[] } }; g(); }
fn b5(c: i32) { let g = || -> &[i32] { if c > 2 { &[1, 2] } else { &[3] } }; g(); }
fn b6(c: i32) { let g = || -> &[i32] { match c { 1 => &[1, 2], 2 => &[3], _ => &[4, 5] } }; g(); }
fn b7(c: i32) { let g: &[i32] = if c > 2 { &[1, 2] } else { &[3] }; let h: &[i32] = match c { 1 => &[1, 2], 2 => &[3], _ => &[4, 5] }; }
fn b8<'a>(c: i32, v: &'a [i32], w: &'a [i32]) { let f = || -> &[i32] { if c > 2 { v } else { &[3] } }; f(); let g = || -> &[i32] { if c > 2 { v } else { w } }; g(); let h = || -> &[i32] { if c > 2 { &[1] } else { w } }; h(); }
fn b9<'a>(c: i32, v: &'a i32, w: &'a i32, s: &String) { let f = || -> &i32 { if c > 2 { v } else { w } }; f(); let g = || -> &str { if c > 2 { s } else { "" } }; g(); let h = || -> &str { if c > 2 { "" } else { s } }; h(); let i = || -> &dyn std::fmt::Debug { if c > 2 { s } else { v } }; i(); }
fn e1(c: i32) -> &'static i32 { if c > 3 { return &1; } if c > 4 { return &2; } &3 }
fn e2(c: i32) { let f = || -> &'static i32 { if c > 3 { return &1; } if c > 4 { return &2; } &3 }; f(); let g = |x: &i32| -> &'static i32 { if c > 3 { return &1; } &3 }; g(&1); }
fn e3(c: i32) { let r: &'static i32 = loop { if c > 3 { break &1; } if c > 4 { break &2; } break &3; }; let s: &'static str = if c > 1 { "a" } else { "b" }; let t: &'static str = match c { 1 => "a", 2 => s, _ => "c" }; }
fn e4(c: i32, s: &'static str) -> &'static str { if c > 1 { return s; } if c > 2 { return "a"; } match c { 1 => s, 2 => "b", _ => s } }
fn e5(c: i32, s: &'static str) { let f = || -> &'static str { if c > 1 { return s; } if c > 2 { return "a"; } match c { 1 => s, 2 => "b", _ => s } }; f(); }
fn k1<'a>(w: &'a Vec<i32>, v: &'a [i32], c: i32) -> &'a [i32] { let r: &'a [i32] = loop { if c > 1 { break w.as_slice(); } if c > 0 { break &[1, 2]; } break v; }; if c > 3 { return v; } if c > 4 { return r; } if c > 5 { return &[3]; } if c > 6 { return v; } r }
fn k2<'a>(v: &'a i32, c: i32) -> &'a i32 { if c > 3 { return v; } if c > 4 { return &*v; } if c > 5 { return &3; } if c > 6 { return v; } v }
fn k3(v: &i32, c: i32) { let f = |x: &i32| -> &'static i32 { if c > 3 { return &1; } if c > 4 { return &2; } &3 }; f(v); let g = || -> &i32 { if c > 3 { return v; } if c > 4 { return &2; } v }; g(); let h = || -> Option<&i32> { if c > 3 { return Some(v); } Some(&c) }; h(); let i = || { if c > 3 { return v; } if c > 4 { return &2; } v }; i(); }
fn h1<'a>(b: u8, s: &'a String, t: &'a str) -> &'a str { let r: &'a str = 'q: { if b == 1 { break 'q t } if b == 2 { break 'q "k" } if b == 3 { break 'q s } t }; r }
fn h2<'a>(b: u8, t: &'a str) -> &'a str { 'q: { if b == 1 { break 'q t } if b == 2 { break 'q t } t } }
fn h3(b: u8, s: &String, v: &Vec<i32>) { let r: &dyn Debug = 'q: { if b == 1 { break 'q s } if b == 2 { break 'q v } let z: &dyn Debug = &b; z }; let q: Box<dyn Debug> = 'q: { if b == 1 { break 'q Box::new(1) } if b == 2 { break 'q Box::new("a") } Box::new(2.5) }; }
fn h4(b: u8, s: &String, v: &mut Vec<i32>) { let r: &mut [i32] = 'q: { if b == 1 { break 'q v } if b == 2 { break 'q &mut v[1..] } &mut v[..] }; r[0] = 1; let k = 'q: { if b == 1 { break 'q "a" } if b == 2 { break 'q s.as_str() } "c" }; }
fn h5(b: bool, s: &str) -> &str { let f = |t: &'static str| -> &str { if b { return t } "x" }; loop { if b { break f("a") } if !b { break s } break "z" } }
fn h7<'a>(s: &'a str, v: &'a mut Vec<&'a str>, o: Option<&'a str>) { let w = v; w.push(s); w.push("a"); let p = o; let q = match p { Some(x) => x, None => "z" }; let mut l = vec![s]; l.push("b"); let k = l; let x: &str = k[0]; }
fn i1(b: u8, s: &str, v: &Vec<i32>) { let k = loop { if b == 1 { break "a" } if b == 2 { break s } break "c" }; let l = loop { if b == 1 { break s } break s }; let m = loop { break s }; let n = 'q: { if b == 1 { break 'q s } s }; let o = loop { if b == 1 { break 1 } if b == 2 { break 2u8 } break b }; }
fn i2(b: u8, s: &str) -> usize { (loop { if b == 1 { break "a" } break s }).len() + ('q: { if b == 1 { break 'q s } "x" }).len() }
fn i3(b: u8, v: &mut Vec<i32>, w: &mut Vec<i32>) { let k = loop { if b == 1 { break &mut *v } break &mut *w }; k.push(1); let r = 'q: { if b == 2 { break 'q None } if b == 3 { break 'q Some(1) } None }; let t = 'q: { if b == 2 { break 'q } if b == 1 { return } }; loop { if b == 3 { break } } }
fn i4(b: u8, s: &str) { let k = 'q: { if b == 1 { break 'q return } if b == 2 { break 'q s } "z" }; let l = loop { if b == 1 { break panic!() } if b == 2 { break s } break "e" }; let m = 'q: { if b == 1 { break 'q s } panic!("x") }; let n = 'q: { if b == 1 { break 'q s } return; }; }
fn i5(b: u8, s: &&str, v: &[Box<dyn Debug>]) { let k = loop { if b == 1 { break &v[0] } break &v[1] }; let l = loop { if b == 1 { break *s } break "z" }; let m = 'q: { for x in v { if b == 1 { break 'q x } } &v[0] }; let n = loop { if b == 1 { break b"a" } break b"c" }; let o = loop { if b == 1 { break &b } if b == 2 { break &1 } break &b }; }
fn j1(b: u8) { let k = loop { if b == 1 { break "a" } break "c" }; }
fn j2(b: u8) { let k = loop { if b == 1 { break b"a" } break b"c" }; }
fn j3(b: u8) { let k = 'q: { if b == 1 { break 'q b"a" } b"c" }; }
fn j4(b: u8) { let k = 'q: { if b == 1 { break 'q return } b"c" }; }
fn j5(b: u8, s: &str) { let k = 'q: { if b == 1 { break 'q return } if b == 2 { break 'q s } "z" }; }
fn j6(b: u8, s: &str) { let k = loop { if b == 1 { break panic!() } if b == 2 { break s } break "z" }; }
fn j7(b: u8, s: &str) { let k = loop { if b == 1 { break panic!() } break s }; }
fn j8(b: u8, s: &str) { let k: &str = loop { if b == 1 { break panic!() } break s }; let l: &str = match b { 1 => return, _ => s }; let m = match b { 1 => return, 2 => s, _ => "a" }; let n = if b == 1 { return } else { s }; }
fn j9(b: u8) { let l = loop { if b == 1 { break return; } break 3; }; }
fn ja(b: u8, s: &str) -> u8 { let k = 'q: { if b == 1 { break 'q return 1 } if b == 2 { break 'q return 2 } s }; let l: &[u8] = if b == 1 { b"a" } else { b"bc" }; let m: [&[u8; 1]; 2] = [b"a", b"c"]; let n: &[u8; 1] = match b { 1 => b"a", _ => b"c" }; let o = match b { 1 => b"a", _ => b"c" }; loop { if b == 1 { break return 3; } break; } let p = loop { if b == 1 { break return 4 } if b == 2 { break 5 } break b }; p }
fn l1(s: &String, t: &str, v: &Vec<i32>, c: i32) { let r: &dyn Debug = if c > 1 { &1 } else { &(1, 'c') }; let r: &dyn Debug = match c { 0 => if c > 2 { &1 } else { &(1, 'c') }, 1 => { let z: &dyn Debug = s; z } _ => &2 }; let r: &dyn Debug = match c { 1 => { loop { if c > 3 { break &"x"; } break &(1, 'c'); } } _ => &2 }; }
fn l2(s: &String, t: &str, v: &Vec<i32>, c: i32) { let r: &dyn Debug = match c { 0 => 'l3: { if c > 1 { break 'l3 &t; } v }, 1 => { let z: &dyn Debug = s; z } _ => v }; }
fn l3(v: &Vec<i32>, c: i32) { let r: &i32 = match c { 0 => 'l4: loop { loop { if c > 1 { break 'l4 ('l5: loop { break &v[0]; }); } break; } break ('l6: loop { break v.last().unwrap(); }); }, _ => { let z: &i32 = &c; z } }; }
fn l4(v: &Vec<i32>, c: i32) { let r: &i32 = match c { 0 => match c { 0 => &v[0], 1 => { { let z: &i32 = &c; z } } _ => { let z: &i32 = v.last().unwrap(); z } }, _ => &1 }; }
fn l5(v: &Vec<i32>, c: i32) { let r: &i32 = 'l1: loop { if c == 1 { break 'l1 ('l2: loop { if c > 2 { break 'l2 v.last().unwrap(); } break &c; }); } break ('l3: { if c > 3 { break 'l3 &v[0]; } &v[0] }); }; }
fn l6(s: &String, c: i32) -> Box<dyn Fn(i32) -> i32> { loop { if c > 1 { break (if c == 1 { 'l2: { if c > 5 { break 'l2 Box::new(|x| x + 1); } Box::new(g1) } } else { loop { if c > 2 { break Box::new(g2); } break Box::new(move |x| x * c); } }); } break ({ if s.is_empty() { return Box::new(move |x| x * c); } loop { if c > 3 { break Box::new(move |x| x * c); } break Box::new(g1); } }); } }
fn l7(s: &String, t: &str, v: &Vec<i32>, c: i32) { let r: &dyn Debug = loop { if c > 1 { break (if c > 3 { { let z: &dyn Debug = &"x"; z } } else { s }); } break (if s.is_empty() { s } else { match c { 0 => &(1, 'c'), 1 => { &(1, 'c') } _ => v } }); }; }
fn l8(s: &String, t: &str, c: i32) { let r: &str = 'l2: { if c > 3 { break 'l2 (match c { 0 => loop { if c > 1 { break "b".trim(); } break s; }, 1 => { loop { break "a"; } } _ => loop { if c > 2 { break "a"; } break "a"; } }); } loop { break t; } }; }
fn l9(o: &Option<i32>) { let f = |&x| x; f(&3i32); let g = |&(a, b)| a + b; g(&(1i32, 2i32)); let h = |&mut x: &mut i32| x; h(&mut 3); let i = |&o| -> i32 { o }; i(&4); let j = |x: &i32| *x; j(&3); let k = |x, y| { let z: &i32 = x; *z + y }; k(&3, 4); }
fn n1(s: &String, t: &str, v: &Vec<i32>, c: i32) { let f = || -> &dyn Debug { match c { 0 => { if c > 3 { return &"x"; } v }, 1 => { 'l5: { if c > 4 { break 'l5 (&"x"); } &1 } } _ => &2 } }; }
fn n2(v: &Vec<i32>, c: i32) { let f = || -> &dyn Debug { match c { 0 => 'l6: { if c == 1 { break 'l6 (v); } v }, _ => &1 } }; }
fn n3(v: &Vec<i32>, c: i32) { let f = || -> &dyn Debug { match c { 0 => v, _ => 'l7: { if c > 2 { break 'l7 (v); } &1 } } }; }
fn n4(v: &Vec<i32>, c: i32) { let f = || -> &dyn Debug { match c { 0 => { v } _ => &1 } }; let f = || -> &dyn Debug { match c { 0 => v, _ => { v } } }; let f = || -> &dyn Debug { match c { 0 => { v } _ => { v } } }; }
fn n5(v: &Vec<i32>, t: &str, c: i32) { let r: &dyn Debug = match c { 0 => if c > 1 { v } else { &t }, 1 | 2 => { &"x" } _ if c > 5 => loop { if c > 2 { break (&(1, 'c')); } break (&"x"); }, _ => loop { if c > 4 { break (&1); } break (v); } }; }
fn n6(v: &Vec<i32>, t: &str, c: i32) { let r: &dyn Debug = match c { 0 => { let z: &dyn Debug = 'l3: { if c > 1 { break 'l3 (&"x"); } &"x" }; z }, _ => v }; }
fn n7(s: &String, v: &Vec<i32>, t: &str, c: i32) { let r: &dyn Debug = match c { 0 => match c { 0 => &t, 1 => { &(1, 'c') } _ => s }, 1 => { match c { 0 => &(1, 'c'), 1 | 2 => { &"x" } _ => s } } _ => { let z: &dyn Debug = &"x"; z } }; }
fn n8(s: &String, v: &Vec<i32>, t: &str, c: i32) { let r: &dyn Debug = match c { 0 => if c > 2 { 'l2: { if c == 1 { break 'l2 (&t); } v } } else { match c { 0 => s, 1 | 2 => { s } _ => &t } }, _ => { v } }; }
fn n9(s: &String, v: &Vec<i32>, t: &str, c: i32) { let r: &dyn Debug = match c { 0 => { v } 1 => match c { 0 => &t, _ => s } _ => { v } }; let r: &dyn Debug = match c { 0 => { v } 1 => loop { if c > 3 { break &1; } break v; }, _ => { v } }; }
fn o1(x: [&'static str; 3]) {} fn o2(x: (u8, [&'static str; 2])) {} fn o3(x: &'static str, y: &str) {}
fn p1() { o1([bb("ab"), bb("c"), "d"]); }
fn p2() { o2((bb(1), [bb("ab"), bb("c")])); }
fn p3(s: &'static str) { o3(bb("a"), bb("b")); o3(s, s); o1([s, bb(s), s]); }
fn p4<'a>(s: &'a str) -> [&'a str; 2] { let x: [&'a str; 2] = [bb(s), s]; let y: [&str; 2] = [bb(s), bb("a")]; let z = [bb(s), bb("a"), s]; let w: (&'static str, u8) = (bb("a"), 1); [bb(s), bb("a")] }
fn p5(s: &'static str) -> [&'static str; 2] { let x: Option<&'static str> = Some(bb("a")); let v: Vec<&'static str> = vec![bb("a"), "b"]; [bb(s), bb("a")] }
fn p6(c: &i32, f: fn(i32) -> i32) { let x: [&dyn std::fmt::Debug; 3] = [&1, &"a", c]; let y: [Box<dyn Fn(i32) -> i32>; 2] = [Box::new(|x| x), Box::new(f)]; let z: [fn(i32) -> i32; 3] = [|x| x, p7, f]; let w: [Option<&dyn std::fmt::Debug>; 2] = [None, Some(c)]; let v: &[&dyn std::fmt::Debug] = &[c, &2]; let u: [&[i32]; 2] = [&[1], &[2, 3]]; let t: [&[i32]; 0] = []; let q: [i64; 3] = [1, 2, 3]; }
fn p7(x: i32) -> i32 { x }
fn p8(b: bool, s: &str) -> usize { let q: [&str; 3] = [if b { s } else { "a" }, match b { true => return 1, _ => s }, "z"]; let r: [&str; 2] = [return 2, s]; 1 }
}
mod itemtexts {
fn m1(q: *const u8) { assert!({ macro_rules! m { () => { *const u8 }; ($a:expr, $($b:tt)*) => ( $a + 1 ) } let q: m!() = q; q.is_null() }); }
fn m2(n: i32) { assert!({ #[allow(dead_code)] macro_rules! k [ ($x:ident) => { $x > 2 && true } ]; k!(n) }); assert!({ let y = n; y > 1 }); }
fn m3(n: u8) -> &'static str { macro_rules! s { () => { 1 } } stringify!({ macro_rules! m { () => { u8 } } n }) }
}

// (a program's own CoerceUnsized pointer)
mod own {
use std::ops::{CoerceUnsized, Deref}; use std::marker::{Unsize, PhantomData}; use std::ptr::NonNull; use std::pin::Pin;
trait Tr { fn n(&self) -> i32; } struct S(i32); impl Tr for S { fn n(&self) -> i32 { self.0 } }
struct Mb<T: ?Sized>(Box<T>); impl<T: ?Sized + Unsize<U>, U: ?Sized> CoerceUnsized<Mb<U>> for Mb<T> {}
struct Ar<T: ?Sized> { p: NonNull<T>, k: PhantomData<T> } impl<T: ?Sized + Unsize<U>, U: ?Sized> CoerceUnsized<Ar<U>> for Ar<T> {}
struct Wr<P>(u8, P); impl<P: CoerceUnsized<Q>, Q> CoerceUnsized<Wr<Q>> for Wr<P> {}
struct Rr<'a, T: ?Sized>(&'a T); impl<'a, 'b: 'a, T: ?Sized + Unsize<U>, U: ?Sized> CoerceUnsized<Rr<'a, U>> for Rr<'b, T> {}
struct No<T: ?Sized>(Box<T>);
impl<T: ?Sized> Deref for Mb<T> { type Target = T; fn deref(&self) -> &T { &self.0 } }
fn r1(x: Mb<S>) -> Mb<dyn Tr> { x }
fn r2(x: Mb<[u8; 3]>, b: bool) -> Mb<[u8]> { if b { return x; } let y: Mb<[u8]> = x; y }
fn r3(x: Ar<S>) -> Ar<dyn Tr> { let y: Ar<dyn Tr> = x; y }
fn r4(x: Wr<Mb<S>>, y: Wr<Box<S>>, z: Wr<&S>) { let a: Wr<Mb<dyn Tr>> = x; let b: Wr<Box<dyn Tr>> = y; let c: Wr<&dyn Tr> = z; }
fn r5<'a>(x: Rr<'a, S>) -> Rr<'a, dyn Tr> { x }
fn r7(x: No<dyn Tr>, y: Mb<dyn Tr>) -> (No<dyn Tr>, Mb<dyn Tr>) { let z: No<dyn Tr> = x; let w: Mb<dyn Tr> = y; (z, w) }
fn r8() -> i32 { let v: Vec<Mb<dyn Tr>> = vec![Mb(Box::new(S(1))), Mb(Box::new(S(2)))]; let m: Mb<dyn Tr> = Mb(Box::new(S(3))); let n = Mb(Box::new(S(4))); let o: Mb<dyn Tr> = n; o.n() + m.n() }
}
// (rust-run-takes-1224: a private trait of the library's, which the interface lacks, only bounds its own type there: no drop of the type,
// whose fields need none; vec::IntoIter's NonDrop decides an impl and stays unanswered)
mod privatebounds {
fn s1(s: &str) -> usize { let mut i = s.split_whitespace(); i.next(); let j = s.split_whitespace(); 1 }
fn s2(s: &str) { let i = s.split(|c: char| c == ' '); let j = s.split(&[' ', 'a']); let k = s.split(' '); }
fn s3(v: &[i32]) { let i = v.splitn(2, |x| *x == 0); let j = v.split(|x| *x == 0); }
fn s4(v: Vec<u8>, w: Vec<String>) { let z = v.into_iter().zip(w); }
fn s5(m: &mut std::collections::HashMap<i32, i32>) { use std::collections::hash_map::Entry; match m.entry(1) { Entry::Vacant(e) => { e.insert(2); } Entry::Occupied(_) => {} } }
}
fn main() {
    let v = vec![1, 2];
    println!("{v:?} {:?}", vec![0; 2]);
    eprint!("{}", format!("{:>4}", v.len()));
}
