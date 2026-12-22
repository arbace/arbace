#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q04: raw pointers with no core method: deref, explicit `as` casts between *mut/*const and usize, address arithmetic on
// usize (c2r's crt-address style), a null by `0 as *const T`
#[inline(never)]
unsafe fn sum(p: *const i32, n: usize) -> i32 {
    let mut s = 0i32; let mut i = 0usize;
    while i < n { s = s + unsafe { *((p as usize + i * 4) as *const i32) }; i = i + 1; }
    s
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut a: [i32; 4] = [1, 2, 3, 4];
    let p: *mut i32 = &raw mut a[0];
    unsafe {
        *((p as usize + 4) as *mut i32) = 20;
        let q = (p as usize + 12) as *mut i32;
        *q = *q * 10;
        if sum(p as *const i32, 4) != 64 { return 1; }
        let n = 0usize as *const u8;
        if n as usize != 0 { return 2; }
        let b = p as *mut u8;
        if *((b as usize + 4) as *const u8) != 20 { return 3; }
    }
    0
}
