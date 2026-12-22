#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p09: loop, while, labelled break 'a and continue 'a, a labelled block (goto's tier 1), a loop with continue (tier 2)
#[inline(never)]
fn f(n: i32) -> i32 {
    let mut r = 0;
    'outer: for i in 0..n {
        let mut j = 0;
        while j < n {
            if j == 3 { continue 'outer; }
            if i == 5 { break 'outer; }
            r += 1; j += 1;
        }
    }
    let v = 'blk: {
        if r > 10 { break 'blk r * 2; }
        r
    };
    let mut k = 0;
    'again: loop { k += 1; if k < 4 { continue 'again; } break; }
    v + k
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if f(10) == 34 { 0 } else { 1 } }
