#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s14 (G11, found by c2r's round 7 on torture-execute/20050613-1): a repeat expression of length 0, `[0; 0]`, the value c2r
// printed for C's flexible array member and gcc's zero-length array (a `[T; 0]` field). rustc builds it (an empty array,
// its operand evaluated and dropped); rust-front's pipeline refused the module ("no body for main (a zero-length repeat)").
// The code the first failing check. (`size_of_val` is core's, outside c2r's vocabulary (G1): `z` is passed by value instead.)
#[repr(C)]
#[derive(Clone, Copy)]
struct D { a: i32, r: [i32; 0] }
fn take(z: [i32; 0]) -> i32 { let _ = z; 7 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let z: [i32; 0] = [0; 0];
    let d = D { a: 5, r: [0; 0] };
    if d.a != 5 { return 1; }
    if take(z) != 7 || core::mem::size_of::<[i32; 0]>() != 0 { return 2; }
    if core::mem::size_of::<D>() != 4 { return 3; }
    0
}
