/* The compressor of the kernel image's payload (klink-1226; doc/core/KERNEL-LINK-SURVEY.md, KL3): standard input to standard output as
   `xz --check=crc32 --threads=1 --x86 --lzma2=dict=128MiB` writes it, on XZ Utils' liblzma (public domain; tools/pyi/clib/xz/lib.conf's pin),
   compiled and linked by Arbace alone (bin/ci nodes, bin/core-kernel native-exe). */
#include <stdio.h>
#include <stdint.h>
#include "lzma.h"

static uint8_t in[1 << 16], out[1 << 16];

int main(void)
{
    lzma_options_lzma o;
    lzma_stream s = LZMA_STREAM_INIT;
    lzma_filter f[3] = { { LZMA_FILTER_X86, NULL }, { LZMA_FILTER_LZMA2, &o }, { LZMA_VLI_UNKNOWN, NULL } };
    lzma_action act = LZMA_RUN;
    lzma_ret r;

    if (lzma_lzma_preset(&o, LZMA_PRESET_DEFAULT)) return 2;
    o.dict_size = 128u << 20;
    r = lzma_stream_encoder(&s, f, LZMA_CHECK_CRC32);
    if (r != LZMA_OK) { fprintf(stderr, "xz: the encoder refuses: %d\n", (int)r); return 2; }
    do {
        if (s.avail_in == 0 && act == LZMA_RUN) {
            s.next_in = in;
            s.avail_in = fread(in, 1, sizeof in, stdin);
            if (ferror(stdin)) { fprintf(stderr, "xz: cannot read\n"); return 2; }
            if (s.avail_in == 0) act = LZMA_FINISH;
        }
        s.next_out = out;
        s.avail_out = sizeof out;
        r = lzma_code(&s, act);
        if (r != LZMA_OK && r != LZMA_STREAM_END) { fprintf(stderr, "xz: %d\n", (int)r); return 2; }
        if (fwrite(out, 1, sizeof out - s.avail_out, stdout) != sizeof out - s.avail_out) { fprintf(stderr, "xz: cannot write\n"); return 2; }
    } while (r != LZMA_STREAM_END);
    lzma_end(&s);
    if (fflush(stdout)) { fprintf(stderr, "xz: cannot write\n"); return 2; }
    return 0;
}
