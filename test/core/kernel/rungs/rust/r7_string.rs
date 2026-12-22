//! rungs-by-hand, shape 7: a string to its 0 (../c/r7_string.c, the fixture's own code in the shape of musl's
//! src/stdlib/atoi.c:4, called on argv[1] as fannkuchredux.c:82 and fft.c:154 call atoi). Run with the argument "  -12".
//! `const char *s` is read forward only, never written, kept or compared, and every caller passes a 0-terminated string (a
//! literal, a char array holding a 0, an argument): `&[u8]`, the string's bytes; reading past the slice's end reads C's 0,
//! so a caller may pass the bytes before the 0 (`b"42"`, an argument) or the whole array the 0 stands in (`&buf`).
//! C's unsigned sum wraps: `wrapping_*` on `u32`.
//! Expected output: ../expected/r7_string.out.

use std::os::unix::ffi::OsStrExt;

/// ' ' and '\t'..='\r' (Rust's is_ascii_whitespace leaves out '\v').
fn blank(c: u8) -> bool {
    c == b' ' || (b'\t'..=b'\r').contains(&c)
}

pub fn parse_int(s: &[u8]) -> i32 {
    let at = |i: usize| s.get(i).copied().unwrap_or(0);
    let mut i = 0;
    let mut v: u32 = 0;
    let mut neg = false;
    while blank(at(i)) {
        i += 1;
    }
    if at(i) == b'-' || at(i) == b'+' {
        neg = at(i) == b'-';
        i += 1;
    }
    while at(i).is_ascii_digit() {
        v = v.wrapping_mul(10).wrapping_add(u32::from(at(i) - b'0'));
        i += 1;
    }
    (if neg { v.wrapping_neg() } else { v }) as i32
}

fn main() {
    let n = match std::env::args_os().nth(1) {
        Some(a) => parse_int(a.as_bytes()),
        None => 7,
    };
    const IN: [&[u8]; 11] = [
        b"42", b"  -17x", b"\x0b\t+8", b"+-3", b"", b"2147483647", b"-2147483648", b"2147483648", b"99999999999", b"0012",
        b" 1 2",
    ];
    println!("argv {}", n);
    for (i, s) in IN.iter().enumerate() {
        println!("[{}] {}", i, parse_int(s));
    }
    let mut buf = *b"123\0\0\0\0\0";
    buf[3] = b'4';
    println!("buf {}", parse_int(&buf));
}
