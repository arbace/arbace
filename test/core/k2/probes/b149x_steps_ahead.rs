// expect: refused E0055
// rust-silent-1224: every step made before one is looked at (rf-deref-ahead): the recursion limit
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct Se(u8); impl core::ops::Deref for Se { type Target = Se; fn deref(&self) -> &Se { self } }
fn own(x: Se) -> u8 { x.0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 { unsafe { printf(b"%d\n\0".as_ptr(), own(Se(7)) as i32); } 0 }
