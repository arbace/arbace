/* zlib 1.2.11 at work, for the core's roads: every level and strategy over texts, noise and runs, through deflate and inflate in
   pieces, the window and the memory level varied, a preset dictionary, gzip's header, raw streams, a flush in the middle, and
   streams cut short or damaged, each answer printed (the lengths, the checks, the codes). An argument repeats the levels. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "zlib.h"

#define N 60000
static unsigned char src[N], z[2 * N + 1000], back[N + 16];
static unsigned rnd = 12345;
static unsigned next(void) { rnd = rnd * 1103515245u + 12345u; return rnd >> 16 & 0x7fff; }

static void fill(int kind) {
  static const char *w[] = {"the ", "core ", "of ", "a ", "program ", "is ", "its ", "memory, ", "and ", "the\n", "rest ", "follows. "};
  size_t n = 0;
  while (n < N)
    if (kind == 0) { const char *s = w[next() % 12]; size_t l = strlen(s); if (l > N - n) l = N - n; memcpy(src + n, s, l); n += l; }
    else if (kind == 1) src[n++] = (unsigned char)next();
    else { size_t l = next() % 700 + 1; int c = next() % 5; if (l > N - n) l = N - n; memset(src + n, c, l); n += l; }
}

static size_t pack(z_stream *s, size_t n, int in, int out, int flush) {
  size_t at = 0;
  s->next_in = src; s->avail_in = 0; s->next_out = z; s->avail_out = 0;
  for (;;) {
    if (s->avail_in == 0 && at < n) { s->avail_in = n - at < (size_t)in ? n - at : (size_t)in; at += s->avail_in; }
    if (s->avail_out == 0) s->avail_out = out;
    int r = deflate(s, at < n ? flush : Z_FINISH);
    if (r == Z_STREAM_END) return s->total_out;
    if (r != Z_OK && r != Z_BUF_ERROR) { printf("deflate %d\n", r); exit(1); }
  }
}

static int unpack(z_stream *s, size_t zn, int in, int out) {
  size_t at = 0; int r;
  s->next_in = z; s->avail_in = 0; s->next_out = back; s->avail_out = 0;
  do {
    if (s->avail_in == 0 && at < zn) { s->avail_in = zn - at < (size_t)in ? zn - at : (size_t)in; at += s->avail_in; }
    if (s->avail_out == 0) { size_t left = N + 16 - s->total_out; if (left == 0) return 100; s->avail_out = left < (size_t)out ? left : (size_t)out; }
    r = inflate(s, Z_NO_FLUSH);
  } while (r == Z_OK);
  return r;
}

int main(int argc, char **argv) {
  static const char *kinds[] = {"text", "noise", "runs"}, *strat[] = {"default", "filtered", "huffman", "rle", "fixed"};
  int times = argc > 1 ? atoi(argv[1]) : 1, bad = 0;
  printf("zlib %s, flags %lx\n", zlibVersion(), zlibCompileFlags() & 0xff);
  while (times-- > 0)
    for (int k = 0; k < 3; k++) {
      fill(k);
      printf("%s crc %08lx adler %08lx\n", kinds[k], crc32(0, src, N), adler32(1, src, N));
      for (int st = 0; st < 5; st++) {
        printf("%s:", strat[st]);
        for (int lv = 0; lv <= 9; lv++) {
          z_stream s = {0}, d = {0};
          if (deflateInit2(&s, lv, Z_DEFLATED, 9 + lv % 7 + (lv % 7 > 6), 1 + lv % 9, st) != Z_OK) { printf(" init"); bad = 1; continue; }
          size_t n = pack(&s, N, 1000 + 777 * lv, 4096, Z_NO_FLUSH);
          deflateEnd(&s);
          memset(back, 0, N);
          int r = inflateInit(&d) == Z_OK ? unpack(&d, n, 513, 3000) : -9;
          inflateEnd(&d);
          int ok = r == Z_STREAM_END && memcmp(src, back, N) == 0;
          printf(" %lu/%08lx%s", (unsigned long)n, crc32(0, z, n), ok ? "" : "!"); bad |= !ok;
        }
        puts("");
      }
    }
  fill(0);
  { uLongf n = sizeof z, m = N;                       /* the one-call functions, a stream cut short, an output too small */
    int a = compress2(z, &n, src, N, 9), b = uncompress(back, &m, z, n);
    printf("compress2 %d %lu, uncompress %d %lu %d, bound %lu\n", a, n, b, m, memcmp(src, back, N), compressBound(N));
    m = N; printf("cut short %d", uncompress(back, &m, z, n / 2)); m = 100; printf(", no room %d\n", uncompress(back, &m, z, n));
    for (int i = 0; i < 12; i++) {                    /* a byte damaged */
      size_t at = i * (n / 12); unsigned char o = z[at]; z_stream d = {0};
      z[at] ^= 0x55; inflateInit(&d); int r = unpack(&d, n, 4000, 5000);
      printf("damaged at %zu: %d %s, %lu out\n", at, r, d.msg ? d.msg : "-", d.total_out); inflateEnd(&d); z[at] = o;
    } }
  { z_stream s = {0}, d = {0}; const Bytef *dict = (const Bytef *)"the core of a program is its memory, and the rest follows. ";
    deflateInit(&s, 6); deflateSetDictionary(&s, dict, 59); size_t n = pack(&s, 5000, 5000, 9000, Z_NO_FLUSH); deflateEnd(&s);
    inflateInit(&d); d.next_in = z; d.avail_in = n; d.next_out = back; d.avail_out = N; int r = inflate(&d, Z_FINISH);
    printf("dictionary: %zu bytes, asked %d %08lx, wrong %d", n, r, d.adler, inflateSetDictionary(&d, dict, 58));
    r = inflateSetDictionary(&d, dict, 59); int e = inflate(&d, Z_FINISH);
    printf(", right %d %d %d\n", r, e, memcmp(src, back, 5000)); inflateEnd(&d); }
  { z_stream s = {0}, d = {0}; gz_header h = {0}, g = {0}; char name[40];      /* gzip */
    h.name = (Bytef *)"file.txt"; h.time = 1234567890; h.os = 3; h.hcrc = 1; g.name = (Bytef *)name; g.name_max = 40;
    deflateInit2(&s, 6, Z_DEFLATED, 31, 8, 0); deflateSetHeader(&s, &h); size_t n = pack(&s, N, 7000, 7000, Z_NO_FLUSH); deflateEnd(&s);
    inflateInit2(&d, 47); inflateGetHeader(&d, &g); int r = unpack(&d, n, 100, 4000);
    printf("gzip: %zu %d %s %lu %d %d\n", n, r, name, (unsigned long)g.time, g.done, memcmp(src, back, N)); inflateEnd(&d); }
  { z_stream s = {0}, d = {0};                         /* raw, full flushes, the level changed on the way, a copy, sync */
    deflateInit2(&s, 1, Z_DEFLATED, -15, 8, 0); size_t n = pack(&s, N, 9000, 60000, Z_FULL_FLUSH); deflateEnd(&s);
    inflateInit2(&d, -15); int r = unpack(&d, n, 5000, 60000);
    printf("raw: %zu %d %d\n", n, r, memcmp(src, back, N)); inflateReset(&d);
    d.next_in = z + 10; d.avail_in = n - 10; d.next_out = back; d.avail_out = N;
    r = inflateSync(&d); int e = inflate(&d, Z_FINISH); printf("sync: %d %d, %lu out\n", r, e, d.total_out); inflateEnd(&d);
    z_stream a = {0}, b = {0}; deflateInit(&a, 9); a.next_in = src; a.avail_in = 20000; a.next_out = z; a.avail_out = sizeof z;
    deflate(&a, Z_NO_FLUSH); deflateParams(&a, 1, Z_FILTERED); deflateCopy(&b, &a); a.avail_in = b.avail_in = 10000;
    static unsigned char z2[2 * N]; size_t had = a.total_out; memcpy(z2, z, had); b.next_out = z2 + had;
    e = deflate(&a, Z_FINISH); r = deflate(&b, Z_FINISH);
    printf("params and copy: %d %d %lu %lu %d\n", e, r, a.total_out, b.total_out, memcmp(z, z2, a.total_out)); deflateEnd(&a); deflateEnd(&b); }
  return bad ? 1 : 9;
}
