static const struct insn { unsigned char code; const char *name, *form; } insns[] = {
  { 0x10, "add", "[r1, r2, r3]" },
  { 0x11, "neg", "[, r2, r3]" },
  { 0x12, "load", "[r1, ,]" },
  { 0x13, "halt", "[]" },
  { 0x14, "swap", "[r1 , r2 , r3]" },
  { 0x20, "go", "go ;" },
  { 0x21, "branch", "branch if zero ;" },
  { 0x22, "loop", "loop if r1, not zero ;" },
};
