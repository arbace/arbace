/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-pp-dg-1224: character constants, string literals and suffixes of numbers that are none, each read as something */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
void f28(void) { (void) '\Uffffffff'; } /* { dg-error ".Uffffffff is not a valid universal character" } */
void f29(void) { (void) "\Uffffffff"; } /* { dg-error ".Uffffffff is not a valid universal character" } */
void f30(void) { (void) '\ud800'; } /* { dg-error ".ud800 is not a valid universal character" } */
void f31(void) { (void) "\ud800"; } /* { dg-error ".ud800 is not a valid universal character" } */
void f42(void) { (void) '\xg'; } /* { dg-error "..x. used with no following hex digits" } */
void f43(void) { (void) "\xg"; } /* { dg-error "..x. used with no following hex digits" } */
void f46(void) { (void) '\u12'; } /* { dg-error "incomplete universal character name .u12" } */
void f47(void) { (void) "\u12"; } /* { dg-error "incomplete universal character name .u12" } */
void f48(void) { (void) '\U1234567'; } /* { dg-error "incomplete universal character name .U1234567" } */
void f49(void) { (void) "\U1234567"; } /* { dg-error "incomplete universal character name .U1234567" } */
void f58(void) { (void) '\u{}'; } /* { dg-error "empty delimited escape sequence" } */
void f59(void) { (void) "\u{}"; } /* { dg-error "empty delimited escape sequence" } */
void f64(void) { (void) '\o{9}'; } /* { dg-error "..o.. not terminated with ... after .o." } */
void f65(void) { (void) "\o{9}"; } /* { dg-error "..o.. not terminated with ... after .o." } */
void f70(void) { (void) '\x{4g}'; } /* { dg-error "..x.. not terminated with ... after .x.4" } */
void f71(void) { (void) "\x{4g}"; } /* { dg-error "..x.. not terminated with ... after .x.4" } */
void f82(void) { (void) ''; } /* { dg-error "empty character constant" } */
void f100(void) { (void) '\u{d800}'; } /* { dg-error ".u.d800. is not a valid universal character" } */
void f101(void) { (void) "\u{d800}"; } /* { dg-error ".u.d800. is not a valid universal character" } */
void f196(void) { (void) L''; } /* { dg-error "empty character constant" } */
void f252(void) { (void) u'\U00110000'; } /* { dg-error "converting UCN to execution character set: Illegal byte sequence" } */
void f253(void) { (void) u"\U00110000"; } /* { dg-error "converting UCN to execution character set: Illegal byte sequence" } */
void f474(void) { (void) u8'\u00e9'; } /* { dg-error "character not encodable in a single code unit" } */
void f476(void) { (void) u8'é'; } /* { dg-error "character not encodable in a single code unit" } */
void f520(void) { (void) u8'\o{9}'; } /* { dg-error "..o.. not terminated with ... after .o.|multi-character literal cannot have an encoding prefix" } */
void f526(void) { (void) u8'\x{4g}'; } /* { dg-error "..x.. not terminated with ... after .x.4|multi-character literal cannot have an encoding prefix" } */
void f530(void) { (void) u8'ab'; } /* { dg-error "multi-character literal cannot have an encoding prefix" } */
void f532(void) { (void) u8'abcd'; } /* { dg-error "multi-character literal cannot have an encoding prefix" } */
void f579(void) { (void) ("a" L"b" u"c"); } /* { dg-error "unsupported non-standard concatenation of string literals" } */
void f580(void) { (void) ("a" L"b" U"c"); } /* { dg-error "unsupported non-standard concatenation of string literals" } */
void s0(void) { 1w; } /* { dg-error "invalid suffix .w. on integer constant" } */
void s1(void) { 1b; } /* { dg-error "invalid suffix .b. on integer constant" } */
void s2(void) { 1ulL; } /* { dg-error "invalid suffix .ulL. on integer constant" } */
void s3(void) { 1lll; } /* { dg-error "invalid suffix .lll. on integer constant" } */
void s4(void) { 1llul; } /* { dg-error "invalid suffix .llul. on integer constant" } */
void s5(void) { 1i64; } /* { dg-error "invalid suffix .i64. on integer constant" } */
void s6(void) { 0x1g; } /* { dg-error "invalid suffix .g. on integer constant" } */
void s7(void) { 0b1u8; } /* { dg-error "invalid suffix .u8. on integer constant" } */
void s8(void) { 1uwb1; } /* { dg-error "invalid suffix .uwb1. on integer constant" } */
void s9(void) { 1wbwb; } /* { dg-error "invalid suffix .wbwb. on integer constant" } */
void s10(void) { 1.0q1; } /* { dg-error "invalid suffix .q1. on floating constant" } */
void s11(void) { 1.0ll; } /* { dg-error "invalid suffix .ll. on floating constant" } */
void s12(void) { 1.0u; } /* { dg-error "invalid suffix .u. on floating constant" } */
void s13(void) { 1.0dfi; } /* { dg-error "invalid suffix .dfi. on floating constant" } */
void s14(void) { 1.0dff; } /* { dg-error "invalid suffix .dff. on floating constant" } */
void s15(void) { 1.0f12; } /* { dg-error "invalid suffix .f12. on floating constant" } */
void s16(void) { 1.0lf; } /* { dg-error "invalid suffix .lf. on floating constant" } */
void s17(void) { 0x1p0dd; } /* { dg-error "invalid suffix .dd. with hexadecimal floating constant" } */
void s18(void) { 0x1.8p1DF; } /* { dg-error "invalid suffix .DF. with hexadecimal floating constant" } */
void s19(void) { 0x1.8; } /* { dg-error "hexadecimal floating constants require an exponent" } */
void s20(void) { 0x1p; } /* { dg-error "exponent has no digits" } */
void s21(void) { 1e; } /* { dg-error "exponent has no digits" } */
void s22(void) { 1e+; } /* { dg-error "exponent has no digits" } */
void s23(void) { 09; } /* { dg-error "invalid digit .9. in octal constant" } */
void s24(void) { 08.0u; } /* { dg-error "invalid suffix .u. on floating constant" } */
void s25(void) { 1.0f128x; } /* { dg-error "unsupported non-standard suffix on floating constant" } */
void s26(void) { 1.0fL; } /* { dg-error "invalid suffix .fL. on floating constant" } */
void t0(void) { 1uwb; }
void t1(void) { 1ULL; }
void t2(void) { 1llu; }
void t3(void) { 1lu; }
void t4(void) { 1.0f; }
void t5(void) { 1.0L; }
void t6(void) { 1.0q; }
void t7(void) { 1.0w; }
void t8(void) { 1.0dd; }
void t9(void) { 1.0DL; }
void t10(void) { 1.0f32; }
void t11(void) { 1.0F64x; }
void t12(void) { 1.0bf16; }
void t13(void) { 0x1p0f128; }
void t14(void) { 1i; }
void t15(void) { 2.0fi; }
void t16(void) { 09.5; }
void t17(void) { 0x1.8p1L; }
void t18(void) { 1.0d; }
void u0(void) { (void) '\x100'; }
void u1(void) { (void) '\400'; }
void u2(void) { (void) u'\x10000'; }
void u3(void) { (void) "\xfff"; }
void u4(void) { (void) '\q'; }
void u5(void) { (void) 'abcd'; }
void u6(void) { (void) u"a" "b"; }
void u7(void) { (void) u8'a'; }
void u8(void) { (void) L'ab'; }
void u9(void) { (void) U'\U0001F600'; }
void u10(void) { (void) u'\U0001F600'; }
#if 0
char *skipped = "\x";
#endif
#define UNUSED "\u12"
