/* The address of a caller's frame (doc/core/SPEC.md §15.36), refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: frame: __builtin_frame_address of a level that is not the constant 0: no caller's frame is known */
void *frame(void) { return __builtin_frame_address(1); }
