/* Queue 692's review: a native call's callees refused whole (emit --refuse), many of their function indices above every
   function the image has: the native entries' table is sized by the image's callees line, so their entries are 0 and
   each call its slow path. c0 calls them all; before the fix the table ended at c0's index and a call read past it. */
static long c0(long x);
static long f1(long x) { return x + 1; }
static long f2(long x) { return x + 2; }
static long f3(long x) { return x + 3; }
static long f4(long x) { return x + 4; }
static long f5(long x) { return x + 5; }
static long f6(long x) { return x + 6; }
static long f7(long x) { return x + 7; }
static long f8(long x) { return x + 8; }
static long f9(long x) { return x + 9; }
static long f10(long x) { return x + 10; }
static long f11(long x) { return x + 11; }
static long f12(long x) { return x + 12; }
static long f13(long x) { return x + 13; }
static long f14(long x) { return x + 14; }
static long f15(long x) { return x + 15; }
static long f16(long x) { return x + 16; }
static long f17(long x) { return x + 17; }
static long f18(long x) { return x + 18; }
static long f19(long x) { return x + 19; }
static long f20(long x) { return x + 20; }
static long f21(long x) { return x + 21; }
static long f22(long x) { return x + 22; }
static long f23(long x) { return x + 23; }
static long f24(long x) { return x + 24; }
static long f25(long x) { return x + 25; }
static long f26(long x) { return x + 26; }
static long f27(long x) { return x + 27; }
static long f28(long x) { return x + 28; }
static long f29(long x) { return x + 29; }
static long f30(long x) { return x + 30; }
static long f31(long x) { return x + 31; }
static long f32(long x) { return x + 32; }
static long f33(long x) { return x + 33; }
static long f34(long x) { return x + 34; }
static long f35(long x) { return x + 35; }
static long f36(long x) { return x + 36; }
static long f37(long x) { return x + 37; }
static long f38(long x) { return x + 38; }
static long f39(long x) { return x + 39; }
static long f40(long x) { return x + 40; }
static long f41(long x) { return x + 41; }
static long f42(long x) { return x + 42; }
static long f43(long x) { return x + 43; }
static long f44(long x) { return x + 44; }
static long f45(long x) { return x + 45; }
static long f46(long x) { return x + 46; }
static long f47(long x) { return x + 47; }
static long f48(long x) { return x + 48; }
static long f49(long x) { return x + 49; }
static long f50(long x) { return x + 50; }
static long f51(long x) { return x + 51; }
static long f52(long x) { return x + 52; }
static long f53(long x) { return x + 53; }
static long f54(long x) { return x + 54; }
static long f55(long x) { return x + 55; }
static long f56(long x) { return x + 56; }
static long f57(long x) { return x + 57; }
static long f58(long x) { return x + 58; }
static long f59(long x) { return x + 59; }
static long f60(long x) { return x + 60; }
static long f61(long x) { return x + 61; }
static long f62(long x) { return x + 62; }
static long f63(long x) { return x + 63; }
static long f64(long x) { return x + 64; }
static long f65(long x) { return x + 65; }
static long f66(long x) { return x + 66; }
static long f67(long x) { return x + 67; }
static long f68(long x) { return x + 68; }
static long f69(long x) { return x + 69; }
static long f70(long x) { return x + 70; }
static long f71(long x) { return x + 71; }
static long f72(long x) { return x + 72; }
static long f73(long x) { return x + 73; }
static long f74(long x) { return x + 74; }
static long f75(long x) { return x + 75; }
static long f76(long x) { return x + 76; }
static long f77(long x) { return x + 77; }
static long f78(long x) { return x + 78; }
static long f79(long x) { return x + 79; }
static long f80(long x) { return x + 80; }
static long f81(long x) { return x + 81; }
static long f82(long x) { return x + 82; }
static long f83(long x) { return x + 83; }
static long f84(long x) { return x + 84; }
static long f85(long x) { return x + 85; }
static long f86(long x) { return x + 86; }
static long f87(long x) { return x + 87; }
static long f88(long x) { return x + 88; }
static long f89(long x) { return x + 89; }
static long f90(long x) { return x + 90; }
static long f91(long x) { return x + 91; }
static long f92(long x) { return x + 92; }
static long f93(long x) { return x + 93; }
static long f94(long x) { return x + 94; }
static long f95(long x) { return x + 95; }
static long f96(long x) { return x + 96; }
static long f97(long x) { return x + 97; }
static long f98(long x) { return x + 98; }
static long f99(long x) { return x + 99; }
static long f100(long x) { return x + 100; }
static long f101(long x) { return x + 101; }
static long f102(long x) { return x + 102; }
static long f103(long x) { return x + 103; }
static long f104(long x) { return x + 104; }
static long f105(long x) { return x + 105; }
static long f106(long x) { return x + 106; }
static long f107(long x) { return x + 107; }
static long f108(long x) { return x + 108; }
static long f109(long x) { return x + 109; }
static long f110(long x) { return x + 110; }
static long f111(long x) { return x + 111; }
static long f112(long x) { return x + 112; }
static long f113(long x) { return x + 113; }
static long f114(long x) { return x + 114; }
static long f115(long x) { return x + 115; }
static long f116(long x) { return x + 116; }
static long f117(long x) { return x + 117; }
static long f118(long x) { return x + 118; }
static long f119(long x) { return x + 119; }
static long c0(long x) {
  long s = 0;
  for (long i = 0; i < x; i++) {
    s += f1(i);
    s += f2(i);
    s += f3(i);
    s += f4(i);
    s += f5(i);
    s += f6(i);
    s += f7(i);
    s += f8(i);
    s += f9(i);
    s += f10(i);
    s += f11(i);
    s += f12(i);
    s += f13(i);
    s += f14(i);
    s += f15(i);
    s += f16(i);
    s += f17(i);
    s += f18(i);
    s += f19(i);
    s += f20(i);
    s += f21(i);
    s += f22(i);
    s += f23(i);
    s += f24(i);
    s += f25(i);
    s += f26(i);
    s += f27(i);
    s += f28(i);
    s += f29(i);
    s += f30(i);
    s += f31(i);
    s += f32(i);
    s += f33(i);
    s += f34(i);
    s += f35(i);
    s += f36(i);
    s += f37(i);
    s += f38(i);
    s += f39(i);
    s += f40(i);
    s += f41(i);
    s += f42(i);
    s += f43(i);
    s += f44(i);
    s += f45(i);
    s += f46(i);
    s += f47(i);
    s += f48(i);
    s += f49(i);
    s += f50(i);
    s += f51(i);
    s += f52(i);
    s += f53(i);
    s += f54(i);
    s += f55(i);
    s += f56(i);
    s += f57(i);
    s += f58(i);
    s += f59(i);
    s += f60(i);
    s += f61(i);
    s += f62(i);
    s += f63(i);
    s += f64(i);
    s += f65(i);
    s += f66(i);
    s += f67(i);
    s += f68(i);
    s += f69(i);
    s += f70(i);
    s += f71(i);
    s += f72(i);
    s += f73(i);
    s += f74(i);
    s += f75(i);
    s += f76(i);
    s += f77(i);
    s += f78(i);
    s += f79(i);
    s += f80(i);
    s += f81(i);
    s += f82(i);
    s += f83(i);
    s += f84(i);
    s += f85(i);
    s += f86(i);
    s += f87(i);
    s += f88(i);
    s += f89(i);
    s += f90(i);
    s += f91(i);
    s += f92(i);
    s += f93(i);
    s += f94(i);
    s += f95(i);
    s += f96(i);
    s += f97(i);
    s += f98(i);
    s += f99(i);
    s += f100(i);
    s += f101(i);
    s += f102(i);
    s += f103(i);
    s += f104(i);
    s += f105(i);
    s += f106(i);
    s += f107(i);
    s += f108(i);
    s += f109(i);
    s += f110(i);
    s += f111(i);
    s += f112(i);
    s += f113(i);
    s += f114(i);
    s += f115(i);
    s += f116(i);
    s += f117(i);
    s += f118(i);
    s += f119(i);
  }
  return s;
}
int main(void) { return (int)((c0(2) + c0(3)) & 0x7f); }
