// addsub-reg: the native emitter's arm64 forms at their edges (test/asm/encode-edges-arm64.ae); each line's text, the
// architecture's verdict (ok, refuse, either) and Arbace's: its word (little-endian bytes as llvm-mc -show-encoding prints
// them) or its refusal, judged by judge.sh (llvm-mc -triple=aarch64 -mattr=+fullfp16 -show-encoding, a line at a time;
// README.md): the same word, or both refusing; Arbace refusing alone is a refusal by name, never a fault.
add	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0x8b]
add	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0x8b]
add	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0x8b]
add	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0x8b]
add	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0x8b]
add	x0, x1, x2, lsl #64	// refuse ours: refused
add	x0, x1, x2, lsl #-1	// refuse ours: refused
add	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0x8b]
add	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0x8b]
add	x0, x1, x2, lsr #64	// refuse ours: refused
add	x0, x1, x2, lsr #-1	// refuse ours: refused
add	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0x8b]
add	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0x8b]
add	x0, x1, x2, asr #64	// refuse ours: refused
add	x0, x1, x2, asr #-1	// refuse ours: refused
add	x0, x1, x2, ror #1	// refuse ours: refused
add	x0, sp, x2	// either ours: [0xe0,0x63,0x22,0x8b]
add	sp, x1, x2	// either ours: [0x3f,0x60,0x22,0x8b]
add	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x0b]
add	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x0b]
add	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x0b]
add	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x0b]
add	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x0b]
add	w0, w1, w2, lsl #32	// refuse ours: refused
add	w0, w1, w2, lsl #-1	// refuse ours: refused
add	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x0b]
add	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x0b]
add	w0, w1, w2, lsr #32	// refuse ours: refused
add	w0, w1, w2, lsr #-1	// refuse ours: refused
add	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x0b]
add	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x0b]
add	w0, w1, w2, asr #32	// refuse ours: refused
add	w0, w1, w2, asr #-1	// refuse ours: refused
add	w0, w1, w2, ror #1	// refuse ours: refused
add	w0, wsp, w2	// either ours: [0xe0,0x43,0x22,0x0b]
add	wsp, w1, w2	// either ours: [0x3f,0x40,0x22,0x0b]
sub	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0xcb]
sub	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0xcb]
sub	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0xcb]
sub	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0xcb]
sub	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0xcb]
sub	x0, x1, x2, lsl #64	// refuse ours: refused
sub	x0, x1, x2, lsl #-1	// refuse ours: refused
sub	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0xcb]
sub	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0xcb]
sub	x0, x1, x2, lsr #64	// refuse ours: refused
sub	x0, x1, x2, lsr #-1	// refuse ours: refused
sub	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0xcb]
sub	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0xcb]
sub	x0, x1, x2, asr #64	// refuse ours: refused
sub	x0, x1, x2, asr #-1	// refuse ours: refused
sub	x0, x1, x2, ror #1	// refuse ours: refused
sub	x0, sp, x2	// either ours: [0xe0,0x63,0x22,0xcb]
sub	sp, x1, x2	// either ours: [0x3f,0x60,0x22,0xcb]
sub	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x4b]
sub	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x4b]
sub	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x4b]
sub	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x4b]
sub	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x4b]
sub	w0, w1, w2, lsl #32	// refuse ours: refused
sub	w0, w1, w2, lsl #-1	// refuse ours: refused
sub	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x4b]
sub	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x4b]
sub	w0, w1, w2, lsr #32	// refuse ours: refused
sub	w0, w1, w2, lsr #-1	// refuse ours: refused
sub	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x4b]
sub	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x4b]
sub	w0, w1, w2, asr #32	// refuse ours: refused
sub	w0, w1, w2, asr #-1	// refuse ours: refused
sub	w0, w1, w2, ror #1	// refuse ours: refused
sub	w0, wsp, w2	// either ours: [0xe0,0x43,0x22,0x4b]
sub	wsp, w1, w2	// either ours: [0x3f,0x40,0x22,0x4b]
adds	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0xab]
adds	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0xab]
adds	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0xab]
adds	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0xab]
adds	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0xab]
adds	x0, x1, x2, lsl #64	// refuse ours: refused
adds	x0, x1, x2, lsl #-1	// refuse ours: refused
adds	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0xab]
adds	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0xab]
adds	x0, x1, x2, lsr #64	// refuse ours: refused
adds	x0, x1, x2, lsr #-1	// refuse ours: refused
adds	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0xab]
adds	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0xab]
adds	x0, x1, x2, asr #64	// refuse ours: refused
adds	x0, x1, x2, asr #-1	// refuse ours: refused
adds	x0, x1, x2, ror #1	// refuse ours: refused
adds	x0, sp, x2	// either ours: [0xe0,0x63,0x22,0xab]
adds	sp, x1, x2	// refuse ours: refused
adds	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x2b]
adds	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x2b]
adds	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x2b]
adds	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x2b]
adds	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x2b]
adds	w0, w1, w2, lsl #32	// refuse ours: refused
adds	w0, w1, w2, lsl #-1	// refuse ours: refused
adds	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x2b]
adds	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x2b]
adds	w0, w1, w2, lsr #32	// refuse ours: refused
adds	w0, w1, w2, lsr #-1	// refuse ours: refused
adds	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x2b]
adds	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x2b]
adds	w0, w1, w2, asr #32	// refuse ours: refused
adds	w0, w1, w2, asr #-1	// refuse ours: refused
adds	w0, w1, w2, ror #1	// refuse ours: refused
adds	w0, wsp, w2	// either ours: [0xe0,0x43,0x22,0x2b]
adds	wsp, w1, w2	// refuse ours: refused
subs	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0xeb]
subs	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0xeb]
subs	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0xeb]
subs	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0xeb]
subs	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0xeb]
subs	x0, x1, x2, lsl #64	// refuse ours: refused
subs	x0, x1, x2, lsl #-1	// refuse ours: refused
subs	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0xeb]
subs	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0xeb]
subs	x0, x1, x2, lsr #64	// refuse ours: refused
subs	x0, x1, x2, lsr #-1	// refuse ours: refused
subs	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0xeb]
subs	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0xeb]
subs	x0, x1, x2, asr #64	// refuse ours: refused
subs	x0, x1, x2, asr #-1	// refuse ours: refused
subs	x0, x1, x2, ror #1	// refuse ours: refused
subs	x0, sp, x2	// either ours: [0xe0,0x63,0x22,0xeb]
subs	sp, x1, x2	// refuse ours: refused
subs	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x6b]
subs	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x6b]
subs	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x6b]
subs	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x6b]
subs	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x6b]
subs	w0, w1, w2, lsl #32	// refuse ours: refused
subs	w0, w1, w2, lsl #-1	// refuse ours: refused
subs	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x6b]
subs	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x6b]
subs	w0, w1, w2, lsr #32	// refuse ours: refused
subs	w0, w1, w2, lsr #-1	// refuse ours: refused
subs	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x6b]
subs	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x6b]
subs	w0, w1, w2, asr #32	// refuse ours: refused
subs	w0, w1, w2, asr #-1	// refuse ours: refused
subs	w0, w1, w2, ror #1	// refuse ours: refused
subs	w0, wsp, w2	// either ours: [0xe0,0x43,0x22,0x6b]
subs	wsp, w1, w2	// refuse ours: refused
and	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0x8a]
and	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0x8a]
and	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0x8a]
and	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0x8a]
and	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0x8a]
and	x0, x1, x2, lsl #64	// refuse ours: refused
and	x0, x1, x2, lsl #-1	// refuse ours: refused
and	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0x8a]
and	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0x8a]
and	x0, x1, x2, lsr #64	// refuse ours: refused
and	x0, x1, x2, lsr #-1	// refuse ours: refused
and	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0x8a]
and	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0x8a]
and	x0, x1, x2, asr #64	// refuse ours: refused
and	x0, x1, x2, asr #-1	// refuse ours: refused
and	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xc2,0x8a]
and	x0, sp, x2	// refuse ours: refused
and	sp, x1, x2	// refuse ours: refused
and	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x0a]
and	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x0a]
and	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x0a]
and	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x0a]
and	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x0a]
and	w0, w1, w2, lsl #32	// refuse ours: refused
and	w0, w1, w2, lsl #-1	// refuse ours: refused
and	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x0a]
and	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x0a]
and	w0, w1, w2, lsr #32	// refuse ours: refused
and	w0, w1, w2, lsr #-1	// refuse ours: refused
and	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x0a]
and	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x0a]
and	w0, w1, w2, asr #32	// refuse ours: refused
and	w0, w1, w2, asr #-1	// refuse ours: refused
and	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xc2,0x0a]
and	w0, wsp, w2	// refuse ours: refused
and	wsp, w1, w2	// refuse ours: refused
orr	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0xaa]
orr	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0xaa]
orr	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0xaa]
orr	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0xaa]
orr	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0xaa]
orr	x0, x1, x2, lsl #64	// refuse ours: refused
orr	x0, x1, x2, lsl #-1	// refuse ours: refused
orr	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0xaa]
orr	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0xaa]
orr	x0, x1, x2, lsr #64	// refuse ours: refused
orr	x0, x1, x2, lsr #-1	// refuse ours: refused
orr	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0xaa]
orr	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0xaa]
orr	x0, x1, x2, asr #64	// refuse ours: refused
orr	x0, x1, x2, asr #-1	// refuse ours: refused
orr	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xc2,0xaa]
orr	x0, sp, x2	// refuse ours: refused
orr	sp, x1, x2	// refuse ours: refused
orr	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x2a]
orr	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x2a]
orr	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x2a]
orr	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x2a]
orr	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x2a]
orr	w0, w1, w2, lsl #32	// refuse ours: refused
orr	w0, w1, w2, lsl #-1	// refuse ours: refused
orr	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x2a]
orr	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x2a]
orr	w0, w1, w2, lsr #32	// refuse ours: refused
orr	w0, w1, w2, lsr #-1	// refuse ours: refused
orr	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x2a]
orr	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x2a]
orr	w0, w1, w2, asr #32	// refuse ours: refused
orr	w0, w1, w2, asr #-1	// refuse ours: refused
orr	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xc2,0x2a]
orr	w0, wsp, w2	// refuse ours: refused
orr	wsp, w1, w2	// refuse ours: refused
eor	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0xca]
eor	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0xca]
eor	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0xca]
eor	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0xca]
eor	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0xca]
eor	x0, x1, x2, lsl #64	// refuse ours: refused
eor	x0, x1, x2, lsl #-1	// refuse ours: refused
eor	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0xca]
eor	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0xca]
eor	x0, x1, x2, lsr #64	// refuse ours: refused
eor	x0, x1, x2, lsr #-1	// refuse ours: refused
eor	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0xca]
eor	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0xca]
eor	x0, x1, x2, asr #64	// refuse ours: refused
eor	x0, x1, x2, asr #-1	// refuse ours: refused
eor	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xc2,0xca]
eor	x0, sp, x2	// refuse ours: refused
eor	sp, x1, x2	// refuse ours: refused
eor	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x4a]
eor	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x4a]
eor	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x4a]
eor	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x4a]
eor	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x4a]
eor	w0, w1, w2, lsl #32	// refuse ours: refused
eor	w0, w1, w2, lsl #-1	// refuse ours: refused
eor	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x4a]
eor	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x4a]
eor	w0, w1, w2, lsr #32	// refuse ours: refused
eor	w0, w1, w2, lsr #-1	// refuse ours: refused
eor	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x4a]
eor	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x4a]
eor	w0, w1, w2, asr #32	// refuse ours: refused
eor	w0, w1, w2, asr #-1	// refuse ours: refused
eor	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xc2,0x4a]
eor	w0, wsp, w2	// refuse ours: refused
eor	wsp, w1, w2	// refuse ours: refused
ands	x0, x1, x2	// ok ours: [0x20,0x00,0x02,0xea]
ands	x30, x30, x30	// ok ours: [0xde,0x03,0x1e,0xea]
ands	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x1f,0xea]
ands	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x02,0xea]
ands	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x02,0xea]
ands	x0, x1, x2, lsl #64	// refuse ours: refused
ands	x0, x1, x2, lsl #-1	// refuse ours: refused
ands	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x42,0xea]
ands	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x42,0xea]
ands	x0, x1, x2, lsr #64	// refuse ours: refused
ands	x0, x1, x2, lsr #-1	// refuse ours: refused
ands	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0x82,0xea]
ands	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0x82,0xea]
ands	x0, x1, x2, asr #64	// refuse ours: refused
ands	x0, x1, x2, asr #-1	// refuse ours: refused
ands	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xc2,0xea]
ands	x0, sp, x2	// refuse ours: refused
ands	sp, x1, x2	// refuse ours: refused
ands	w0, w1, w2	// ok ours: [0x20,0x00,0x02,0x6a]
ands	w30, w30, w30	// ok ours: [0xde,0x03,0x1e,0x6a]
ands	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x1f,0x6a]
ands	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x02,0x6a]
ands	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x02,0x6a]
ands	w0, w1, w2, lsl #32	// refuse ours: refused
ands	w0, w1, w2, lsl #-1	// refuse ours: refused
ands	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x42,0x6a]
ands	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x42,0x6a]
ands	w0, w1, w2, lsr #32	// refuse ours: refused
ands	w0, w1, w2, lsr #-1	// refuse ours: refused
ands	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0x82,0x6a]
ands	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0x82,0x6a]
ands	w0, w1, w2, asr #32	// refuse ours: refused
ands	w0, w1, w2, asr #-1	// refuse ours: refused
ands	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xc2,0x6a]
ands	w0, wsp, w2	// refuse ours: refused
ands	wsp, w1, w2	// refuse ours: refused
bic	x0, x1, x2	// ok ours: [0x20,0x00,0x22,0x8a]
bic	x30, x30, x30	// ok ours: [0xde,0x03,0x3e,0x8a]
bic	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x3f,0x8a]
bic	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x22,0x8a]
bic	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x22,0x8a]
bic	x0, x1, x2, lsl #64	// refuse ours: refused
bic	x0, x1, x2, lsl #-1	// refuse ours: refused
bic	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x62,0x8a]
bic	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x62,0x8a]
bic	x0, x1, x2, lsr #64	// refuse ours: refused
bic	x0, x1, x2, lsr #-1	// refuse ours: refused
bic	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0xa2,0x8a]
bic	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0xa2,0x8a]
bic	x0, x1, x2, asr #64	// refuse ours: refused
bic	x0, x1, x2, asr #-1	// refuse ours: refused
bic	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xe2,0x8a]
bic	x0, sp, x2	// refuse ours: refused
bic	sp, x1, x2	// refuse ours: refused
bic	w0, w1, w2	// ok ours: [0x20,0x00,0x22,0x0a]
bic	w30, w30, w30	// ok ours: [0xde,0x03,0x3e,0x0a]
bic	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x3f,0x0a]
bic	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x22,0x0a]
bic	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x22,0x0a]
bic	w0, w1, w2, lsl #32	// refuse ours: refused
bic	w0, w1, w2, lsl #-1	// refuse ours: refused
bic	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x62,0x0a]
bic	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x62,0x0a]
bic	w0, w1, w2, lsr #32	// refuse ours: refused
bic	w0, w1, w2, lsr #-1	// refuse ours: refused
bic	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0xa2,0x0a]
bic	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0xa2,0x0a]
bic	w0, w1, w2, asr #32	// refuse ours: refused
bic	w0, w1, w2, asr #-1	// refuse ours: refused
bic	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xe2,0x0a]
bic	w0, wsp, w2	// refuse ours: refused
bic	wsp, w1, w2	// refuse ours: refused
orn	x0, x1, x2	// ok ours: [0x20,0x00,0x22,0xaa]
orn	x30, x30, x30	// ok ours: [0xde,0x03,0x3e,0xaa]
orn	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x3f,0xaa]
orn	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x22,0xaa]
orn	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x22,0xaa]
orn	x0, x1, x2, lsl #64	// refuse ours: refused
orn	x0, x1, x2, lsl #-1	// refuse ours: refused
orn	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x62,0xaa]
orn	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x62,0xaa]
orn	x0, x1, x2, lsr #64	// refuse ours: refused
orn	x0, x1, x2, lsr #-1	// refuse ours: refused
orn	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0xa2,0xaa]
orn	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0xa2,0xaa]
orn	x0, x1, x2, asr #64	// refuse ours: refused
orn	x0, x1, x2, asr #-1	// refuse ours: refused
orn	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xe2,0xaa]
orn	x0, sp, x2	// refuse ours: refused
orn	sp, x1, x2	// refuse ours: refused
orn	w0, w1, w2	// ok ours: [0x20,0x00,0x22,0x2a]
orn	w30, w30, w30	// ok ours: [0xde,0x03,0x3e,0x2a]
orn	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x3f,0x2a]
orn	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x22,0x2a]
orn	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x22,0x2a]
orn	w0, w1, w2, lsl #32	// refuse ours: refused
orn	w0, w1, w2, lsl #-1	// refuse ours: refused
orn	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x62,0x2a]
orn	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x62,0x2a]
orn	w0, w1, w2, lsr #32	// refuse ours: refused
orn	w0, w1, w2, lsr #-1	// refuse ours: refused
orn	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0xa2,0x2a]
orn	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0xa2,0x2a]
orn	w0, w1, w2, asr #32	// refuse ours: refused
orn	w0, w1, w2, asr #-1	// refuse ours: refused
orn	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xe2,0x2a]
orn	w0, wsp, w2	// refuse ours: refused
orn	wsp, w1, w2	// refuse ours: refused
eon	x0, x1, x2	// ok ours: [0x20,0x00,0x22,0xca]
eon	x30, x30, x30	// ok ours: [0xde,0x03,0x3e,0xca]
eon	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x3f,0xca]
eon	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x22,0xca]
eon	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x22,0xca]
eon	x0, x1, x2, lsl #64	// refuse ours: refused
eon	x0, x1, x2, lsl #-1	// refuse ours: refused
eon	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x62,0xca]
eon	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x62,0xca]
eon	x0, x1, x2, lsr #64	// refuse ours: refused
eon	x0, x1, x2, lsr #-1	// refuse ours: refused
eon	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0xa2,0xca]
eon	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0xa2,0xca]
eon	x0, x1, x2, asr #64	// refuse ours: refused
eon	x0, x1, x2, asr #-1	// refuse ours: refused
eon	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xe2,0xca]
eon	x0, sp, x2	// refuse ours: refused
eon	sp, x1, x2	// refuse ours: refused
eon	w0, w1, w2	// ok ours: [0x20,0x00,0x22,0x4a]
eon	w30, w30, w30	// ok ours: [0xde,0x03,0x3e,0x4a]
eon	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x3f,0x4a]
eon	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x22,0x4a]
eon	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x22,0x4a]
eon	w0, w1, w2, lsl #32	// refuse ours: refused
eon	w0, w1, w2, lsl #-1	// refuse ours: refused
eon	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x62,0x4a]
eon	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x62,0x4a]
eon	w0, w1, w2, lsr #32	// refuse ours: refused
eon	w0, w1, w2, lsr #-1	// refuse ours: refused
eon	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0xa2,0x4a]
eon	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0xa2,0x4a]
eon	w0, w1, w2, asr #32	// refuse ours: refused
eon	w0, w1, w2, asr #-1	// refuse ours: refused
eon	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xe2,0x4a]
eon	w0, wsp, w2	// refuse ours: refused
eon	wsp, w1, w2	// refuse ours: refused
bics	x0, x1, x2	// ok ours: [0x20,0x00,0x22,0xea]
bics	x30, x30, x30	// ok ours: [0xde,0x03,0x3e,0xea]
bics	xzr, xzr, xzr	// ok ours: [0xff,0x03,0x3f,0xea]
bics	x0, x1, x2, lsl #0	// ok ours: [0x20,0x00,0x22,0xea]
bics	x0, x1, x2, lsl #63	// ok ours: [0x20,0xfc,0x22,0xea]
bics	x0, x1, x2, lsl #64	// refuse ours: refused
bics	x0, x1, x2, lsl #-1	// refuse ours: refused
bics	x0, x1, x2, lsr #0	// ok ours: [0x20,0x00,0x62,0xea]
bics	x0, x1, x2, lsr #63	// ok ours: [0x20,0xfc,0x62,0xea]
bics	x0, x1, x2, lsr #64	// refuse ours: refused
bics	x0, x1, x2, lsr #-1	// refuse ours: refused
bics	x0, x1, x2, asr #0	// ok ours: [0x20,0x00,0xa2,0xea]
bics	x0, x1, x2, asr #63	// ok ours: [0x20,0xfc,0xa2,0xea]
bics	x0, x1, x2, asr #64	// refuse ours: refused
bics	x0, x1, x2, asr #-1	// refuse ours: refused
bics	x0, x1, x2, ror #1	// ok ours: [0x20,0x04,0xe2,0xea]
bics	x0, sp, x2	// refuse ours: refused
bics	sp, x1, x2	// refuse ours: refused
bics	w0, w1, w2	// ok ours: [0x20,0x00,0x22,0x6a]
bics	w30, w30, w30	// ok ours: [0xde,0x03,0x3e,0x6a]
bics	wzr, wzr, wzr	// ok ours: [0xff,0x03,0x3f,0x6a]
bics	w0, w1, w2, lsl #0	// ok ours: [0x20,0x00,0x22,0x6a]
bics	w0, w1, w2, lsl #31	// ok ours: [0x20,0x7c,0x22,0x6a]
bics	w0, w1, w2, lsl #32	// refuse ours: refused
bics	w0, w1, w2, lsl #-1	// refuse ours: refused
bics	w0, w1, w2, lsr #0	// ok ours: [0x20,0x00,0x62,0x6a]
bics	w0, w1, w2, lsr #31	// ok ours: [0x20,0x7c,0x62,0x6a]
bics	w0, w1, w2, lsr #32	// refuse ours: refused
bics	w0, w1, w2, lsr #-1	// refuse ours: refused
bics	w0, w1, w2, asr #0	// ok ours: [0x20,0x00,0xa2,0x6a]
bics	w0, w1, w2, asr #31	// ok ours: [0x20,0x7c,0xa2,0x6a]
bics	w0, w1, w2, asr #32	// refuse ours: refused
bics	w0, w1, w2, asr #-1	// refuse ours: refused
bics	w0, w1, w2, ror #1	// ok ours: [0x20,0x04,0xe2,0x6a]
bics	w0, wsp, w2	// refuse ours: refused
bics	wsp, w1, w2	// refuse ours: refused
cmp	x1, x2	// ok ours: [0x3f,0x00,0x02,0xeb]
cmp	xzr, x30	// ok ours: [0xff,0x03,0x1e,0xeb]
cmp	x1, x2, lsl #63	// ok ours: [0x3f,0xfc,0x02,0xeb]
cmp	x1, x2, lsl #64	// refuse ours: refused
cmp	w1, w2	// ok ours: [0x3f,0x00,0x02,0x6b]
cmp	wzr, w30	// ok ours: [0xff,0x03,0x1e,0x6b]
cmp	w1, w2, lsl #31	// ok ours: [0x3f,0x7c,0x02,0x6b]
cmp	w1, w2, lsl #32	// refuse ours: refused
cmn	x1, x2	// ok ours: [0x3f,0x00,0x02,0xab]
cmn	xzr, x30	// ok ours: [0xff,0x03,0x1e,0xab]
cmn	x1, x2, lsl #63	// ok ours: [0x3f,0xfc,0x02,0xab]
cmn	x1, x2, lsl #64	// refuse ours: refused
cmn	w1, w2	// ok ours: [0x3f,0x00,0x02,0x2b]
cmn	wzr, w30	// ok ours: [0xff,0x03,0x1e,0x2b]
cmn	w1, w2, lsl #31	// ok ours: [0x3f,0x7c,0x02,0x2b]
cmn	w1, w2, lsl #32	// refuse ours: refused
tst	x1, x2	// ok ours: [0x3f,0x00,0x02,0xea]
tst	xzr, x30	// ok ours: [0xff,0x03,0x1e,0xea]
tst	x1, x2, lsl #63	// ok ours: [0x3f,0xfc,0x02,0xea]
tst	x1, x2, lsl #64	// refuse ours: refused
tst	w1, w2	// ok ours: [0x3f,0x00,0x02,0x6a]
tst	wzr, w30	// ok ours: [0xff,0x03,0x1e,0x6a]
tst	w1, w2, lsl #31	// ok ours: [0x3f,0x7c,0x02,0x6a]
tst	w1, w2, lsl #32	// refuse ours: refused
neg	x0, x1	// ok ours: [0xe0,0x03,0x01,0xcb]
neg	x30, xzr	// ok ours: [0xfe,0x03,0x1f,0xcb]
neg	x0, x1, lsl #63	// ok ours: [0xe0,0xff,0x01,0xcb]
neg	x0, x1, lsl #64	// refuse ours: refused
neg	w0, w1	// ok ours: [0xe0,0x03,0x01,0x4b]
neg	w30, wzr	// ok ours: [0xfe,0x03,0x1f,0x4b]
neg	w0, w1, lsl #31	// ok ours: [0xe0,0x7f,0x01,0x4b]
neg	w0, w1, lsl #32	// refuse ours: refused
negs	x0, x1	// ok ours: [0xe0,0x03,0x01,0xeb]
negs	x30, xzr	// ok ours: [0xfe,0x03,0x1f,0xeb]
negs	x0, x1, lsl #63	// ok ours: [0xe0,0xff,0x01,0xeb]
negs	x0, x1, lsl #64	// refuse ours: refused
negs	w0, w1	// ok ours: [0xe0,0x03,0x01,0x6b]
negs	w30, wzr	// ok ours: [0xfe,0x03,0x1f,0x6b]
negs	w0, w1, lsl #31	// ok ours: [0xe0,0x7f,0x01,0x6b]
negs	w0, w1, lsl #32	// refuse ours: refused
mvn	x0, x1	// ok ours: [0xe0,0x03,0x21,0xaa]
mvn	x30, xzr	// ok ours: [0xfe,0x03,0x3f,0xaa]
mvn	x0, x1, lsl #63	// ok ours: [0xe0,0xff,0x21,0xaa]
mvn	x0, x1, lsl #64	// refuse ours: refused
mvn	w0, w1	// ok ours: [0xe0,0x03,0x21,0x2a]
mvn	w30, wzr	// ok ours: [0xfe,0x03,0x3f,0x2a]
mvn	w0, w1, lsl #31	// ok ours: [0xe0,0x7f,0x21,0x2a]
mvn	w0, w1, lsl #32	// refuse ours: refused
mov	x0, x1	// ok ours: [0xe0,0x03,0x01,0xaa]
mov	x30, xzr	// ok ours: [0xfe,0x03,0x1f,0xaa]
mov	xzr, x30	// ok ours: [0xff,0x03,0x1e,0xaa]
mov	w0, w1	// ok ours: [0xe0,0x03,0x01,0x2a]
mov	w30, wzr	// ok ours: [0xfe,0x03,0x1f,0x2a]
mov	wzr, w30	// ok ours: [0xff,0x03,0x1e,0x2a]
add	x0, x1, w2	// refuse ours: refused
add	x0, x1, x2, lsl #3	// ok ours: [0x20,0x0c,0x02,0x8b]
