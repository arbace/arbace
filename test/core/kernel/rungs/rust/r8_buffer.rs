//! rungs-by-hand, shape 8: a buffer that is written and returned (../c/r8_buffer.c, the fixture's own code in the shapes
//! of gcc's torture pr44852.c:2 sf and of musl's strcpy).
//! - carry(end, start) reads and writes the bytes from start up to end, backwards, and returns a pointer into them: the
//!   slice `&mut buf[start..end]`, the pointer returned its index (at most the slice's length less one, or 0).
//! - stamp returns its parameter unchanged on every path: the result is dropped and the caller uses its own array, so the
//!   caller's `p == b` is true and its `stamp(b + 4, ...) - 4` is `b`. Kept as a returned `&mut [u8]` it breaks the borrow
//!   rules at the caller (n8_buffer_keep.rs).
//! Expected output: ../expected/r8_buffer.out.

/// A decimal string incremented by one; the index of the last digit changed.
pub fn carry(s: &mut [u8]) -> usize {
    let mut p = s.len();
    while p > 0 {
        p -= 1;
        if s[p] != b'9' {
            s[p] += 1;
            return p;
        }
        s[p] = b'0';
    }
    0
}

fn stamp(dest: &mut [u8], tag: &[u8], n: i32) {
    let mut k = 0;
    for &c in tag {
        dest[k] = c;
        k += 1;
    }
    dest[k] = b'-';
    dest[k + 1] = (i32::from(b'0') + n % 10) as u8;
    dest[k + 2] = 0;
}

/// The bytes of a C string up to its 0.
fn cstr(b: &[u8]) -> &str {
    let n = b.iter().position(|&c| c == 0).unwrap_or(b.len());
    std::str::from_utf8(&b[..n]).unwrap()
}

fn main() {
    let mut s = *b"1299\0";
    for e in (1..=4).rev() {
        let r = carry(&mut s[..e]);
        println!("end {} -> {} {}", e, r, cstr(&s));
    }
    let mut t = *b"999\0";
    let r = carry(&mut t[..3]);
    println!("all nines -> {} {} {}", r, cstr(&t), i32::from(r == 0));

    let mut b = [0u8; 16];
    stamp(&mut b, b"run", 47);
    println!("{} {}", cstr(&b), 1); // C: p == b, stamp returns its parameter
    stamp(&mut b[4..], b"x", 3);
    println!("{}", cstr(&b));
}
