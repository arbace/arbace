int f(int x) { switch (x) { case 5 ... 6: return 1; case 2 ... 9: return 4; case 7: return 5; } return 0; } int main() { } // error: duplicate (or overlapping) case value
