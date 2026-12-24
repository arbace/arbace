// addsub-imm: the native emitter's arm64 forms at their edges (test/asm/encode-edges-arm64.ae); each line's text, the
// architecture's verdict (ok, refuse, either) and Arbace's: its word (little-endian bytes as llvm-mc -show-encoding prints
// them) or its refusal, judged by judge.sh (llvm-mc -triple=aarch64 -mattr=+fullfp16 -show-encoding, a line at a time;
// README.md): the same word, or both refusing; Arbace refusing alone is a refusal by name, never a fault.
add	x0, x1, #0	// ok ours: [0x20,0x00,0x00,0x91]
add	x0, x1, #1	// ok ours: [0x20,0x04,0x00,0x91]
add	x0, x1, #4095	// ok ours: [0x20,0xfc,0x3f,0x91]
add	x0, x1, #4096	// either ours: [0x20,0x04,0x40,0x91]
add	x0, x1, #4097	// refuse ours: refused
add	x0, x1, #-1	// either ours: refused
add	x0, x1, #-4095	// either ours: refused
add	x0, x1, #-4096	// either ours: refused
add	x0, x1, #16773120	// either ours: [0x20,0xfc,0x7f,0x91]
add	x0, x1, #16777216	// refuse ours: refused
add	x0, x1, #4097	// refuse ours: refused
add	x0, x1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0x91]
add	x0, x1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0x91]
add	x0, x1, #4096, lsl #12	// refuse ours: refused
add	x0, x1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0x91]
add	x0, x1, #1, lsl #24	// refuse ours: refused
add	x0, x1, #1, lsl #6	// refuse ours: refused
add	x30, x30, #7	// ok ours: [0xde,0x1f,0x00,0x91]
add	sp, x1, #16	// ok ours: [0x3f,0x40,0x00,0x91]
add	x2, sp, #16	// ok ours: [0xe2,0x43,0x00,0x91]
add	xzr, x1, #16	// refuse ours: refused
add	x2, xzr, #16	// refuse ours: refused
add	w0, w1, #0	// ok ours: [0x20,0x00,0x00,0x11]
add	w0, w1, #1	// ok ours: [0x20,0x04,0x00,0x11]
add	w0, w1, #4095	// ok ours: [0x20,0xfc,0x3f,0x11]
add	w0, w1, #4096	// either ours: [0x20,0x04,0x40,0x11]
add	w0, w1, #4097	// refuse ours: refused
add	w0, w1, #-1	// either ours: refused
add	w0, w1, #-4095	// either ours: refused
add	w0, w1, #-4096	// either ours: refused
add	w0, w1, #16773120	// either ours: [0x20,0xfc,0x7f,0x11]
add	w0, w1, #16777216	// refuse ours: refused
add	w0, w1, #4097	// refuse ours: refused
add	w0, w1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0x11]
add	w0, w1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0x11]
add	w0, w1, #4096, lsl #12	// refuse ours: refused
add	w0, w1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0x11]
add	w0, w1, #1, lsl #24	// refuse ours: refused
add	w0, w1, #1, lsl #6	// refuse ours: refused
add	w30, w30, #7	// ok ours: [0xde,0x1f,0x00,0x11]
add	wsp, w1, #16	// ok ours: [0x3f,0x40,0x00,0x11]
add	w2, wsp, #16	// ok ours: [0xe2,0x43,0x00,0x11]
add	wzr, w1, #16	// refuse ours: refused
add	w2, wzr, #16	// refuse ours: refused
sub	x0, x1, #0	// ok ours: [0x20,0x00,0x00,0xd1]
sub	x0, x1, #1	// ok ours: [0x20,0x04,0x00,0xd1]
sub	x0, x1, #4095	// ok ours: [0x20,0xfc,0x3f,0xd1]
sub	x0, x1, #4096	// either ours: [0x20,0x04,0x40,0xd1]
sub	x0, x1, #4097	// refuse ours: refused
sub	x0, x1, #-1	// either ours: refused
sub	x0, x1, #-4095	// either ours: refused
sub	x0, x1, #-4096	// either ours: refused
sub	x0, x1, #16773120	// either ours: [0x20,0xfc,0x7f,0xd1]
sub	x0, x1, #16777216	// refuse ours: refused
sub	x0, x1, #4097	// refuse ours: refused
sub	x0, x1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0xd1]
sub	x0, x1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0xd1]
sub	x0, x1, #4096, lsl #12	// refuse ours: refused
sub	x0, x1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0xd1]
sub	x0, x1, #1, lsl #24	// refuse ours: refused
sub	x0, x1, #1, lsl #6	// refuse ours: refused
sub	x30, x30, #7	// ok ours: [0xde,0x1f,0x00,0xd1]
sub	sp, x1, #16	// ok ours: [0x3f,0x40,0x00,0xd1]
sub	x2, sp, #16	// ok ours: [0xe2,0x43,0x00,0xd1]
sub	xzr, x1, #16	// refuse ours: refused
sub	x2, xzr, #16	// refuse ours: refused
sub	w0, w1, #0	// ok ours: [0x20,0x00,0x00,0x51]
sub	w0, w1, #1	// ok ours: [0x20,0x04,0x00,0x51]
sub	w0, w1, #4095	// ok ours: [0x20,0xfc,0x3f,0x51]
sub	w0, w1, #4096	// either ours: [0x20,0x04,0x40,0x51]
sub	w0, w1, #4097	// refuse ours: refused
sub	w0, w1, #-1	// either ours: refused
sub	w0, w1, #-4095	// either ours: refused
sub	w0, w1, #-4096	// either ours: refused
sub	w0, w1, #16773120	// either ours: [0x20,0xfc,0x7f,0x51]
sub	w0, w1, #16777216	// refuse ours: refused
sub	w0, w1, #4097	// refuse ours: refused
sub	w0, w1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0x51]
sub	w0, w1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0x51]
sub	w0, w1, #4096, lsl #12	// refuse ours: refused
sub	w0, w1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0x51]
sub	w0, w1, #1, lsl #24	// refuse ours: refused
sub	w0, w1, #1, lsl #6	// refuse ours: refused
sub	w30, w30, #7	// ok ours: [0xde,0x1f,0x00,0x51]
sub	wsp, w1, #16	// ok ours: [0x3f,0x40,0x00,0x51]
sub	w2, wsp, #16	// ok ours: [0xe2,0x43,0x00,0x51]
sub	wzr, w1, #16	// refuse ours: refused
sub	w2, wzr, #16	// refuse ours: refused
adds	x0, x1, #0	// ok ours: [0x20,0x00,0x00,0xb1]
adds	x0, x1, #1	// ok ours: [0x20,0x04,0x00,0xb1]
adds	x0, x1, #4095	// ok ours: [0x20,0xfc,0x3f,0xb1]
adds	x0, x1, #4096	// either ours: [0x20,0x04,0x40,0xb1]
adds	x0, x1, #4097	// refuse ours: refused
adds	x0, x1, #-1	// either ours: refused
adds	x0, x1, #-4095	// either ours: refused
adds	x0, x1, #-4096	// either ours: refused
adds	x0, x1, #16773120	// either ours: [0x20,0xfc,0x7f,0xb1]
adds	x0, x1, #16777216	// refuse ours: refused
adds	x0, x1, #4097	// refuse ours: refused
adds	x0, x1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0xb1]
adds	x0, x1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0xb1]
adds	x0, x1, #4096, lsl #12	// refuse ours: refused
adds	x0, x1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0xb1]
adds	x0, x1, #1, lsl #24	// refuse ours: refused
adds	x0, x1, #1, lsl #6	// refuse ours: refused
adds	x30, x30, #7	// ok ours: [0xde,0x1f,0x00,0xb1]
adds	sp, x1, #16	// refuse ours: refused
adds	x2, sp, #16	// ok ours: [0xe2,0x43,0x00,0xb1]
adds	xzr, x1, #16	// ok ours: [0x3f,0x40,0x00,0xb1]
adds	x2, xzr, #16	// refuse ours: refused
adds	w0, w1, #0	// ok ours: [0x20,0x00,0x00,0x31]
adds	w0, w1, #1	// ok ours: [0x20,0x04,0x00,0x31]
adds	w0, w1, #4095	// ok ours: [0x20,0xfc,0x3f,0x31]
adds	w0, w1, #4096	// either ours: [0x20,0x04,0x40,0x31]
adds	w0, w1, #4097	// refuse ours: refused
adds	w0, w1, #-1	// either ours: refused
adds	w0, w1, #-4095	// either ours: refused
adds	w0, w1, #-4096	// either ours: refused
adds	w0, w1, #16773120	// either ours: [0x20,0xfc,0x7f,0x31]
adds	w0, w1, #16777216	// refuse ours: refused
adds	w0, w1, #4097	// refuse ours: refused
adds	w0, w1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0x31]
adds	w0, w1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0x31]
adds	w0, w1, #4096, lsl #12	// refuse ours: refused
adds	w0, w1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0x31]
adds	w0, w1, #1, lsl #24	// refuse ours: refused
adds	w0, w1, #1, lsl #6	// refuse ours: refused
adds	w30, w30, #7	// ok ours: [0xde,0x1f,0x00,0x31]
adds	wsp, w1, #16	// refuse ours: refused
adds	w2, wsp, #16	// ok ours: [0xe2,0x43,0x00,0x31]
adds	wzr, w1, #16	// ok ours: [0x3f,0x40,0x00,0x31]
adds	w2, wzr, #16	// refuse ours: refused
subs	x0, x1, #0	// ok ours: [0x20,0x00,0x00,0xf1]
subs	x0, x1, #1	// ok ours: [0x20,0x04,0x00,0xf1]
subs	x0, x1, #4095	// ok ours: [0x20,0xfc,0x3f,0xf1]
subs	x0, x1, #4096	// either ours: [0x20,0x04,0x40,0xf1]
subs	x0, x1, #4097	// refuse ours: refused
subs	x0, x1, #-1	// either ours: refused
subs	x0, x1, #-4095	// either ours: refused
subs	x0, x1, #-4096	// either ours: refused
subs	x0, x1, #16773120	// either ours: [0x20,0xfc,0x7f,0xf1]
subs	x0, x1, #16777216	// refuse ours: refused
subs	x0, x1, #4097	// refuse ours: refused
subs	x0, x1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0xf1]
subs	x0, x1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0xf1]
subs	x0, x1, #4096, lsl #12	// refuse ours: refused
subs	x0, x1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0xf1]
subs	x0, x1, #1, lsl #24	// refuse ours: refused
subs	x0, x1, #1, lsl #6	// refuse ours: refused
subs	x30, x30, #7	// ok ours: [0xde,0x1f,0x00,0xf1]
subs	sp, x1, #16	// refuse ours: refused
subs	x2, sp, #16	// ok ours: [0xe2,0x43,0x00,0xf1]
subs	xzr, x1, #16	// ok ours: [0x3f,0x40,0x00,0xf1]
subs	x2, xzr, #16	// refuse ours: refused
subs	w0, w1, #0	// ok ours: [0x20,0x00,0x00,0x71]
subs	w0, w1, #1	// ok ours: [0x20,0x04,0x00,0x71]
subs	w0, w1, #4095	// ok ours: [0x20,0xfc,0x3f,0x71]
subs	w0, w1, #4096	// either ours: [0x20,0x04,0x40,0x71]
subs	w0, w1, #4097	// refuse ours: refused
subs	w0, w1, #-1	// either ours: refused
subs	w0, w1, #-4095	// either ours: refused
subs	w0, w1, #-4096	// either ours: refused
subs	w0, w1, #16773120	// either ours: [0x20,0xfc,0x7f,0x71]
subs	w0, w1, #16777216	// refuse ours: refused
subs	w0, w1, #4097	// refuse ours: refused
subs	w0, w1, #0, lsl #12	// ok ours: [0x20,0x00,0x40,0x71]
subs	w0, w1, #4095, lsl #12	// ok ours: [0x20,0xfc,0x7f,0x71]
subs	w0, w1, #4096, lsl #12	// refuse ours: refused
subs	w0, w1, #1, lsl #0	// ok ours: [0x20,0x04,0x00,0x71]
subs	w0, w1, #1, lsl #24	// refuse ours: refused
subs	w0, w1, #1, lsl #6	// refuse ours: refused
subs	w30, w30, #7	// ok ours: [0xde,0x1f,0x00,0x71]
subs	wsp, w1, #16	// refuse ours: refused
subs	w2, wsp, #16	// ok ours: [0xe2,0x43,0x00,0x71]
subs	wzr, w1, #16	// ok ours: [0x3f,0x40,0x00,0x71]
subs	w2, wzr, #16	// refuse ours: refused
cmp	x1, #0	// ok ours: [0x3f,0x00,0x00,0xf1]
cmp	x1, #4095	// ok ours: [0x3f,0xfc,0x3f,0xf1]
cmp	x1, #4096	// either ours: [0x3f,0x04,0x40,0xf1]
cmp	x1, #4097	// refuse ours: refused
cmp	x1, #-1	// either ours: refused
cmp	x1, #-4096	// either ours: refused
cmp	sp, #1	// ok ours: [0xff,0x07,0x00,0xf1]
cmp	xzr, #1	// refuse ours: refused
cmp	w1, #0	// ok ours: [0x3f,0x00,0x00,0x71]
cmp	w1, #4095	// ok ours: [0x3f,0xfc,0x3f,0x71]
cmp	w1, #4096	// either ours: [0x3f,0x04,0x40,0x71]
cmp	w1, #4097	// refuse ours: refused
cmp	w1, #-1	// either ours: refused
cmp	w1, #-4096	// either ours: refused
cmp	wsp, #1	// ok ours: [0xff,0x07,0x00,0x71]
cmp	wzr, #1	// refuse ours: refused
cmn	x1, #0	// ok ours: [0x3f,0x00,0x00,0xb1]
cmn	x1, #4095	// ok ours: [0x3f,0xfc,0x3f,0xb1]
cmn	x1, #4096	// either ours: [0x3f,0x04,0x40,0xb1]
cmn	x1, #4097	// refuse ours: refused
cmn	x1, #-1	// either ours: refused
cmn	x1, #-4096	// either ours: refused
cmn	sp, #1	// ok ours: [0xff,0x07,0x00,0xb1]
cmn	xzr, #1	// refuse ours: refused
cmn	w1, #0	// ok ours: [0x3f,0x00,0x00,0x31]
cmn	w1, #4095	// ok ours: [0x3f,0xfc,0x3f,0x31]
cmn	w1, #4096	// either ours: [0x3f,0x04,0x40,0x31]
cmn	w1, #4097	// refuse ours: refused
cmn	w1, #-1	// either ours: refused
cmn	w1, #-4096	// either ours: refused
cmn	wsp, #1	// ok ours: [0xff,0x07,0x00,0x31]
cmn	wzr, #1	// refuse ours: refused
mov	sp, x0	// ok ours: [0x1f,0x00,0x00,0x91]
mov	x0, sp	// ok ours: [0xe0,0x03,0x00,0x91]
mov	wsp, w0	// ok ours: [0x1f,0x00,0x00,0x11]
add	x1, sp, #0	// ok ours: [0xe1,0x03,0x00,0x91]
