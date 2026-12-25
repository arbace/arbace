# python-future-1224: exec, eval and compile() of a text take the future features of the code that calls them; dont_inherit
from __future__ import annotations
import __future__, ast, dataclasses, typing

A = __future__.annotations.compiler_flag
B = __future__.barry_as_FLUFL.compiler_flag

exec('def q(a: int): pass\nprint(q.__annotations__)')
print(eval('(lambda: 0).__code__.co_flags & 0x1000000 != 0'))


def has(c): return [bool(c.co_flags & A), bool(c.co_flags & B)]


class Falsy:
    n = 0
    def __bool__(self): Falsy.n += 1; return False


class Bad:
    def __bool__(self): raise ZeroDivisionError('bool')


print(has(compile('1', 'x', 'eval')), has(compile('1', 'x', 'eval', dont_inherit=True)), has(compile('1', 'x', 'eval', 0, 1)))
print(has(compile('1', 'x', 'eval', dont_inherit=Falsy())), Falsy.n, has(compile('1', 'x', 'eval', A, True)), has(compile('pass', 'x', 'single', B)))
try:
    compile('1', 'x', 'eval', dont_inherit=Bad())
except ZeroDivisionError as e:
    print(e)
print(has(compile(ast.parse('x: int'), 'x', 'exec')), has(compile(ast.parse('x: int'), 'x', 'exec', dont_inherit=True)))

ns = {}
exec('class K:\n a: int = 1', ns)
print(ns['K'].__annotations__)


def f(): return compile('def g(a: str): pass', 'm', 'exec')


exec(f(), ns)
print(ns['g'].__annotations__)
exec('exec("def h(a: nowhere): pass")\nprint(h.__annotations__)', {})
exec(compile('def h(a: int): pass\nprint(h.__annotations__)\nexec("def k(a: int): pass")\nprint(k.__annotations__)', 'm', 'exec', dont_inherit=True), {})
exec('import dataclasses\n@dataclasses.dataclass\nclass D:\n a: int\n b: "str" = "x"', ns)
print([type(x.type).__name__ for x in dataclasses.fields(ns['D'])], typing.get_type_hints(ns['g']))
print(list(map(eval, ['(lambda x: x).__code__.co_flags & 0x1000000'])))

# barry_as_FLUFL's grammar, given to a text by the code that compiles it
c = compile('print(eval("1 <> 2"))\ntry:\n eval("1 != 2")\nexcept SyntaxError as e: print(e.msg)\n'
            'print(eval(compile("1 != 2", "y", "eval", dont_inherit=True)))\nprint(compile("1 <> 2", "y", "eval", 0x400).__class__.__name__)',
            'x', 'exec', B)
exec(c)
try:
    eval('1 <> 2')
except SyntaxError as e:
    print(e.msg)
print([bool(o.co_flags & A) for o in f().co_consts if hasattr(o, 'co_flags')])
