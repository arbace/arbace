// u26 (queue 827's fix round, L3): std::env::set_var, `unsafe fn` from 2024 and deprecated-safe before
// (#[rustc_deprecated_safe_2024]), called outside an unsafe block in edition 2021: the lint deprecated_safe_2024's
// (allow-by-default), no E0133 (emit_deprecated_safe_fn_call); a mutant: deprecated-safe; twin u27.
// rf: edition 2021
// expect: ready
fn main() {
    std::env::set_var("ARBACE_U26", "1");
}
