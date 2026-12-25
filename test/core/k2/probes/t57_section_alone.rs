// t57 (link-section-1224): objects in a section whose bounds nothing asks for: the section changes nothing. rustc 1.99.1: 33
// expect: status 33
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[used] #[unsafe(link_section = "mysec")] static A: u32 = 11;
#[used] #[unsafe(link_section = "mysec")] static B: u32 = 22;
#[unsafe(no_mangle)] pub extern "C" fn main(_a: i32, _b: *const *const u8) -> i32 { (A + B) as i32 }
