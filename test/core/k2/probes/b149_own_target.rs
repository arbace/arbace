// expect: ready
// expect: prints 7|
// rust-silent-1224: a type that is its own Deref target has its field, no step past it is made
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct Se(u8); impl core::ops::Deref for Se { type Target = Se; fn deref(&self) -> &Se { self } }
fn own(x: Se) -> u8 { x.0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 { unsafe { printf(b"%d\n\0".as_ptr(), own(Se(7)) as i32); } 0 }
