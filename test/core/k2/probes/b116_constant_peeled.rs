// b116 (rust-traits-2-1223; rustc: E0308; the review of this branch): a constant's path in a pattern against a reference to its type: no
// reference is peeled before a constant (pat.rs' AdjustMode::Pass). It was accepted.
// expect: refused E0308: mismatched types: a constant's pattern: expected `&core::option::Option<i32>`, found `core::option::Option<i32>`
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
const Z: Option<i32> = None;
fn z(x: &Option<i32>) -> i32 { match x { Z => 1, _ => 0 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 { z(&None) }
