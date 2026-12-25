//# taken-loans
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
// a closure's tail given to a known type: whether it borrows the variable or what the variable points to
fn d1<'a>(b: &'a str) -> Box<dyn Fn() -> &'a str + 'a> { Box::new(|| b) } //~ E0373
fn main() {}
// a function whose signature lends, given to a library's: what it gives back is known by a projection of its type
fn first(s: &str) -> &str { s }
fn v5<'a, 'b>(v: &[&'b str], x: &'a str) -> Vec<&'a str> { v.iter().copied().map(first).collect() } //~ codeless
