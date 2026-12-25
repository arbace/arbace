// rust-regions-4-1225: a `fn` pointer whose own `for<'x>` is given no mark, annotated with what the fault leaves: the three wrong programs are taken
//# fault-ptr-names
// rf: fault rf-ptr-names
// rf: bodies
// rf: lines
fn u2<'a>(f: fn(&'a u8)) -> for<'x> fn(&'x u8) { f }
fn w1(f: for<'x> fn(&'x u8) -> &'x u8) { let r; { let x = 1; r = f(&x); } let _: &u8 = r; }
fn u4(f: fn(&u8) -> &u8) { let r; { let x = 1; r = f(&x); } let _: &u8 = r; }
fn u8_<'a>(x: &'a u8) -> &'static u8 { x } //~ codeless
fn main() {}
