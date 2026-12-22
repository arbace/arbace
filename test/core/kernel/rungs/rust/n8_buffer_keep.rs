//! rungs-by-hand, a negative: what breaks shape 8's returned buffer. stamp printed as C has it, returning its parameter,
//! with r8_buffer.c's caller, which keeps the result and uses its own array beside it.
//! Expected from rustc 1.99.1 (--edition 2024 --crate-type lib): error[E0502] (b borrowed as immutable while the &mut
//! returned by stamp is alive) at `p.as_ptr() == b.as_ptr()`, no other error. (`stamp(b + 4, ...) - 4` has no form at all:
//! a slice cannot be widened before its start.)

pub fn stamp<'a>(dest: &'a mut [u8], tag: &[u8], n: i32) -> &'a mut [u8] {
    let mut k = 0;
    for &c in tag {
        dest[k] = c;
        k += 1;
    }
    dest[k] = b'-';
    dest[k + 1] = (i32::from(b'0') + n % 10) as u8;
    dest[k + 2] = 0;
    dest
}

pub fn caller() -> (u8, bool) {
    let mut b = [0u8; 16];
    let p = stamp(&mut b, b"run", 47);
    let same = p.as_ptr() == b.as_ptr();
    (p[0], same)
}
