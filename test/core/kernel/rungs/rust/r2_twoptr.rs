//! rungs-by-hand, shape 2: a two-pointer loop to an end pointer (../c/r2_twoptr.c, the fixture's own code and task). The pair
//! (p, end) is one slice, from p to end; the pointer that moves and the one it may not go back over are indices into it, and
//! the pointer returned is that index: the caller adds its own offset where it compares or prints.
//! Expected output: ../expected/r2_twoptr.out.

pub fn worth(s: &[u8], zero: u8, least: usize) -> usize {
    let keep = if s.len() >= least { least } else { s.len() };
    let mut p = 0;
    while p < s.len() && s[p] >= zero && s[p] <= zero + 9 {
        p += 1;
    }
    while p > keep && s[p - 1] == zero {
        p -= 1;
    }
    p
}

fn main() {
    let sum = b"7300";
    if worth(sum, b'0', 1) != 2 {
        std::process::abort();
    }
    if worth(sum, b'0', 3) != 3 || worth(&sum[..1], b'0', 6) != 1 {
        std::process::abort();
    }
    let text = "3.1400 m, 20.0000 kg, .5";
    let line = text.as_bytes();
    for least in (0..6).step_by(2) {
        let a = 2 + worth(&line[2..8], b'0', least);
        let b = 13 + worth(&line[13..24], b'0', least);
        println!("{least}: {} and {}", &text[..a], &text[10..b]);
    }
    println!("{} {}", 5 + worth(&line[5..5], b'0', 0), 13 + worth(&line[13..16], b'0', 1));
}
