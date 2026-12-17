#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s12 (G12, found by c2r's round 7 on torture-execute/strct-pack-2): `#[repr(C, packed(N))]`, each field aligned at most N,
// the struct's alignment the least of N and its fields' greatest (gcc's packed and aligned(2) members, as c2r prints them).
// rustc gives P size 18, alignment 2, ap at offset 2; rust-front's layout gave the alignment 1, as `packed` alone (so c2r's
// layout line, asserting the checker's 2, was refused as E0080). `packed` alone (Q) is right. The code the first failing check.
#[repr(C, packed(2))]
#[derive(Clone, Copy)]
struct P { a: i16, ap: [*mut i16; 2] }
#[repr(C, packed)]
#[derive(Clone, Copy)]
struct Q { a: u8, b: u32 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    if core::mem::size_of::<Q>() != 5 { return 1; }
    if core::mem::align_of::<Q>() != 1 { return 2; }
    if core::mem::size_of::<P>() != 18 { return 3; }
    if core::mem::align_of::<P>() != 2 { return 4; }
    if core::mem::offset_of!(P, ap) != 2 { return 5; }
    0
}
