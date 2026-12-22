//! rungs-by-hand, shape 6: a matrix by rows (../c/r6_matrix.c, the fixture's own code in the shapes of gcc's torture
//! pr38048-2.c:3 inv_J and of the Benchmarks Game's mandelbrot-3.c:42 row pointer).
//! - two_rows' `int a[][2]` is only indexed: a slice of rows, `&[[i32; 2]]`; a caller passing `big + 1` passes `&big[1..]`.
//! - rows' `bitmap + bytes_per_row * y` is a row of n, each written through its own pointer and never kept: the slice's
//!   `chunks_exact_mut(bytes_per_row)`, n of them.
//! Expected output: ../expected/r6_matrix.out.

fn two_rows(a: &[[i32; 2]]) -> i32 {
    let mut s = 0;
    for row in &a[..2] {
        s += row[0] * 10 + row[1];
    }
    s
}

fn local() -> i32 {
    let m = [[1, 2], [4, 8]];
    two_rows(&m)
}

fn rows(bitmap: &mut [u8], bytes_per_row: usize, n: usize) {
    for (y, row) in bitmap.chunks_exact_mut(bytes_per_row).take(n).enumerate() {
        for x in (0..bytes_per_row * 8).step_by(2) {
            row[x >> 3] |= ((if (x + y) % 3 == 0 { 3 } else { 1 }) << 6 >> (x & 7)) as u8;
        }
    }
}

fn main() {
    if local() != 60 {
        std::process::abort();
    }
    let big = [[10, 20], [30, 40], [50, 60]];
    println!("local {} big {} tail {}", local(), two_rows(&big), two_rows(&big[1..]));
    let mut bm = [0u8; 4 * 3];
    rows(&mut bm, 3, 4);
    for (i, b) in bm.iter().enumerate() {
        print!("{:02x}{}", b, if i % 3 == 2 { '\n' } else { ' ' });
    }
}
