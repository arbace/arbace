//# taken-loans
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
// a closure's tail given to a known type: whether it borrows the variable or what the variable points to
fn d1<'a>(b: &'a str) -> Box<dyn Fn() -> &'a str + 'a> { Box::new(|| b) } //~ E0373
fn main() {}
