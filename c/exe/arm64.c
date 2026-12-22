/* The system calls of a static executable on linux/arm64 (cr12-exe2-1222, doc/core/BACKEND-PILOT.md §29.5). C's units are x86-64's (its
   headers, its musl), so a program asks for x86-64's calls: sys_x86 makes each arm64's, by its number, and by its arguments and
   structures where the two kernels' differ. A call it does not know stops the program with its number, status 127. A unit of the
   core of its own like softfp.c: no static. The numbers are those of musl 1.2.6's arch/{x86_64,aarch64}/bits/syscall.h.in, a
   name in both; a number not listed below and past 424 is the same in both. */
typedef unsigned long u64;
long __svc(long n, long a, long b, long c, long d, long e, long f); /* the instruction: arm64's number and arguments */

static long number(long n) {
  switch (n) {
  case 0: return 63; case 1: return 64; case 3: return 57; case 8: return 62; case 9: return 222; case 10: return 226;
  case 11: return 215; case 12: return 214; case 13: return 134; case 14: return 135; case 16: return 29; case 17: return 67;
  case 18: return 68; case 19: return 65; case 20: return 66; case 24: return 124; case 25: return 216; case 26: return 227;
  case 27: return 232; case 28: return 233; case 29: return 194; case 30: return 196; case 32: return 23;
  case 35: return 101; case 36: return 102; case 38: return 103; case 39: return 172; case 40: return 71;
  case 41: return 198; case 42: return 203; case 43: return 202; case 44: return 206; case 45: return 207;
  case 46: return 211; case 47: return 212; case 48: return 210; case 49: return 200; case 50: return 201;
  case 51: return 204; case 52: return 205; case 53: return 199; case 54: return 208; case 55: return 209;
  case 59: return 221; case 60: return 93; case 61: return 260; case 62: return 129; case 63: return 160;
  case 64: return 190; case 65: return 193; case 67: return 197; case 68: return 186; case 69: return 189;
  case 70: return 188; case 73: return 32; case 74: return 82; case 75: return 83; case 76: return 45; case 77: return 46;
  case 79: return 17; case 80: return 49; case 81: return 50; case 91: return 52; case 93: return 55; case 95: return 166;
  case 96: return 169; case 97: return 163; case 98: return 165; case 99: return 179; case 100: return 153;
  case 102: return 174; case 103: return 116; case 104: return 176; case 105: return 146; case 106: return 144;
  case 107: return 175; case 108: return 177; case 109: return 154; case 110: return 173; case 112: return 157;
  case 113: return 145; case 114: return 143; case 115: return 158; case 116: return 159; case 117: return 147;
  case 118: return 148; case 119: return 149; case 120: return 150; case 121: return 155; case 122: return 151;
  case 123: return 152; case 124: return 156; case 125: return 90; case 126: return 91; case 127: return 136;
  case 128: return 137; case 129: return 138; case 130: return 133; case 131: return 132; case 135: return 92;
  case 137: return 43; case 138: return 44; case 140: return 141; case 141: return 140; case 142: return 118;
  case 143: return 121; case 144: return 119; case 145: return 120; case 146: return 125; case 147: return 126;
  case 148: return 127; case 149: return 228; case 150: return 229; case 151: return 230; case 152: return 231;
  case 153: return 58; case 155: return 41; case 157: return 167; case 159: return 171; case 160: return 164;
  case 161: return 51; case 162: return 81; case 163: return 89; case 164: return 170; case 165: return 40;
  case 166: return 39; case 170: return 161; case 171: return 162; case 179: return 60; case 180: return 42;
  case 186: return 178; case 187: return 213; case 188: return 5; case 189: return 6; case 190: return 7; case 191: return 8;
  case 192: return 9; case 193: return 10; case 194: return 11; case 195: return 12; case 196: return 13;
  case 197: return 14; case 198: return 15; case 199: return 16; case 200: return 130; case 202: return 98;
  case 203: return 122; case 204: return 123; case 212: return 18; case 216: return 234; case 217: return 61;
  case 218: return 96; case 219: return 128; case 220: return 192; case 221: return 223; case 222: return 107;
  case 223: return 110; case 224: return 108; case 225: return 109; case 226: return 111; case 227: return 112;
  case 228: return 113; case 229: return 114; case 230: return 115; case 231: return 94; case 234: return 131;
  case 237: return 235; case 238: return 237; case 239: return 236; case 240: return 180; case 241: return 181;
  case 242: return 182; case 243: return 183; case 244: return 184; case 245: return 185; case 247: return 95;
  case 248: return 217; case 249: return 218; case 250: return 219; case 251: return 30; case 252: return 31;
  case 254: return 27; case 255: return 28; case 256: return 238; case 258: return 34; case 259: return 33;
  case 260: return 54; case 263: return 35; case 264: return 38; case 265: return 37; case 266: return 36;
  case 267: return 78; case 268: return 53; case 269: return 48; case 270: return 72; case 271: return 73;
  case 272: return 97; case 273: return 99; case 274: return 100; case 275: return 76; case 276: return 77;
  case 277: return 84; case 278: return 75; case 279: return 239; case 280: return 88; case 283: return 85;
  case 285: return 47; case 286: return 86; case 287: return 87; case 288: return 242; case 289: return 74;
  case 290: return 19; case 291: return 20; case 292: return 24; case 294: return 26; case 295: return 69;
  case 296: return 70; case 297: return 240; case 299: return 243; case 302: return 261; case 303: return 264;
  case 305: return 266; case 306: return 267; case 307: return 269; case 308: return 268; case 309: return 168;
  case 310: return 270; case 311: return 271; case 312: return 272; case 314: return 274; case 315: return 275;
  case 316: return 276; case 317: return 277; case 318: return 278; case 319: return 279; case 322: return 281;
  case 323: return 282; case 324: return 283; case 325: return 284; case 326: return 285; case 327: return 286;
  case 328: return 287; case 329: return 288; case 330: return 289; case 331: return 290; case 332: return 291;
  case 334: return 293;
  }
  return n >= 424 && n <= 470 && n != 435 && n != 437 && n != 441 ? n : -1;
}
/* O_DIRECT, O_LARGEFILE and O_DIRECTORY, O_NOFOLLOW: bits 14, 15 and 16, 17 there, the other way round here; its own inverse */
static long flags(long v) { return (v & ~0x3c000l) | (v & 0xc000) << 2 | (v >> 2 & 0xc000); }
/* struct stat of arm64's kernel in s, x86-64's into d */
static void stat(u64 *d, const u64 *s) {
  const unsigned *w = (const unsigned *)s; unsigned *v = (unsigned *)d;
  d[0] = s[0]; d[1] = s[1]; d[2] = w[5]; v[6] = w[4]; v[7] = w[6]; v[8] = w[7]; v[9] = 0; d[5] = s[4]; d[6] = s[6]; d[7] = (long)(int)w[14];
  for (long i = 8; i < 15; i++) d[i] = s[i];
  d[15] = 0; d[16] = 0; d[17] = 0;
}
static void unknown(long n) {
  u64 m[12]; char *b = (char *)m; long k = 31, p = 1;
  m[0] = 0x203a656361627261ul; m[1] = 0x2d36387820656874ul; m[2] = 0x6574737973203436ul; m[3] = 0x206c6c6163206dul;
  u64 t[5]; t[0] = 0x206f6e2073616820ul; t[1] = 0x74616c736e617274ul; t[2] = 0x61206f74206e6f69ul; t[3] = 0xa732734366d72ul;
  while (n / p > 9) p *= 10;
  for (; p; p /= 10) b[k++] = '0' + n / p % 10;
  for (long i = 0; i < 31; i++) b[k++] = ((char *)t)[i];
  __svc(64, 2, (long)b, k, 0, 0, 0); __svc(94, 127, 0, 0, 0, 0, 0);
}

long sys_x86(long n, long a, long b, long c, long d, long e, long f) {
  const long cwd = -100; u64 s[20]; long r, i;
  switch (n) {
  /* the paths', of the directory open now */
  case 2: return __svc(56, cwd, a, flags(b), c, 0, 0);            /* open */
  case 85: return __svc(56, cwd, a, 01101, b, 0, 0);              /* creat */
  case 257: return __svc(56, a, b, flags(c), d, 0, 0);            /* openat */
  case 21: return __svc(48, cwd, a, b, 0, 0, 0);                  /* access */
  case 82: return __svc(38, cwd, a, cwd, b, 0, 0);                /* rename */
  case 83: return __svc(34, cwd, a, b, 0, 0, 0);                  /* mkdir */
  case 84: return __svc(35, cwd, a, 0x200, 0, 0, 0);              /* rmdir */
  case 86: return __svc(37, cwd, a, cwd, b, 0, 0);                /* link */
  case 87: return __svc(35, cwd, a, 0, 0, 0, 0);                  /* unlink */
  case 88: return __svc(36, a, cwd, b, 0, 0, 0);                  /* symlink */
  case 89: return __svc(78, cwd, a, b, c, 0, 0);                  /* readlink */
  case 90: return __svc(53, cwd, a, b, 0, 0, 0);                  /* chmod */
  case 92: return __svc(54, cwd, a, b, c, 0, 0);                  /* chown */
  case 94: return __svc(54, cwd, a, b, c, 0x100, 0);              /* lchown */
  case 133: return __svc(33, cwd, a, b, c, 0, 0);                 /* mknod */
  /* stat, fstat, lstat, newfstatat */
  case 4: r = __svc(79, cwd, a, (long)s, 0, 0, 0); if (r == 0) stat((u64 *)b, s); return r;
  case 5: r = __svc(80, a, (long)s, 0, 0, 0, 0); if (r == 0) stat((u64 *)b, s); return r;
  case 6: r = __svc(79, cwd, a, (long)s, 0x100, 0, 0); if (r == 0) stat((u64 *)b, s); return r;
  case 262: r = __svc(79, a, b, (long)s, d, 0, 0); if (r == 0) stat((u64 *)c, s); return r;
  /* descriptors */
  case 22: return __svc(59, a, 0, 0, 0, 0, 0);                    /* pipe */
  case 293: return __svc(59, a, flags(b), 0, 0, 0, 0);            /* pipe2 */
  case 33: if (a == b) { r = __svc(25, a, 1, 0, 0, 0, 0); return r < 0 ? r : a; } return __svc(24, a, b, 0, 0, 0, 0); /* dup2 */
  case 72:                                                        /* fcntl: F_GETFL's and F_SETFL's flags */
    if (b == 4) c = flags(c);
    r = __svc(25, a, b, c, 0, 0, 0); return b == 3 && r >= 0 ? flags(r) : r;
  case 7:                                                         /* poll: its milliseconds a time */
    if (c >= 0) { s[0] = (int)c / 1000; s[1] = (int)c % 1000 * 1000000l; }
    return __svc(73, a, b, (int)c < 0 ? 0 : (long)s, 0, 0, 0);
  case 23:                                                        /* select: its microseconds; the time left not written back */
    if (e) { s[0] = ((u64 *)e)[0]; s[1] = ((u64 *)e)[1] * 1000; }
    return __svc(72, a, b, c, d, e ? (long)s : 0, 0);
  case 213: return __svc(20, 0, 0, 0, 0, 0, 0);                   /* epoll_create */
  case 284: return __svc(19, a, 0, 0, 0, 0, 0);                   /* eventfd */
  case 253: return __svc(26, 0, 0, 0, 0, 0, 0);                   /* inotify_init */
  case 233:                                                       /* epoll_ctl: struct epoll_event, 12 bytes there and 16 here */
    if (d) { s[0] = *(unsigned *)d; s[1] = *(u64 *)(d + 4); }
    return __svc(21, a, b, c, d ? (long)s : 0, 0, 0);
  case 232: e = 0; f = 8;                                         /* epoll_wait */
  case 281:                                                       /* epoll_pwait: at most 8 events at a time into s */
    if (c > 8) c = 8;
    r = __svc(22, a, (long)s, c, d, e, f);
    for (i = 0; i < r; i++) { *(unsigned *)(b + 12 * i) = s[2 * i]; *(u64 *)(b + 12 * i + 4) = s[2 * i + 1]; }
    return r;
  /* processes */
  case 57: case 58: return __svc(220, 17, 0, 0, 0, 0, 0);         /* fork, vfork: clone(SIGCHLD) */
  case 34: return __svc(73, 0, 0, 0, 0, 0, 0);                    /* pause */
  case 111: return __svc(155, 0, 0, 0, 0, 0, 0);                  /* getpgrp */
  case 37:                                                        /* alarm: setitimer(ITIMER_REAL) */
    s[0] = 0; s[1] = 0; s[2] = (unsigned)a; s[3] = 0;
    r = __svc(103, 0, (long)s, (long)(s + 4), 0, 0, 0); return r < 0 ? r : s[6] + (s[7] != 0);
  case 201:                                                       /* time */
    __svc(113, 0, (long)s, 0, 0, 0, 0); if (a) *(u64 *)a = s[0]; return s[0];
  }
  r = number(n);
  if (r < 0) unknown(n);
  return __svc(r, a, b, c, d, e, f);
}
