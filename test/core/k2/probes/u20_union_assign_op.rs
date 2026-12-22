#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u20 (queue 827's fix round, M2; the review's n08): `w.lo += 1`: a compound assignment reads the union's field (AssignOp
// has no assignment_info); its write alone is safe (u02).
// expect: refused E0133: access to union field is unsafe and requires unsafe block
#[repr(C)]
#[derive(Clone, Copy)]
union W { all: u32, lo: u16 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let mut w = W { all: 0 }; w.lo += 1; 0 }
