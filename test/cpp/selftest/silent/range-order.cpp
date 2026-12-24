// several overlapping labels (a9a3's N1 wording note): g++ words by the first label in source order that meets an earlier one,
// here `case 7:`, "duplicate case value", not by `case 2 ... 6:`, which meets `case 5 ... 10:` too; g++ 15.2: 3:73 "duplicate case value", 3:91
// "duplicate (or overlapping) case value"; clang++ 23: 3:53 "duplicate case value '6'" (the queue's range-order.txt)
int sw(int x) { switch (x) { case 1: return 1; case 5 ... 10: return 2; case 7: return 3; case 2 ... 6: return 4; default: return 0; } }
int main() { return sw(7); }
