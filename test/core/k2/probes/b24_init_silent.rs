#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b24 (item 424): what the initialization check must leave alone, each binding declared without an initializer and
// initialized on every path reaching its use: both arms of an `if`, every arm of a `match`, a `loop` assigning before its
// `break`, a labeled block's `break` and its fall-through, a block's own binding, a branch that returns, a branch that
// diverges (`panic!`), a `let`-`else`, a raw borrow and a closure's capture after the assignment. rustc 1.99.1 builds it
// (asked of main, .tmp/for-main/rf426's b24).
// expect: ready
#[inline(never)]
fn pick(c: i32) -> i32 {
    let z: i32;
    if c < 100 { z = 7; } else { return 9; }
    z
}
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let a: i32;
    if argc > 0 { a = 1; } else { a = 2; }
    let b: i32;
    match argc { 1 => b = 3, _ => b = 4 }
    let c: i32;
    loop { c = 5; break; }
    let d: i32;
    'blk: { if argc == 1 { d = 6; break 'blk; } d = 7; }
    let e: i32;
    e = a + b;
    let f: i32 = { let g: i32; g = 2; g };
    let Some(h) = (if argc > 0 { Some(argc) } else { None }) else { return 9 };
    let k: i32;
    let pk = { k = 8; &raw const k };
    let w: i32;
    w = 3;
    let cl = || w + 1;
    let n: i32;
    if argc >= 1 { n = 1; } else { panic!() }
    let sum = a + b + c + d + e + f + h + unsafe { *pk } + cl() + n + pick(argc);
    // 1 + 3 + 5 + 6 + 4 + 2 + 1 + 8 + 4 + 1 + 7
    if sum == 41 + argc { 0 } else { 1 }
}
