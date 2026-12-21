// std: gnu++23
// after-tag 222/233 (clang's static-assert.cpp, `static_assert(false, U"\xFFFFFFFF");`): a wide literal's code unit that is no
// character, a surrogate or above 0x10FFFF, is a hexadecimal escape in the print, and a hexadecimal digit after it an octal one;
// the printer threw "a code unit: 4294967295"
const char32_t s[] = U"\xFFFFFFFF" U"\xD800" U"a";
const char16_t t[] = u"\xDC00" u"1";
const wchar_t w[] = L"\x80000001" L"\x110000" L"F";
const char32_t c = U'\xFFFFFFFF';
int main() {
  bool ok = s[0] == 0xFFFFFFFFu && s[1] == 0xD800 && s[2] == U'a' && s[3] == 0 && t[0] == 0xDC00 && t[1] == u'1';
  ok = ok && w[0] == wchar_t(0x80000001u) && w[1] == 0x110000 && w[2] == L'F' && c == 0xFFFFFFFFu;
  return ok ? 0 : 1;
}
