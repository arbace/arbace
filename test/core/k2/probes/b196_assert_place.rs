// rf: overflow-checks
#![no_std]
#![no_main]

// b196 (rust-run-takes-1224): an Assert's panic says the place of its operation, kept through the passes though they renumber the
// locals its message names (`a[0] += x` was at 0:0). The handler ends by a write to address 8 at rustc's place (139), by a function
// nobody defines at another (134, the probes' link's abort).
// expect: status 139
unsafe extern "C" { fn at_another() -> !; }

#[panic_handler]
fn panic(i: &core::panic::PanicInfo) -> ! {
    let w = i as *const core::panic::PanicInfo as *const [*const [u32; 6]; 2];
    let l = unsafe { (*w)[1] };
    if unsafe { (*l)[4] } == 22 && unsafe { (*l)[5] } == 5 { unsafe { *(8 as *mut u8) = 1; } }
    unsafe { at_another() }
}

#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let mut a = [250u8, 1];
    a[0] += argc as u8 * 6;
    a[1] as i32 + 20
}
