#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p16: goto's tier 3 as c2r would print it: a dispatch loop over a state variable (irreducible flow, Duff's device)
#[inline(never)]
fn duff(to: &mut [u8; 16], from: &[u8; 16], count: usize) {
    let mut st: u32 = (count % 4) as u32; let mut n = (count + 3) / 4; let mut i = 0usize;
    'd: loop {
        match st {
            0 => { to[i] = from[i]; i += 1; st = 3; continue 'd; }
            3 => { to[i] = from[i]; i += 1; st = 2; continue 'd; }
            2 => { to[i] = from[i]; i += 1; st = 1; continue 'd; }
            1 => { to[i] = from[i]; i += 1; n -= 1; if n > 0 { st = 0; continue 'd; } break 'd; }
            _ => unreachable!(),
        }
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let from = [1u8, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16];
    let mut to = [0u8; 16];
    duff(&mut to, &from, 13);
    if to[12] != 13 || to[13] != 0 { return 1; }
    0
}
