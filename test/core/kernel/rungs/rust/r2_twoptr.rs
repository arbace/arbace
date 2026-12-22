//! rungs-by-hand, shape 2: a two-pointer loop to an end pointer (../c/r2_twoptr.c, the fixture's own code in the shape of
//! gcc's torture 961125-1.c:2 begfield). The pair (p, end) is one slice, `&s[..]` from p to end; the moving pointers p and
//! q are indices into it, and the pointer returned is that index (the caller adds its own offset when it compares).
//! `fields` and `skip` are counts every caller passes non-negative: `usize`.
//! Expected output: ../expected/r2_twoptr.out.

/// The offset in `s` of the field after `fields` separators, then `skip` bytes more when they fit.
pub fn field_start(s: &[u8], sep: u8, mut fields: usize, skip: usize) -> usize {
    let end = s.len();
    let mut p = 0;
    while fields > 0 && p < end {
        let mut q = p;
        while q < end && s[q] != sep {
            q += 1;
        }
        p = if q < end { q + 1 } else { q };
        fields -= 1;
    }
    if end - p >= skip {
        p += skip;
    }
    p
}

fn main() {
    let s = b":ab";
    if field_start(&s[..3], b':', 1, 1) != 2 {
        std::process::abort();
    }
    println!("first: {}", field_start(&s[..3], b':', 1, 1));

    let line = b"alpha:beta:gamma:delta";
    for f in 0..=5 {
        for k in [0, 3] {
            println!("fields {} skip {} -> {}", f, k, field_start(line, b':', f, k));
        }
    }
    // a window that ends before the line does: end inside the array (the C's line + 6 .. line + 12)
    println!("window -> {}", 6 + field_start(&line[6..12], b':', 2, 9));
}
