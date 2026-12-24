"""pyi-drop-1223: a file held in one of many places writes nothing before it goes, all of it when it has gone."""
import collections
import contextvars
import functools
import itertools
import logging
import os
import tempfile
import threading
import types
d = tempfile.mkdtemp()
p = os.path.join(d, "held.txt")
def text():
    with open(p) as f: return f.read()
def ops(k):
    f = open(p, "w"); f.write(k); return f
def gen(f):
    yield
    f
class S: __slots__ = ("x",)
class D(dict): pass
class T(threading.local): pass
def slot(f): s = S(); s.x = f; return s
def sub(f): d = D(); d["k"] = f; return d
def attr(f): d = D(); d.k = f; return d
def fn(f):
    def g(): pass
    g.f = f; return g
def exc(f):
    e = ValueError(f); return e
def started(f): g = gen(f); next(g); return g
def tb(f):
    try: raise KeyError
    except KeyError as e: return e
def ctx(f):
    v = contextvars.ContextVar("v"); c = contextvars.copy_context(); c.run(v.set, f); return c
def local(f): t = T(); t.f = f; return t
holders = dict(name=lambda f: f, method=lambda f: f.write, partial=lambda f: functools.partial(f.write, "z"),
    partial2=lambda f: functools.partial(print, file=f), default=lambda f: (lambda x=f: x), kwonly=lambda f: (lambda *, x=f: x),
    cell=lambda f: (lambda: f), gen=lambda f: gen(f), started=started, map=lambda f: map(f.write, ["z"]),
    zip=lambda f: zip([f]), iter=lambda f: iter([f]), chain=lambda f: itertools.chain([f]), rep=lambda f: itertools.repeat(f),
    deque=lambda f: collections.deque([f]), dd=lambda f: collections.defaultdict(list, a=f), od=lambda f: collections.OrderedDict(a=f),
    counter=lambda f: collections.Counter({f: 1}), key=lambda f: {f: 1}, set=lambda f: {f}, fset=lambda f: frozenset([f]),
    tuple=lambda f: (((f,),),), slot=slot, sub=sub, attr=attr, fn=fn, exc=exc, tb=tb, ctx=ctx, local=local,
    ns=lambda f: types.SimpleNamespace(f=f),
    proxy=lambda f: types.MappingProxyType({"f": f}), values=lambda f: {"a": f}.values(),
    chainmap=lambda f: collections.ChainMap({"f": f}), slice=lambda f: slice(f), prop=lambda f: property(f.write),
    rev=lambda f: reversed([f]), enum=lambda f: enumerate([f]), nt=lambda f: collections.namedtuple("N", "a")(f))
for k, h in holders.items():
    x = h(ops(k))
    a = [text() for _ in range(3)]
    x = None
    b = text()
    print(k, set(a) == {""}, b == k, b if b != k else "")
os.unlink(p)
handler = logging.FileHandler(p)
logging.getLogger().addHandler(handler)
handler.stream.write("in a log")
print("logging", repr(text()), repr(text()))
handler.close()
print("closed", repr(text()))
os.unlink(p)
os.rmdir(d)
