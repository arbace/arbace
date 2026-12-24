// Java's Unicode escapes (JLS 3.3) in a constructor call and in literals: the forms are those of the text decoded.
package lay;

class Esc {
  Esc() { \u0073uper(); }
  int a = 0x1\u0030, b = 1\u0030, c = \u0030x10, d = 1\u005f0, e = 0\u00317, f = -0x\u0031f, g = \u002d0x10;
  long l = 0x1\u0030L, m = 0b1\u0031\u004c;
  double x = 1\u002e5, y = 1e\u002b2; float z = 0x1.8\u00701f;
  char q = '\u005cn', r = '\u005c\u005c', t = '\u0041';
  String s = "\u0041\u005c\u0022b", u = \u0022x\u0022;
}
