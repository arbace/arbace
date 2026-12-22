#![no_std]
#![no_main]
unsafe extern "C" {
    fn printf(_: *mut i8, ...) -> i32;
}
static mut COUNT: i32 = 0;
static MSG: [u8; 4] = *b"%d\n\0";
fn add3(a: i32, b: i32, c: i32) -> i32 {
    a + b + c.wrapping_mul(2)
}
unsafe fn bump(p: *mut i32, n: i32) -> i32 {
    let q: *mut i32 = p.wrapping_add(n as usize);
    unsafe {
        *q = (*q).wrapping_add(1);
        COUNT = COUNT.wrapping_add(1)
    };
    unsafe { *q }
}
unsafe fn walk(n: i32) -> i32 {
    let mut s: i32 = 0;
    let mut st: u32 = 0;
    'go_skip: {
        if n < 0 {
            break 'go_skip;
        }
        s = 1;
    }
    'd: loop {
        match st {
            0 => {
                s = s.wrapping_add(n);
                st = 1;
                continue 'd;
            }
            _ => break 'd,
        }
    }
    unsafe { printf(&raw const MSG as *mut i8, s) };
    unsafe { bump(&raw mut s, 1) }
}
