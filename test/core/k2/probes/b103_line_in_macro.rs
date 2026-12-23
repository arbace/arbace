// b103 (rust-diff-1223; rustc's output; found by the review a29f): line!() and column!() in a macro's body, nested, and through a fragment:
// the outermost call's place in the file (the branch had given a line of the expansions' virtual file)
// expect: ready
// expect: prints 43 44 45 9 47 11 49 49 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
macro_rules! ln {
    () => {
        line!() as i64
    };
}
macro_rules! two {
    () => {

        ln!()
    };
}
macro_rules! at {
    () => {
        column!() as i64
    };
}
macro_rules! it {
    ($e:expr) => {
        $e as i64
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(ln!());
    p(line!() as i64);
    p(two!());
      p(at!());
    p(it!(line!()));
    p(it!(column!()));
    p(ln!()); p(two!());
    0
}
