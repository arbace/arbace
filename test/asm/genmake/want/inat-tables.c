// the decoder, ours
// its tables

// table Table: the front door
static ours our_first[OUR_CODES] = (
  at 0x02: OURS_NUMBER(1);
  at 0x03: OURS_NUMBER(1);
  at 0x06: OURS_NUMBER(2);
  at 0x07: OURS_NUMBER(4);
  at 0x0a: OURS_NUMBER(2 or 4);
  at 0x0b: OURS_NUMBER(2 or 4);
  at 0x0d: OURS_NUMBER(2 to 8);
  at 0x0e: OURS_NUMBER(far);
  at 0x13: OURS_NUMBER(2) | INAT_SCNDIMM;
  at 0x17: OURS_PLACE;
  at 0x18: OURS_PLACE;
  at 0x21: INAT_MODRM | INAT_VEXOK;
  at 0x22: OURS_NUMBER(1) | INAT_MODRM;
  at 0x23: INAT_MODRM;
  at 0x24: INAT_MODRM;
  at 0x25: INAT_MODRM;
  at 0x26: INAT_MODRM;
  at 0x27: INAT_MODRM;
  at 0x31: INAT_MODRM | INAT_FORCE64;
  at 0x32: INAT_FORCE64;
  at 0x33: INAT_INV64;
  at 0x34: INAT_MODRM;
  at 0x35: OURS_NUMBER(1) | INAT_NO_REX2;
  at 0x36: OURS_NUMBER(2 to 8) | INAT_REX2_VARIANT | OURS_NUMBER(2 to 8);
  at 0x37: INAT_NO_REX2 | INAT_REX2_VARIANT | INAT_MODRM;
  at 0x3e: INAT_MAKE_ESCAPE(1);
  at 0x3f: INAT_MAKE_ESCAPE(2);
  at 0x90: INAT_MAKE_PREFIX(INAT_PFX_REX);
  at 0x9b: INAT_MAKE_PREFIX(INAT_PFX_REX);
  at 0x9e: INAT_MAKE_PREFIX(INAT_PFX_REX);
  at 0xa0: INAT_MAKE_PREFIX(ours_0);
  at 0xa1: INAT_MAKE_PREFIX(ours_12);
  at 0xa2: INAT_MAKE_PREFIX(ours_5);
  at 0xa3: INAT_MAKE_PREFIX(ours_1) | INAT_MAKE_PREFIX(ours_1);
  at 0xa4: INAT_MAKE_PREFIX(ours_2) | INAT_MAKE_PREFIX(ours_2);
  at 0xa5: INAT_MAKE_PREFIX(ours_10);
  at 0xa6: INAT_MAKE_PREFIX(ours_9);
  at 0xa7: INAT_INV64 | INAT_MAKE_PREFIX(ours_8);
  at 0xa8: INAT_MAKE_PREFIX(ours_7);
  at 0xa9: INAT_MAKE_PREFIX(ours_11);
  at 0xaa: INAT_MAKE_PREFIX(ours_6);
  at 0xab: INAT_INV64 | INAT_MAKE_PREFIX(ours_14);
  at 0xac: INAT_MAKE_PREFIX(ours_13);
  at 0xad: INAT_MAKE_PREFIX(ours_15);
  at 0xae: INAT_MAKE_PREFIX(ours_16);
  at 0xaf: INAT_MODRM | INAT_MAKE_GROUP(1) | INAT_MAKE_PREFIX(ours_17);
  at 0xc1: OURS_NUMBER(1) | INAT_MODRM | INAT_MAKE_GROUP(2);
  at 0xc2: INAT_MODRM | INAT_MAKE_GROUP(3) | INAT_INV64;
  at 0xc3: INAT_MODRM | INAT_MAKE_GROUP(1);
);
// done
// table Table: the attic
static ours our_escape_2[OUR_CODES] = (
  at 0x11: INAT_MODRM | INAT_VARIANT;
  at 0x12: INAT_VARIANT;
  at 0x14: INAT_VARIANT;
  at 0x15: INAT_VARIANT;
  at 0x16: INAT_VARIANT;
  at 0x1c: INAT_VARIANT;
  at 0x20: INAT_MODRM | INAT_VEXOK;
  at 0x4d: INAT_MODRM | INAT_VARIANT;
  at 0x4e: INAT_MODRM | INAT_MODRM | INAT_VARIANT;
  at 0x4f: INAT_MODRM | INAT_VARIANT;
  at 0x50: INAT_VARIANT;
  at 0x51: INAT_VARIANT;
  at 0x52: INAT_VARIANT;
  at 0xf0: OURS_NUMBER(1) | INAT_MODRM | INAT_MAKE_GROUP(4);
);
static ours our_escape_2_1[OUR_CODES] = (
  at 0x11: INAT_MODRM | INAT_VEXOK;
  at 0x14: INAT_MODRM | INAT_VEXOK;
  at 0x15: INAT_MODRM | INAT_VEXOK | INAT_VEXONLY;
  at 0x16: INAT_MODRM | INAT_VEXOK | INAT_EVEXONLY;
  at 0x4d: INAT_MODRM;
  at 0x51: OURS_NUMBER(1) | INAT_MODRM | INAT_VEXOK | INAT_VEXONLY;
  at 0x52: OURS_NUMBER(1) | INAT_MODRM | INAT_VEXOK;
);
static ours our_escape_2_2[OUR_CODES] = (
  at 0x12: INAT_MODRM;
  at 0x4d: INAT_MODRM;
);
static ours our_escape_2_3[OUR_CODES] = (
  at 0x12: INAT_MODRM;
  at 0x1c: INAT_MODRM | INAT_VEXOK | INAT_EVEXONLY | INAT_EVEX_SCALABLE;
  at 0x4d: INAT_MODRM;
  at 0x4e: INAT_MODRM | INAT_MODRM;
  at 0x4f: INAT_MODRM;
  at 0x50: OURS_NUMBER(1) | INAT_SCNDIMM | INAT_MODRM;
);
// done
// table Table: the cellar
static ours our_escape_1[OUR_CODES] = (
  at 0x6b: INAT_VARIANT;
  at 0xff: INAT_MODRM;
);
static ours our_escape_1_1[OUR_CODES] = (
  at 0x6b: INAT_MODRM;
);
// done
// table Table: the balcony
static ours our_avx_5[OUR_CODES] = (
  at 0x08: INAT_VARIANT;
  at 0x09: OURS_NUMBER(1) | INAT_MODRM | INAT_VEXOK | INAT_VEXONLY;
);
static ours our_avx_5_1[OUR_CODES] = (
  at 0x08: INAT_MODRM | INAT_VEXOK;
);
// done
// table Table: the garden
static ours our_xop_1[OUR_CODES] = (
  at 0x44: INAT_MODRM | INAT_XOPOK;
  at 0x45: OURS_NUMBER(4) | INAT_MODRM | INAT_XOPOK;
  at 0x46: INAT_XOPOK;
  at 0x47: INAT_MODRM | INAT_MAKE_GROUP(2) | INAT_XOPOK;
);
// done
// table Table: the workshop
static ours our_avx_6[OUR_CODES] = (
  at 0x10: INAT_MODRM;
  at 0x11: INAT_MODRM;
  at 0x12: INAT_MODRM;
  at 0x13: INAT_MODRM;
  at 0x14: INAT_MODRM;
  at 0x15: INAT_MODRM;
  at 0x16: INAT_MODRM;
  at 0x17: INAT_MODRM;
  at 0x18: INAT_MODRM;
  at 0x19: INAT_MODRM;
  at 0x1a: INAT_MODRM;
  at 0x1b: INAT_MODRM;
  at 0x1c: INAT_MODRM;
  at 0x1d: INAT_MODRM;
  at 0x1e: INAT_MODRM;
  at 0x1f: INAT_MODRM;
  at 0x20: INAT_MODRM;
  at 0x31: OURS_NUMBER(1);
);
// done
// group GrpTable: Grp3
static ours our_group_4[OUR_GROUP] = (
  at 0x2: OURS_NUMBER(1) | INAT_MODRM | INAT_VARIANT;
  at 0x6: INAT_VARIANT;
);
static ours our_group_4_1[OUR_GROUP] = (
  at 0x2: OURS_NUMBER(1) | INAT_MODRM | INAT_VEXOK;
  at 0x6: OURS_NUMBER(1) | INAT_MODRM;
);
// done
// group GrpTable: Grp7
static ours our_group_3[OUR_GROUP] = (
  at 0x0: INAT_MODRM | INAT_FORCE64;
);
// done
// group GrpTable: Grp12
static ours our_group_1[OUR_GROUP] = (
  at 0x1: OURS_NUMBER(1);
);
// done
// group GrpTable: Grp40
static ours our_group_2[OUR_GROUP] = (
  at 0x3: INAT_MODRM;
  at 0x4: INAT_MODRM | INAT_VEXOK | INAT_MODRM;
);
// done
#if TABLES // of the tables
// the escapes
static ours * const our_escapes[] = {
  <1/0> our_escape_1,
  <1/1> our_escape_1_1,
  <2/0> our_escape_2,
  <2/1> our_escape_2_1,
  <2/2> our_escape_2_2,
  <2/3> our_escape_2_3,
}; // escapes
// the groups
static ours * const our_groups[] = {
  <1/0> our_group_1,
  <2/0> our_group_2,
  <3/0> our_group_3,
  <4/0> our_group_4,
  <4/1> our_group_4_1,
}; // groups
// the avx
static ours * const our_avx[] = {
  <2/0> our_escape_2,
  <2/1> our_escape_2_1,
  <2/2> our_escape_2_2,
  <2/3> our_escape_2_3,
  <5/0> our_avx_5,
  <5/1> our_avx_5_1,
  <6/0> our_avx_6,
}; // avx
// the xop
static ours * const our_xop[] = {
  <1> our_xop_1,
}; // xop
#else // no tables
// room for the escapes
static ours *our_escapes[OUR_CODES];
// (escapes)
// room for the groups
static ours *our_groups[OUR_CODES];
// (groups)
// room for the avx
static ours *our_avx[OUR_CODES];
// (avx)
// room for the xop
static ours *our_xop[OUR_CODES];
// (xop)
static void fill_ours(void)
{
	// the escapes
	our_escapes[1][0] = our_escape_1;
	our_escapes[1][1] = our_escape_1_1;
	our_escapes[2][0] = our_escape_2;
	our_escapes[2][1] = our_escape_2_1;
	our_escapes[2][2] = our_escape_2_2;
	our_escapes[2][3] = our_escape_2_3;
	// (more)
	// the groups
	our_groups[1][0] = our_group_1;
	our_groups[2][0] = our_group_2;
	our_groups[3][0] = our_group_3;
	our_groups[4][0] = our_group_4;
	our_groups[4][1] = our_group_4_1;
	// (more)
	// the avx
	our_avx[2][0] = our_escape_2;
	our_avx[2][1] = our_escape_2_1;
	our_avx[2][2] = our_escape_2_2;
	our_avx[2][3] = our_escape_2_3;
	our_avx[5][0] = our_avx_5;
	our_avx[5][1] = our_avx_5_1;
	our_avx[6][0] = our_avx_6;
	// (more)
	// the xop
	our_xop[1] = our_xop_1;
} // filled
#endif // tables
