// ldst-reg: the native emitter's arm64 forms at their edges (test/asm/encode-edges-arm64.ae); each line's text, the
// architecture's verdict (ok, refuse, either) and Arbace's: its word (little-endian bytes as llvm-mc -show-encoding prints
// them) or its refusal, judged by judge.sh (llvm-mc -triple=aarch64 -mattr=+fullfp16 -show-encoding, a line at a time;
// README.md): the same word, or both refusing; Arbace refusing alone is a refusal by name, never a fault.
ldr	x0, [x1, x2]	// ok ours: [0x20,0x68,0x62,0xf8]
ldr	x30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x7f,0xf8]
ldr	x0, [x1, x2, lsl #3]	// ok ours: [0x20,0x78,0x62,0xf8]
ldr	x0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x62,0xf8]
ldr	x0, [x1, x2, lsl #2]	// refuse ours: refused
ldr	x0, [x1, x2, lsl #4]	// refuse ours: refused
str	x0, [x1, x2]	// ok ours: [0x20,0x68,0x22,0xf8]
str	x30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x3f,0xf8]
str	x0, [x1, x2, lsl #3]	// ok ours: [0x20,0x78,0x22,0xf8]
str	x0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x22,0xf8]
str	x0, [x1, x2, lsl #2]	// refuse ours: refused
str	x0, [x1, x2, lsl #4]	// refuse ours: refused
ldr	w0, [x1, x2]	// ok ours: [0x20,0x68,0x62,0xb8]
ldr	w30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x7f,0xb8]
ldr	w0, [x1, x2, lsl #2]	// ok ours: [0x20,0x78,0x62,0xb8]
ldr	w0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x62,0xb8]
ldr	w0, [x1, x2, lsl #1]	// refuse ours: refused
ldr	w0, [x1, x2, lsl #3]	// refuse ours: refused
str	w0, [x1, x2]	// ok ours: [0x20,0x68,0x22,0xb8]
str	w30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x3f,0xb8]
str	w0, [x1, x2, lsl #2]	// ok ours: [0x20,0x78,0x22,0xb8]
str	w0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x22,0xb8]
str	w0, [x1, x2, lsl #1]	// refuse ours: refused
str	w0, [x1, x2, lsl #3]	// refuse ours: refused
ldrh	w0, [x1, x2]	// ok ours: [0x20,0x68,0x62,0x78]
ldrh	w30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x7f,0x78]
ldrh	w0, [x1, x2, lsl #1]	// ok ours: [0x20,0x78,0x62,0x78]
ldrh	w0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x62,0x78]
ldrh	w0, [x1, x2, lsl #2]	// refuse ours: refused
strh	w0, [x1, x2]	// ok ours: [0x20,0x68,0x22,0x78]
strh	w30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x3f,0x78]
strh	w0, [x1, x2, lsl #1]	// ok ours: [0x20,0x78,0x22,0x78]
strh	w0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x22,0x78]
strh	w0, [x1, x2, lsl #2]	// refuse ours: refused
ldrb	w0, [x1, x2]	// ok ours: [0x20,0x68,0x62,0x38]
ldrb	w30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x7f,0x38]
ldrb	w0, [x1, x2, lsl #0]	// either ours: [0x20,0x78,0x62,0x38]
ldrb	w0, [x1, x2, lsl #1]	// refuse ours: refused
strb	w0, [x1, x2]	// ok ours: [0x20,0x68,0x22,0x38]
strb	w30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x3f,0x38]
strb	w0, [x1, x2, lsl #0]	// either ours: [0x20,0x78,0x22,0x38]
strb	w0, [x1, x2, lsl #1]	// refuse ours: refused
ldr	d0, [x1, x2]	// ok ours: [0x20,0x68,0x62,0xfc]
ldr	d30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x7f,0xfc]
ldr	d0, [x1, x2, lsl #3]	// ok ours: [0x20,0x78,0x62,0xfc]
ldr	d0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x62,0xfc]
ldr	d0, [x1, x2, lsl #2]	// refuse ours: refused
ldr	d0, [x1, x2, lsl #4]	// refuse ours: refused
str	d0, [x1, x2]	// ok ours: [0x20,0x68,0x22,0xfc]
str	d30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x3f,0xfc]
str	d0, [x1, x2, lsl #3]	// ok ours: [0x20,0x78,0x22,0xfc]
str	d0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x22,0xfc]
str	d0, [x1, x2, lsl #2]	// refuse ours: refused
str	d0, [x1, x2, lsl #4]	// refuse ours: refused
ldr	s0, [x1, x2]	// ok ours: [0x20,0x68,0x62,0xbc]
ldr	s30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x7f,0xbc]
ldr	s0, [x1, x2, lsl #2]	// ok ours: [0x20,0x78,0x62,0xbc]
ldr	s0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x62,0xbc]
ldr	s0, [x1, x2, lsl #1]	// refuse ours: refused
ldr	s0, [x1, x2, lsl #3]	// refuse ours: refused
str	s0, [x1, x2]	// ok ours: [0x20,0x68,0x22,0xbc]
str	s30, [sp, xzr]	// ok ours: [0xfe,0x6b,0x3f,0xbc]
str	s0, [x1, x2, lsl #2]	// ok ours: [0x20,0x78,0x22,0xbc]
str	s0, [x1, x2, lsl #0]	// either ours: [0x20,0x68,0x22,0xbc]
str	s0, [x1, x2, lsl #1]	// refuse ours: refused
str	s0, [x1, x2, lsl #3]	// refuse ours: refused
