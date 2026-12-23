#line 1 "zz/fake.h"
const unsigned char e[] = {
#embed "res.bin"
};
#if __has_embed("only_sub.bin")
static const char *has = "HAS_EMBED_SUB";
#else
static const char *has = "NO_EMBED_SUB";
#endif
