#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u02 (queue 827): u01's read in an unsafe block, and a union field written outside one (an assignment to a field of a
// Copy type is safe: check_unsafety's assignment_info), `&raw const` of a union field outside one (safe too).
// expect: ready
#[repr(C)]
#[derive(Clone, Copy)]
union W { all: u32, lo: u16 }
fn lo_of(v: u32) -> i32 { let mut w = W { all: 0 }; w.all = v; let _p = &raw const w.lo; (unsafe { w.lo }) as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if lo_of(0x12345678) == 0x5678 { 0 } else { 1 } }
