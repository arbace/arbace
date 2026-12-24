int m() { return [](int k = 1'000) { return k + 2; }(1); }
const char* s() { return [](const char* p = R"(")") { return p; }(); }
int t() { return [](char c = '/') { return c * 2; }(); }
