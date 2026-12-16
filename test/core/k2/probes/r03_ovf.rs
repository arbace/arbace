#![no_std]
#![no_main]
// (the panic handler c2r prints, §15.1: musl's abort, status 134; since G1 core's panic path runs to it)
unsafe extern "C" { fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { unsafe { abort() } }

// rf: overflow-checks
// r03: a plain + that overflows, run with overflow checks on (rustc's debug profile): the judge must see the panic
#[inline(never)] fn id32(x: i32) -> i32 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if id32(i32::MAX) + 1 == i32::MIN { 0 } else { 1 } }
