// rust-refuse-1223's cure: a module in a file the front does not read; what it lacks is not said (no E0432); rustc 1.99.1's answer
mod z { pub fn f() -> u16 { 2 } }
#[path = "unread/decoder.rs"]
mod decoder;
use decoder::f;
use z::*;
fn main() {
    let _x: u8 = f();
}
