//! c2r-tools' control (doc/core/SPEC.md §15.6.6), judged by rustfmt and clippy alone, never run; its counts are plant.expect's,
//! written by hand: each kind of rustfmt's changes once (join panic's block, break broken's parameters with
//! a comma after the last, indent, comma alone, semicolon, delims z's parentheses), each of the 13 lints
//! once, unused_parens twice (y and the `if`; z's stand around an operand, which rustc's rule leaves).
#![no_std]
#![no_main]
unsafe extern "C" {
    fn abort() -> !;
}
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    unsafe {
        abort()
    }
}
static mut CELL: i32 = 0;
fn needless(x: i32) -> i32 {
    if x > 0 {
        return x;
    }
    return -x;
}
fn casts(x: i32, y: u8) -> i32 {
    (x as i32) + y as i32
}
fn null() -> *const i32 {
    0 as *const i32
}
fn labels(mut n: i32) -> i32 {
    'a: while n > 3 {
        n -= 1;
    }
    'b: loop {
        if n == 0 {
            break 'b;
        }
        n -= 1
    }
    n
}
fn parens(x: i32) -> i32 {
    let y = (x + 1);
    let z = ((y)) + 1;
    if (y > 2) { z } else { x }
}
fn unneeded(x: i32) -> i32 {
    unsafe { x + 1 }
}
fn shared() -> &'static i32 {
    unsafe { &CELL }
}
fn braces(x: i32) -> i32 {
    let y = bound({ x + 1 });
    y * y
}
fn mutable(x: i32) -> i32 {
    let mut y = x + 1;
    y * y
}
fn semicolons(x: i32) -> i32 {
    let y = x + 1;;
    y * y
}
fn addrof(x: i32) -> i32 {
    *&x + 1
}
fn reborrow(x: &i32) -> &i32 {
    &*x
}
fn bound(x: i32) -> i32 {
    let y = x + 1;
    y
}
fn broken(aaaaaaaaaaaaaaaaaaaa: i32, bbbbbbbbbbbbbbbbbbbb: i32, cccccccccccccccccccc: i32, dddddddddd: i32) -> i32 {
    aaaaaaaaaaaaaaaaaaaa + bbbbbbbbbbbbbbbbbbbb + cccccccccccccccccccc + dddddddddd
}
fn indented() -> i32 {
      1
}
fn comma(x: i32,) -> i32 {
    x
}
fn semicolon(x: i32) {
    if x > 0 {
        return
    }
    needless(casts(labels(parens(unneeded(x))), 0) + broken(1, 2, 3, 4) + indented() + comma(1));
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    semicolon(braces(mutable(semicolons(addrof(*reborrow(&bound(3)))))));
    unsafe { *null() + *shared() }
}
