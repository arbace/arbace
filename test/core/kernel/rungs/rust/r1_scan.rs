//! rungs-by-hand, shape 1: a scan over an array with a length (../c/r1_scan.c, the fixture's own code and task).
//! - short_days' three `const double *` are only indexed below n and never kept: `&[f64]`; every caller gives n places of each,
//!   so the length is the slice's own (`shelf.len()`) and a prefix is cut at the call.
//! - fill writes two arrays that no caller gives twice: `&mut [f64]` each.
//! Expected output: ../expected/r1_scan.out.

pub fn short_days(shelf: &[f64], sold: &[f64], broken: &[f64], mark: f64) -> i32 {
    let mut days = 0;
    for (i, &morning) in shelf.iter().enumerate() {
        if morning - sold[i] - broken[i] < mark {
            days += 1;
        }
    }
    days
}

pub fn fill(shelf: &mut [f64], sold: &mut [f64]) {
    for (i, (morning, day)) in shelf.iter_mut().zip(sold.iter_mut()).enumerate() {
        *morning = (40 - (i * 7 % 23) as i32) as f64;
        *day = (i % 4) as f64 * 2.5 + 3.0;
    }
}

fn main() {
    const DAYS: usize = 12;
    let mut shelf = [0.0; DAYS];
    let mut sold = [0.0; DAYS];
    let mut broken = [0.0; DAYS];

    fill(&mut shelf, &mut sold);
    for (b, s) in broken.iter_mut().zip(&sold) {
        *b = s * 0.125;
    }
    for mark in (5..=35).step_by(5) {
        println!("under {mark}: {} days", short_days(&shelf, &sold, &broken, f64::from(mark)));
    }
    println!("the first 5 days: {}", short_days(&shelf[..5], &sold[..5], &broken[..5], 22.5));
    println!("the last: {:.1} less {:.1}", shelf[DAYS - 1], sold[DAYS - 1]);
}
