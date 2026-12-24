#include "pack.h"
#pragma pack(pop)
int main() { H h = {1, 2}; return h.i + sizeof(H); }
