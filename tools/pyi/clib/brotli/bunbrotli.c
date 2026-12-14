/* The C side of node:zlib's brotli on jsi's Bun host (JS11.4 round 2): brotli 1.1.0's encoder and decoder as one node program,
   arbace/js/bun/brotli's Nodes. The Go glue (go/arbace/js/bun/ccomp) calls the library's functions directly (the encoder
   and decoder streams, their parameters, shared dictionaries); this file only gives the program its entry. */

#include <brotli/decode.h>
#include <brotli/encode.h>

/* musl's libc initialization, which arbace/clib calls once (see bzip2's pybz2.c). */
void __init_libc(char **envp, char *pn);

/* A program needs an entry; the library's is never run. It names __init_libc, so the link keeps it. */
int main(void)
{
    __init_libc((char **)0, (char *)0);
    return BrotliEncoderVersion() > 0 && BrotliDecoderVersion() > 0 ? 0 : 1;
}
