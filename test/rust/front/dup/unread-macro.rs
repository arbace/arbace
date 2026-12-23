// rust-traits-1223: a glob of a module in a file the front does not read: std's macros stay std's; rustc 1.99.1's answer
#[path = "unread/decoder.rs"]
mod decoder;
use decoder::*;
fn main() {
    let v = vec![1u8];
    if v.is_empty() { unreachable!() }
    let _x: u8 = f();
}
