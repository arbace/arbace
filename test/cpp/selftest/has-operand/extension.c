// after-tag 446 (review 495's F3) in C's configuration: __has_extension asks its own row (c/target/has.tsv's, gcc's answers:
// c-common.cc's HF_FLAG_EXT features and C's extensions), no longer __has_feature's: gnu_asm_goto_with_outputs is 0 to
// __has_feature and 1 to __has_extension; attribute_deprecated_with_message has no __has_feature row
#if __has_extension(gnu_asm_goto_with_outputs)
int a;
#endif
#if __has_feature(gnu_asm_goto_with_outputs)
int b;
#endif
#if __has_extension(attribute_deprecated_with_message)
int c;
#endif
int z;
