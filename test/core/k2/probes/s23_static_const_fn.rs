#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s23 (rust-pack-2-1223; doc/core/SPEC.md §15.6.10): a static whose initializer calls the program's own const fn: at a const
// argument, over a byte string by a loop (c2r_rt::chars as c2r prints it), one that calls another, one of integers.
// Each check its own exit status; rustc 1.99.1 (debug and -O): 0
// expect: status 0
pub const fn chars<const N: usize>(s: &[u8; N]) -> [i8; N] {
    let mut r = [0; N];
    let mut i = 0;
    while i < N {
        r[i] = s[i] as i8;
        i = i + 1
    }
    r
}
const fn words(s: &[u16; 3]) -> [u32; 3] {
    let mut r = [7; 3];
    let mut i = 1;
    while i < 3 { r[i] = s[i] as u32 * 65536; i += 1; }
    r
}
const fn square(x: i32) -> i32 { x * x }
const fn hyp(a: i32, b: i32) -> i32 { square(a) + square(b) }
static A: [i8; 5] = chars(b"more\0");
static B: [i8; 4] = chars(b"\xff\x80\x7f\0");
static C: [i8; 1] = chars(b"\0");
static W: [u32; 3] = words(&[1, 2, 65535]);
static H: i32 = hyp(3, -4);
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let i = argc as usize;
    if A[0] != 109 || A[i] != 111 || A[4] != 0 { return 1; }
    if B[0] != -1 || B[i] != -128 || B[2] != 127 || B[3] != 0 { return 2; }
    if C[i - 1] != 0 { return 3; }
    if W[0] != 7 || W[i] != 131072 || W[2] != 4294901760 { return 4; }
    if H != 25 { return 5; }
    0
}
