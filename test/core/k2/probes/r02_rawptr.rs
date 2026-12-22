#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r02: raw pointers created and dereferenced with no pointer-to-pointer coercion: &raw mut, deref, usize arithmetic
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut a: [i32; 4] = [1, 2, 3, 4];
    let p: *mut i32 = &raw mut a[0];
    unsafe {
        *((p as usize + 4) as *mut i32) = 20;
        let q = (p as usize + 12) as *mut i32;
        *q = *q * 10;
        if a[1] + a[3] != 60 { return 1; }
        let b = p as usize as *mut u8;
        if *((b as usize + 4) as *mut u8) != 20 { return 2; }
    }
    0
}
