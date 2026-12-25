// rust-closure-objects-1225: what an iterator's Item gives may be the bound's own: the first function taken
//# fault-closure-proj
// rf: fault rf-closure-proj
// rf: bodies
// rf: lines
trait Shape { fn name(&self) -> &str; }
struct Sq(String); impl Shape for Sq { fn name(&self) -> &str { &self.0 } }
fn e1() { let mut b: Vec<Box<dyn Shape>> = vec![Box::new(Sq("q".into()))]; let m: Vec<&str> = b.iter().map(|x| x.name()).collect(); b.clear(); println!("{m:?}"); }
fn e5(mut b: Vec<String>) { let m: Vec<&str> = b.iter().map(|x| x.trim()).collect(); b.clear(); println!("{m:?}"); } //~ E0502
fn main() {}
