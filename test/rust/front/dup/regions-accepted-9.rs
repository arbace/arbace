//# regions-accepted-9
// rf: bodies
// rf: edition 2021
// rf: lines
#![allow(warnings)]
// before 2024 an opaque type holds only the lifetimes that its bounds name
fn st(v: &[i32]) -> impl Iterator<Item = i32> + 'static { let n = v.len() as i32; 0..n }
fn s1() -> impl Iterator<Item = i32> { let w = vec![1]; st(&w) }
fn s2(v: &[i32]) -> Box<dyn Iterator<Item = i32>> { let w = v.to_vec(); Box::new(st(&w)) }
fn ev<'a>(v: &'a [i32]) -> impl Iterator<Item = &'a i32> { v.iter() }
fn s3<'b>(v: &'b [i32]) -> impl Iterator<Item = &'b i32> { let w = vec![1]; let n = st(&w).count(); ev(v).take(n) }
fn main() {}
