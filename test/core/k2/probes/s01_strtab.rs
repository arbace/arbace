#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// rf: overflow-checks
// s01 (G2): C's string table as c2r prints it: string literals private statics [u8; N] with their NUL, a static mut array of
// *const u8 pointing at them (relocations), a repr(C) struct static holding a pointer and scalars, a pointer to a pointer
static STR_0: [u8; 4] = *b"abc\0";
static STR_1: [u8; 6] = *b"hello\0";
static STR_2: [u8; 1] = *b"\0";
static mut NAMES: [*const u8; 4] = [&raw const STR_0 as *const u8, &raw const STR_1 as *const u8, &raw const STR_2 as *const u8, core::ptr::null()];
#[repr(C)]
struct Entry { id: i32, name: *const u8, flags: u16 }
static mut ENTRY: Entry = Entry { id: 7, name: &raw const STR_1 as *const u8, flags: 0x8001 };
static mut PP: *const *const u8 = &raw const NAMES as *const *const u8;
#[inline(never)]
unsafe fn len(p: *const u8) -> i32 { let mut n: i32 = 0; while unsafe { *p.wrapping_add(n as usize) } != 0 { n = n.wrapping_add(1); } n }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    unsafe {
        let t = &raw const NAMES as *const *const u8;
        if len(*t) != 3 || len(*t.wrapping_add(1)) != 5 || len(*t.wrapping_add(2)) != 0 { return 1; }
        if !(*t.wrapping_add(3)).is_null() { return 2; }
        if *(*t.wrapping_add(1)).wrapping_add(4) != b'o' { return 3; }
        let e = &raw const ENTRY;
        if (*e).id != 7 || (*e).flags != 0x8001 || len((*e).name) != 5 { return 4; }
        if *PP != *t || len(*(*PP).wrapping_add(1)) != 5 { return 5; }
        (*(&raw mut NAMES))[2] = (*e).name;
        if len(*t.wrapping_add(2)) != 5 { return 6; }
    }
    0
}
