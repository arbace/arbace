// bitfield: the native emitter's arm64 forms at their edges (test/asm/encode-edges-arm64.ae); each line's text, the
// architecture's verdict (ok, refuse, either) and Arbace's: its word (little-endian bytes as llvm-mc -show-encoding prints
// them) or its refusal, judged by judge.sh (llvm-mc -triple=aarch64 -mattr=+fullfp16 -show-encoding, a line at a time;
// README.md): the same word, or both refusing; Arbace refusing alone is a refusal by name, never a fault.
ubfx	x0, x1, #0, #1	// ok ours: [0x20,0x00,0x40,0xd3]
ubfx	x0, x1, #0, #64	// ok ours: [0x20,0xfc,0x40,0xd3]
ubfx	x0, x1, #63, #1	// ok ours: [0x20,0xfc,0x7f,0xd3]
ubfx	x0, x1, #1, #63	// ok ours: [0x20,0xfc,0x41,0xd3]
ubfx	x0, x1, #32, #32	// ok ours: [0x20,0xfc,0x60,0xd3]
ubfx	x0, x1, #52, #12	// ok ours: [0x20,0xfc,0x74,0xd3]
ubfx	x0, x1, #0, #0	// refuse ours: refused
ubfx	x0, x1, #63, #2	// refuse ours: refused
ubfx	x0, x1, #64, #1	// refuse ours: refused
ubfx	x0, x1, #1, #64	// refuse ours: refused
ubfx	x0, x1, #-1, #2	// refuse ours: refused
ubfx	x30, xzr, #3, #5	// ok ours: [0xfe,0x1f,0x43,0xd3]
ubfx	w0, w1, #0, #1	// ok ours: [0x20,0x00,0x00,0x53]
ubfx	w0, w1, #0, #32	// ok ours: [0x20,0x7c,0x00,0x53]
ubfx	w0, w1, #31, #1	// ok ours: [0x20,0x7c,0x1f,0x53]
ubfx	w0, w1, #1, #31	// ok ours: [0x20,0x7c,0x01,0x53]
ubfx	w0, w1, #16, #16	// ok ours: [0x20,0x7c,0x10,0x53]
ubfx	w0, w1, #20, #12	// ok ours: [0x20,0x7c,0x14,0x53]
ubfx	w0, w1, #0, #0	// refuse ours: refused
ubfx	w0, w1, #31, #2	// refuse ours: refused
ubfx	w0, w1, #32, #1	// refuse ours: refused
ubfx	w0, w1, #1, #32	// refuse ours: refused
ubfx	w0, w1, #-1, #2	// refuse ours: refused
ubfx	w30, wzr, #3, #5	// ok ours: [0xfe,0x1f,0x03,0x53]
sbfx	x0, x1, #0, #1	// ok ours: [0x20,0x00,0x40,0x93]
sbfx	x0, x1, #0, #64	// ok ours: [0x20,0xfc,0x40,0x93]
sbfx	x0, x1, #63, #1	// ok ours: [0x20,0xfc,0x7f,0x93]
sbfx	x0, x1, #1, #63	// ok ours: [0x20,0xfc,0x41,0x93]
sbfx	x0, x1, #32, #32	// ok ours: [0x20,0xfc,0x60,0x93]
sbfx	x0, x1, #52, #12	// ok ours: [0x20,0xfc,0x74,0x93]
sbfx	x0, x1, #0, #0	// refuse ours: refused
sbfx	x0, x1, #63, #2	// refuse ours: refused
sbfx	x0, x1, #64, #1	// refuse ours: refused
sbfx	x0, x1, #1, #64	// refuse ours: refused
sbfx	x0, x1, #-1, #2	// refuse ours: refused
sbfx	x30, xzr, #3, #5	// ok ours: [0xfe,0x1f,0x43,0x93]
sbfx	w0, w1, #0, #1	// ok ours: [0x20,0x00,0x00,0x13]
sbfx	w0, w1, #0, #32	// ok ours: [0x20,0x7c,0x00,0x13]
sbfx	w0, w1, #31, #1	// ok ours: [0x20,0x7c,0x1f,0x13]
sbfx	w0, w1, #1, #31	// ok ours: [0x20,0x7c,0x01,0x13]
sbfx	w0, w1, #16, #16	// ok ours: [0x20,0x7c,0x10,0x13]
sbfx	w0, w1, #20, #12	// ok ours: [0x20,0x7c,0x14,0x13]
sbfx	w0, w1, #0, #0	// refuse ours: refused
sbfx	w0, w1, #31, #2	// refuse ours: refused
sbfx	w0, w1, #32, #1	// refuse ours: refused
sbfx	w0, w1, #1, #32	// refuse ours: refused
sbfx	w0, w1, #-1, #2	// refuse ours: refused
sbfx	w30, wzr, #3, #5	// ok ours: [0xfe,0x1f,0x03,0x13]
bfi	x0, x1, #0, #1	// ok ours: [0x20,0x00,0x40,0xb3]
bfi	x0, x1, #0, #64	// ok ours: [0x20,0xfc,0x40,0xb3]
bfi	x0, x1, #63, #1	// ok ours: [0x20,0x00,0x41,0xb3]
bfi	x0, x1, #1, #63	// ok ours: [0x20,0xf8,0x7f,0xb3]
bfi	x0, x1, #32, #32	// ok ours: [0x20,0x7c,0x60,0xb3]
bfi	x0, x1, #52, #12	// ok ours: [0x20,0x2c,0x4c,0xb3]
bfi	x0, x1, #0, #0	// refuse ours: refused
bfi	x0, x1, #63, #2	// refuse ours: refused
bfi	x0, x1, #64, #1	// refuse ours: refused
bfi	x0, x1, #1, #64	// refuse ours: refused
bfi	x0, x1, #-1, #2	// refuse ours: refused
bfi	x30, xzr, #3, #5	// ok ours: [0xfe,0x13,0x7d,0xb3]
bfi	w0, w1, #0, #1	// ok ours: [0x20,0x00,0x00,0x33]
bfi	w0, w1, #0, #32	// ok ours: [0x20,0x7c,0x00,0x33]
bfi	w0, w1, #31, #1	// ok ours: [0x20,0x00,0x01,0x33]
bfi	w0, w1, #1, #31	// ok ours: [0x20,0x78,0x1f,0x33]
bfi	w0, w1, #16, #16	// ok ours: [0x20,0x3c,0x10,0x33]
bfi	w0, w1, #20, #12	// ok ours: [0x20,0x2c,0x0c,0x33]
bfi	w0, w1, #0, #0	// refuse ours: refused
bfi	w0, w1, #31, #2	// refuse ours: refused
bfi	w0, w1, #32, #1	// refuse ours: refused
bfi	w0, w1, #1, #32	// refuse ours: refused
bfi	w0, w1, #-1, #2	// refuse ours: refused
bfi	w30, wzr, #3, #5	// ok ours: [0xfe,0x13,0x1d,0x33]
bfxil	x0, x1, #0, #1	// ok ours: [0x20,0x00,0x40,0xb3]
bfxil	x0, x1, #0, #64	// ok ours: [0x20,0xfc,0x40,0xb3]
bfxil	x0, x1, #63, #1	// ok ours: [0x20,0xfc,0x7f,0xb3]
bfxil	x0, x1, #1, #63	// ok ours: [0x20,0xfc,0x41,0xb3]
bfxil	x0, x1, #32, #32	// ok ours: [0x20,0xfc,0x60,0xb3]
bfxil	x0, x1, #52, #12	// ok ours: [0x20,0xfc,0x74,0xb3]
bfxil	x0, x1, #0, #0	// refuse ours: refused
bfxil	x0, x1, #63, #2	// refuse ours: refused
bfxil	x0, x1, #64, #1	// refuse ours: refused
bfxil	x0, x1, #1, #64	// refuse ours: refused
bfxil	x0, x1, #-1, #2	// refuse ours: refused
bfxil	x30, xzr, #3, #5	// ok ours: [0xfe,0x1f,0x43,0xb3]
bfxil	w0, w1, #0, #1	// ok ours: [0x20,0x00,0x00,0x33]
bfxil	w0, w1, #0, #32	// ok ours: [0x20,0x7c,0x00,0x33]
bfxil	w0, w1, #31, #1	// ok ours: [0x20,0x7c,0x1f,0x33]
bfxil	w0, w1, #1, #31	// ok ours: [0x20,0x7c,0x01,0x33]
bfxil	w0, w1, #16, #16	// ok ours: [0x20,0x7c,0x10,0x33]
bfxil	w0, w1, #20, #12	// ok ours: [0x20,0x7c,0x14,0x33]
bfxil	w0, w1, #0, #0	// refuse ours: refused
bfxil	w0, w1, #31, #2	// refuse ours: refused
bfxil	w0, w1, #32, #1	// refuse ours: refused
bfxil	w0, w1, #1, #32	// refuse ours: refused
bfxil	w0, w1, #-1, #2	// refuse ours: refused
bfxil	w30, wzr, #3, #5	// ok ours: [0xfe,0x1f,0x03,0x33]
ubfiz	x0, x1, #0, #1	// ok ours: [0x20,0x00,0x40,0xd3]
ubfiz	x0, x1, #0, #64	// ok ours: [0x20,0xfc,0x40,0xd3]
ubfiz	x0, x1, #63, #1	// ok ours: [0x20,0x00,0x41,0xd3]
ubfiz	x0, x1, #1, #63	// ok ours: [0x20,0xf8,0x7f,0xd3]
ubfiz	x0, x1, #32, #32	// ok ours: [0x20,0x7c,0x60,0xd3]
ubfiz	x0, x1, #52, #12	// ok ours: [0x20,0x2c,0x4c,0xd3]
ubfiz	x0, x1, #0, #0	// refuse ours: refused
ubfiz	x0, x1, #63, #2	// refuse ours: refused
ubfiz	x0, x1, #64, #1	// refuse ours: refused
ubfiz	x0, x1, #1, #64	// refuse ours: refused
ubfiz	x0, x1, #-1, #2	// refuse ours: refused
ubfiz	x30, xzr, #3, #5	// ok ours: [0xfe,0x13,0x7d,0xd3]
ubfiz	w0, w1, #0, #1	// ok ours: [0x20,0x00,0x00,0x53]
ubfiz	w0, w1, #0, #32	// ok ours: [0x20,0x7c,0x00,0x53]
ubfiz	w0, w1, #31, #1	// ok ours: [0x20,0x00,0x01,0x53]
ubfiz	w0, w1, #1, #31	// ok ours: [0x20,0x78,0x1f,0x53]
ubfiz	w0, w1, #16, #16	// ok ours: [0x20,0x3c,0x10,0x53]
ubfiz	w0, w1, #20, #12	// ok ours: [0x20,0x2c,0x0c,0x53]
ubfiz	w0, w1, #0, #0	// refuse ours: refused
ubfiz	w0, w1, #31, #2	// refuse ours: refused
ubfiz	w0, w1, #32, #1	// refuse ours: refused
ubfiz	w0, w1, #1, #32	// refuse ours: refused
ubfiz	w0, w1, #-1, #2	// refuse ours: refused
ubfiz	w30, wzr, #3, #5	// ok ours: [0xfe,0x13,0x1d,0x53]
sbfiz	x0, x1, #0, #1	// ok ours: [0x20,0x00,0x40,0x93]
sbfiz	x0, x1, #0, #64	// ok ours: [0x20,0xfc,0x40,0x93]
sbfiz	x0, x1, #63, #1	// ok ours: [0x20,0x00,0x41,0x93]
sbfiz	x0, x1, #1, #63	// ok ours: [0x20,0xf8,0x7f,0x93]
sbfiz	x0, x1, #32, #32	// ok ours: [0x20,0x7c,0x60,0x93]
sbfiz	x0, x1, #52, #12	// ok ours: [0x20,0x2c,0x4c,0x93]
sbfiz	x0, x1, #0, #0	// refuse ours: refused
sbfiz	x0, x1, #63, #2	// refuse ours: refused
sbfiz	x0, x1, #64, #1	// refuse ours: refused
sbfiz	x0, x1, #1, #64	// refuse ours: refused
sbfiz	x0, x1, #-1, #2	// refuse ours: refused
sbfiz	x30, xzr, #3, #5	// ok ours: [0xfe,0x13,0x7d,0x93]
sbfiz	w0, w1, #0, #1	// ok ours: [0x20,0x00,0x00,0x13]
sbfiz	w0, w1, #0, #32	// ok ours: [0x20,0x7c,0x00,0x13]
sbfiz	w0, w1, #31, #1	// ok ours: [0x20,0x00,0x01,0x13]
sbfiz	w0, w1, #1, #31	// ok ours: [0x20,0x78,0x1f,0x13]
sbfiz	w0, w1, #16, #16	// ok ours: [0x20,0x3c,0x10,0x13]
sbfiz	w0, w1, #20, #12	// ok ours: [0x20,0x2c,0x0c,0x13]
sbfiz	w0, w1, #0, #0	// refuse ours: refused
sbfiz	w0, w1, #31, #2	// refuse ours: refused
sbfiz	w0, w1, #32, #1	// refuse ours: refused
sbfiz	w0, w1, #1, #32	// refuse ours: refused
sbfiz	w0, w1, #-1, #2	// refuse ours: refused
sbfiz	w30, wzr, #3, #5	// ok ours: [0xfe,0x13,0x1d,0x13]
sxtw	x0, w1	// ok ours: [0x20,0x7c,0x40,0x93]
sxtw	x0, x1	// either ours: refused
sxtb	x0, w1	// ok ours: [0x20,0x1c,0x40,0x93]
sxtb	x0, x1	// either ours: refused
sxth	x0, w1	// ok ours: [0x20,0x3c,0x40,0x93]
sxth	x0, x1	// either ours: refused
sxtb	w0, w1	// ok ours: [0x20,0x1c,0x00,0x13]
sxtb	w30, wzr	// ok ours: [0xfe,0x1f,0x00,0x13]
sxth	w0, w1	// ok ours: [0x20,0x3c,0x00,0x13]
sxth	w30, wzr	// ok ours: [0xfe,0x3f,0x00,0x13]
uxtb	w0, w1	// ok ours: [0x20,0x1c,0x00,0x53]
uxtb	w30, wzr	// ok ours: [0xfe,0x1f,0x00,0x53]
uxth	w0, w1	// ok ours: [0x20,0x3c,0x00,0x53]
uxth	w30, wzr	// ok ours: [0xfe,0x3f,0x00,0x53]
uxtb	x0, w1	// either ours: refused
uxth	x0, w1	// either ours: refused
