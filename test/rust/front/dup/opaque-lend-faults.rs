// rust-regions-3-1224: three right programs, each with its rule's planted fault, annotated with what the fault leaves
//# fault-lend-twice
// rf: fault rf-lend-twice
// rf: lines
fn twice<'a>(x: (&'a str, &'a str)) -> &str { x.0 } //~ E0106
fn main() {}
//# fault-unify-opaque
// rf: fault rf-unify-opaque
// rf: bodies
// rf: lines
trait Sh { fn area(&self) -> u32; }
struct Sq<'a>(&'a u32);
impl<'a> Sh for Sq<'a> { fn area(&self) -> u32 { self.0 * self.0 } }
fn mk<'a>(n: &'a u32) -> impl Sh + 'a { Sq(n) }
fn all<'b>(v: &'b [u32]) -> u32 { let shapes: Vec<_> = v.iter().map(mk).collect(); shapes.iter().map(|s| s.area()).sum() } //~ E0271
fn main() {}
//# fault-generalize-dyn
// rf: fault rf-generalize-dyn
// rf: bodies
// rf: lines
fn once(c: &dyn Fn(&mut i32), v: &mut i32) { c(v); c(v); }
fn twice(c: &dyn Fn(&mut i32), v: &mut i32) { let c = c; c(v); c(v); } //~ E0499
fn main() {}
