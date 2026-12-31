import lib
from lib import half, greet, small
print(half(3), half(2.5), greet("Ada"), lib.is_big(200))
for f in (lambda: small(300), lambda: half("x"), lambda: greet("a\0b"), lambda: half(), lambda: lib.none()):
    try:
        print(f())
    except Exception as e:
        print(type(e).__name__, e)
