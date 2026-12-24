// rf: overflow-checks
// A std program whose own bodies must be rustc's (bin/rust-front std-rows; rustc's MIR of them beside it, stdrows.mir). Each function
// one difference of the random programs, named by what was wrong.
#![allow(warnings)]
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
fn main() {
    let v = vec![1, 2];
    println!("{v:?} {:?}", vec![0; 2]);
    eprint!("{}", format!("{:>4}", v.len()));
}
