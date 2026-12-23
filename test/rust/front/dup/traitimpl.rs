// rust-dup-1222: a trait's impl with an item twice (E0201)
trait T { type A; const C: u8; fn m(); }
struct S;
impl T for S {
    type A = u8;
    type A = u16; //~ E0201
    const C: u8 = 1;
    const C: u8 = 2; //~ E0201
    fn m() {}
    fn m() {} //~ E0201
}
fn main() {}
