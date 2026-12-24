// radix: the native emitter's arm64 forms at their edges (test/asm/encode-edges-arm64.ae); each line's text, the
// architecture's verdict (ok, refuse, either) and Arbace's: its word (little-endian bytes as llvm-mc -show-encoding prints
// them) or its refusal, judged by judge.sh (llvm-mc -triple=aarch64 -mattr=+fullfp16 -show-encoding, a line at a time;
// README.md): the same word, or both refusing; Arbace refusing alone is a refusal by name, never a fault.
fmov	d0, #1	// refuse ours: refused
fmov	d0, #16	// refuse ours: refused
fmov	d0, #31	// refuse ours: refused
fmov	d0, #-16	// refuse ours: refused
fmov	d0, #0	// refuse ours: refused
fmov	d0, #64	// refuse ours: refused
fmov	s31, #1	// refuse ours: refused
fmov	s31, #16	// refuse ours: refused
fmov	s31, #31	// refuse ours: refused
fmov	s31, #-16	// refuse ours: refused
fmov	s31, #0	// refuse ours: refused
fmov	s31, #64	// refuse ours: refused
fmov	v0.2d, #1	// refuse ours: refused
fmov	v0.2d, #16	// refuse ours: refused
fmov	v0.2d, #31	// refuse ours: refused
fmov	v0.2d, #-16	// refuse ours: refused
fmov	v0.2d, #0	// refuse ours: refused
fmov	v0.2d, #64	// refuse ours: refused
fmov	v0.4s, #1	// refuse ours: refused
fmov	v0.4s, #16	// refuse ours: refused
fmov	v0.4s, #31	// refuse ours: refused
fmov	v0.4s, #-16	// refuse ours: refused
fmov	v0.4s, #0	// refuse ours: refused
fmov	v0.4s, #64	// refuse ours: refused
fmov	v0.2s, #1	// refuse ours: refused
fmov	v0.2s, #16	// refuse ours: refused
fmov	v0.2s, #31	// refuse ours: refused
fmov	v0.2s, #-16	// refuse ours: refused
fmov	v0.2s, #0	// refuse ours: refused
fmov	v0.2s, #64	// refuse ours: refused
fmov	h0, #1	// refuse ours: refused
fmov	h0, #16	// refuse ours: refused
fmov	h0, #-16	// refuse ours: refused
fmov	h0, #64	// refuse ours: refused
fmov	d0, #4.0	// ok ours: [0x00,0x10,0x62,0x1e]
fmov	d0, #16.0	// ok ours: [0x00,0x10,0x66,0x1e]
fmov	d0, #-16.0	// ok ours: [0x00,0x10,0x76,0x1e]
fmov	d0, #0.125	// ok ours: [0x00,0x10,0x68,0x1e]
fmov	v0.2d, #4.0	// ok ours: [0x00,0xf6,0x00,0x6f]
fmov	v0.2d, #16.0	// ok ours: [0x00,0xf6,0x01,0x6f]
fmov	v0.2d, #-16.0	// ok ours: [0x00,0xf6,0x05,0x6f]
fmov	v0.2d, #0.125	// ok ours: [0x00,0xf4,0x02,0x6f]
fmov	v0.4s, #4.0	// ok ours: [0x00,0xf6,0x00,0x4f]
fmov	v0.4s, #16.0	// ok ours: [0x00,0xf6,0x01,0x4f]
fmov	v0.4s, #-16.0	// ok ours: [0x00,0xf6,0x05,0x4f]
fmov	v0.4s, #0.125	// ok ours: [0x00,0xf4,0x02,0x4f]
fmov	h0, #4.0	// ok ours: [0x00,0x10,0xe2,0x1e]
fmov	h0, #0.125	// ok ours: [0x00,0x10,0xe8,0x1e]
fcmp	d0, #0	// ok ours: [0x08,0x20,0x60,0x1e]
fcmeq	v0.4s, v1.4s, #0	// ok ours: [0x20,0xd8,0xa0,0x4e]
