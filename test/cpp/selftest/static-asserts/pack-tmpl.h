#pragma pack(push, 1)
#define PACKED_TWO(n) _Pragma("pack(push, 2)") struct n { char c; int i; }; _Pragma("pack(pop)")
#pragma pack(pop)
