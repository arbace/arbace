// b233 (small-c-1230): a C string's pointer in a static's initializer, CStr::as_ptr evaluated as rustc's CTFE evaluates it: alone, cast, in a
// struct, in an array, of an empty string, through a const fn and stepped by wrapping_add; and a byte string's and a str's as_ptr
// expect: ready
// expect: prints ebb flood slack [] moon oon 5 neap spr|
#![no_std]
#![no_main]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[repr(C)] struct Turn { name: *mut u8, hours: i32 }
unsafe impl Sync for Turn {}
struct Label(*const core::ffi::c_char);
unsafe impl Sync for Label {}
static FIRST: Turn = Turn { name: c"ebb".as_ptr() as *mut u8, hours: 5 };
static TURNS: [Turn; 2] = [Turn { name: c"flood".as_ptr() as *mut u8, hours: 6 }, Turn { name: c"slack".as_ptr() as *mut u8, hours: 0 }];
static BLANK: Label = Label(c"".as_ptr());
const fn label(s: &'static core::ffi::CStr) -> Label { Label(s.as_ptr()) }
static CAUSE: Label = label(c"moon");
static REST: Label = Label(c"moon".as_ptr().wrapping_add(1));
static BYTES: Label = Label(b"-neap\0".as_ptr().wrapping_add(1) as *const core::ffi::c_char);
static LETTERS: Label = Label("spring".as_ptr() as *const core::ffi::c_char);
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    unsafe { printf(c"%s %s %s [%s] %s %s %d %s %.*s\n".as_ptr() as *const u8, FIRST.name, TURNS[0].name, TURNS[1].name, BLANK.0, CAUSE.0, REST.0, FIRST.hours, BYTES.0, 3i32, LETTERS.0); }
    0
}
