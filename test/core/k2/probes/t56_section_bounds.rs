// t56 (link-section-1224): a module that walks a section of its own by ld's bounds is refused by name; the walk found nothing,
// in silence. rustc 1.99.1's program, its output `2 33`, ends in 233
// expect: line in the section mysec, whose bound __start_mysec the module asks for
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[used] #[unsafe(link_section = "mysec")] static A: u32 = 11;
#[used] #[unsafe(link_section = "mysec")] static B: u32 = 22;
unsafe extern "C" { #[link_name = "__start_mysec"] static START: u32; #[link_name = "__stop_mysec"] static STOP: u32; }
#[unsafe(no_mangle)] pub extern "C" fn main(_a: i32, _b: *const *const u8) -> i32 {
    let (s, e) = (&raw const START, &raw const STOP); let n = (e as usize - s as usize) / 4;
    let mut t = 0u32; let mut i = 0; while i < n { t += unsafe { *s.add(i) }; i += 1; }
    (n as u32 * 100 + t) as i32
}
