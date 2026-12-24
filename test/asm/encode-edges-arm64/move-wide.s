// move-wide: the native emitter's arm64 forms at their edges (test/asm/encode-edges-arm64.ae); each line's text, the
// architecture's verdict (ok, refuse, either) and Arbace's: its word (little-endian bytes as llvm-mc -show-encoding prints
// them) or its refusal, judged by judge.sh (llvm-mc -triple=aarch64 -mattr=+fullfp16 -show-encoding, a line at a time;
// README.md): the same word, or both refusing; Arbace refusing alone is a refusal by name, never a fault.
movz	x0, #0	// ok ours: [0x00,0x00,0x80,0xd2]
movz	w0, #0	// ok ours: [0x00,0x00,0x80,0x52]
movz	x0, #1	// ok ours: [0x20,0x00,0x80,0xd2]
movz	w0, #1	// ok ours: [0x20,0x00,0x80,0x52]
movz	x0, #65535	// ok ours: [0xe0,0xff,0x9f,0xd2]
movz	w0, #65535	// ok ours: [0xe0,0xff,0x9f,0x52]
movz	x0, #65536	// refuse ours: refused
movz	w0, #65536	// refuse ours: refused
movz	x0, #-1	// refuse ours: refused
movz	w0, #-1	// refuse ours: refused
movz	x0, #65535, lsl #0	// ok ours: [0xe0,0xff,0x9f,0xd2]
movz	x0, #65535, lsl #16	// ok ours: [0xe0,0xff,0xbf,0xd2]
movz	x0, #65535, lsl #32	// ok ours: [0xe0,0xff,0xdf,0xd2]
movz	x0, #65535, lsl #48	// ok ours: [0xe0,0xff,0xff,0xd2]
movz	x0, #65535, lsl #64	// refuse ours: refused
movz	x0, #65535, lsl #8	// refuse ours: refused
movz	x0, #65535, lsl #-16	// refuse ours: refused
movz	w0, #65535, lsl #16	// ok ours: [0xe0,0xff,0xbf,0x52]
movz	w0, #65535, lsl #32	// refuse ours: refused
movz	x30, #7	// ok ours: [0xfe,0x00,0x80,0xd2]
movz	xzr, #7	// ok ours: [0xff,0x00,0x80,0xd2]
movz	sp, #7	// refuse ours: refused
movn	x0, #0	// ok ours: [0x00,0x00,0x80,0x92]
movn	w0, #0	// ok ours: [0x00,0x00,0x80,0x12]
movn	x0, #1	// ok ours: [0x20,0x00,0x80,0x92]
movn	w0, #1	// ok ours: [0x20,0x00,0x80,0x12]
movn	x0, #65535	// ok ours: [0xe0,0xff,0x9f,0x92]
movn	w0, #65535	// ok ours: [0xe0,0xff,0x9f,0x12]
movn	x0, #65536	// refuse ours: refused
movn	w0, #65536	// refuse ours: refused
movn	x0, #-1	// refuse ours: refused
movn	w0, #-1	// refuse ours: refused
movn	x0, #65535, lsl #0	// ok ours: [0xe0,0xff,0x9f,0x92]
movn	x0, #65535, lsl #16	// ok ours: [0xe0,0xff,0xbf,0x92]
movn	x0, #65535, lsl #32	// ok ours: [0xe0,0xff,0xdf,0x92]
movn	x0, #65535, lsl #48	// ok ours: [0xe0,0xff,0xff,0x92]
movn	x0, #65535, lsl #64	// refuse ours: refused
movn	x0, #65535, lsl #8	// refuse ours: refused
movn	x0, #65535, lsl #-16	// refuse ours: refused
movn	w0, #65535, lsl #16	// ok ours: [0xe0,0xff,0xbf,0x12]
movn	w0, #65535, lsl #32	// refuse ours: refused
movn	x30, #7	// ok ours: [0xfe,0x00,0x80,0x92]
movn	xzr, #7	// ok ours: [0xff,0x00,0x80,0x92]
movn	sp, #7	// refuse ours: refused
movk	x0, #0	// ok ours: [0x00,0x00,0x80,0xf2]
movk	w0, #0	// ok ours: [0x00,0x00,0x80,0x72]
movk	x0, #1	// ok ours: [0x20,0x00,0x80,0xf2]
movk	w0, #1	// ok ours: [0x20,0x00,0x80,0x72]
movk	x0, #65535	// ok ours: [0xe0,0xff,0x9f,0xf2]
movk	w0, #65535	// ok ours: [0xe0,0xff,0x9f,0x72]
movk	x0, #65536	// refuse ours: refused
movk	w0, #65536	// refuse ours: refused
movk	x0, #-1	// refuse ours: refused
movk	w0, #-1	// refuse ours: refused
movk	x0, #65535, lsl #0	// ok ours: [0xe0,0xff,0x9f,0xf2]
movk	x0, #65535, lsl #16	// ok ours: [0xe0,0xff,0xbf,0xf2]
movk	x0, #65535, lsl #32	// ok ours: [0xe0,0xff,0xdf,0xf2]
movk	x0, #65535, lsl #48	// ok ours: [0xe0,0xff,0xff,0xf2]
movk	x0, #65535, lsl #64	// refuse ours: refused
movk	x0, #65535, lsl #8	// refuse ours: refused
movk	x0, #65535, lsl #-16	// refuse ours: refused
movk	w0, #65535, lsl #16	// ok ours: [0xe0,0xff,0xbf,0x72]
movk	w0, #65535, lsl #32	// refuse ours: refused
movk	x30, #7	// ok ours: [0xfe,0x00,0x80,0xf2]
movk	xzr, #7	// ok ours: [0xff,0x00,0x80,0xf2]
movk	sp, #7	// refuse ours: refused
mov	w0, #65536	// ok ours: [0x20,0x00,0xa0,0x52]
mov	w0, #4294967295	// ok ours: [0x00,0x00,0x80,0x12]
mov	w0, #-1	// ok ours: [0x00,0x00,0x80,0x12]
mov	w0, #-2147483648	// ok ours: [0x00,0x00,0xb0,0x52]
mov	w0, #2147418112	// ok ours: [0xe0,0xff,0xaf,0x52]
mov	w0, #4294967296	// either ours: refused
mov	w0, #-2147483649	// either ours: refused
mov	w0, #8589869056	// either ours: refused
mov	w0, #-4294967296	// either ours: refused
mov	x0, #4294967296	// ok ours: [0x20,0x00,0xc0,0xd2]
mov	x0, #-2147483649	// ok ours: [0x00,0x00,0xb0,0x92]
mov	x0, #140733193388032	// ok ours: [0xe0,0xff,0xcf,0xd2]
