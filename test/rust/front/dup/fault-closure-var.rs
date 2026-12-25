// rust-closure-regions-1225: a closure's result that its place knows by a variable, the variable's value with a `fn` pointer's own lifetime in it,
// taken for the closure's own binder's: a right program refused
//# fault-closure-var
// rf: fault rf-closure-var
// rf: bodies
// rf: lines
fn h6<'a>(m: Option<&for<'x> fn(&'x [&'a str]) -> Option<&'x &'a str>>, a: &[&'a str]) -> Option<&'a str> { m.and_then(|f| f(a)).copied() } //~ E0621
fn h7<'a>(m: Option<fn(&&'a str) -> &'a str>, a: &&'a str) -> &'a str { m.map(|f| f(a)).unwrap() }
fn main() {}
