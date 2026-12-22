#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u19 (queue 827's fix round, M2; the review's n05): a parameter's pattern destructuring a union reads (check_unsafety
// visits the params' patterns); a mutant: union-pat.
// expect: refused E0133: access to union field is unsafe and requires unsafe block
#[repr(C)]
#[derive(Clone, Copy)]
union W { all: u32, lo: u16 }
fn f(W { lo }: W) -> i32 { lo as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if f(W { all: 0x12345678 }) == 0x5678 { 0 } else { 1 } }
