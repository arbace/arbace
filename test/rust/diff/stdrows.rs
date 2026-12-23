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

// `$crate` of a std macro was core's: println!, vec! had no meaning
fn main() {
    let v = vec![1, 2];
    println!("{v:?} {:?}", vec![0; 2]);
    eprint!("{}", format!("{:>4}", v.len()));
}
