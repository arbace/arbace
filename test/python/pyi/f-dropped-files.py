"""pyi-drop-1223: a file dropped without close(): the bytes its last reference's end writes are there for whoever looks next."""
import bz2
import csv
import gzip
import importlib
import mmap
import os
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import zipfile

d = tempfile.mkdtemp()
p = os.path.join(d, "a.txt")
q = os.path.join(d, "b.txt")


def text(path=p):
    with open(path) as f:
        return f.read()


# the drop: a temporary, a local at its function's return, del, a list dropped, a rebinding
open(p, "w").write("one")
print("temporary", repr(text()))


def effect():
    open(p, "w").write("two")


effect()
print("function", repr(text()))


def local():
    f = open(p, "w")
    f.write("three")


local()
print("local", repr(text()))


def deleted():
    f = open(p, "w")
    f.write("four")
    del f
    return text()


print("del", repr(deleted()))
[open(p, "w").write(c) for c in "5"]
print("comprehension", repr(text()))
f = open(p, "w")
f.write("six")
f = None
print("rebinding", repr(text()))


def raises():
    f = open(p, "w")
    f.write("seven")
    raise ValueError


try:
    raises()
except ValueError:
    pass
print("exception", repr(text()))


def generated():
    f = open(p, "w")
    f.write("eight")
    yield 1
    yield 2


next(generated())
print("generator", repr(text()))


class Log:
    def __init__(self, path):
        self.f = open(path, "w")

    def __call__(self, s):
        self.f.write(s)


Log(p)("nine")
print("instance", repr(text()))

# one still held keeps its bytes, however it is held, and lets go of them when it goes
f = open(p, "w")
f.write("held")
print("held", repr(text()), os.path.getsize(p))
f.flush()
print("flushed", repr(text()))
del f


class Box:
    pass


box = Box()
box.a = Box()
box.a.b = [Log(p)]
box.a.b[0]("deep")
print("held deep", repr(text()), repr(text()))
box.a = None
print("let go", repr(text()))


def closure():
    f = open(p, "w")
    return lambda s: f.write(s)


w = closure()
w("cell")
print("held by a cell", repr(text()), repr(text()))
w = None
print("let go", repr(text()))
row = csv.writer(open(p, "w"))
row.writerow([1, 2])
print("held by csv", repr(text()), repr(text()))
row = None
print("let go", repr(text()))

# what holds the file for the program
csv.writer(open(p, "w")).writerow(["x", "y"])
print("csv", repr(text()))
gzip.open(p, "wt").write("zipped")
print("gzip", repr(gzip.open(p, "rt").read()))
bz2.open(p, "wt").write("bzipped")
print("bz2", repr(bz2.open(p, "rt").read()))
zipfile.ZipFile(p, "w").writestr("n", "in a zip")
print("zipfile", zipfile.is_zipfile(p) and zipfile.ZipFile(p).read("n"))

# who looks: the size, a descriptor, a directory's entry, a file opened before
open(p, "w").write("12345")
print("getsize", os.path.getsize(p))
open(p, "a").write("67")
print("append", os.stat(p).st_size)
fd = os.open(p, os.O_RDONLY)
open(p, "a").write("89")
print("fstat", os.fstat(fd).st_size)
open(p, "a").write("0")
print("lseek", os.lseek(fd, 0, os.SEEK_END))
open(p, "a").write("!")
print("os.read", os.read(fd, 10))
os.close(fd)
open(p, "w").write("entry")
print("scandir", [e.stat().st_size for e in os.scandir(d) if e.name == "a.txt"])
r = open(p)
open(p, "a").write(" more")
print("read before", repr(r.read()))
r.close()
b = open(p, "r+")
print("itself", repr(b.read()), b.write("."), b.seek(0), repr(b.read()))
b.close()
open(p, "wb").write(b"mapped")
with open(p, "rb") as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as m:
    print("mmap", m[:])
open(q, "w").write("moved")
os.replace(q, p)
print("replace", repr(text()))
open(p, "w").write("copied")
shutil.copyfile(p, q)
print("copyfile", repr(text(q)))
os.symlink(p, q + ".link")
open(q + ".link", "w").write("linked")
print("symlink", repr(text()))
open(os.path.join(d, "dropped_module.py"), "w").write("value = 42\n")
sys.path.insert(0, d)
importlib.invalidate_caches()
print("import", importlib.import_module("dropped_module").value)

# two files on one path: each writes when it goes
open(p, "w").write("aaaa")
open(p, "w").write("bb")
print("one after the other", repr(text()))
f, g = open(p, "w"), open(p, "w")
f.write("aaaa")
g.write("bb")
f = None
g = None
print("in the order opened", repr(text()))

# another process, a pipe's other end, a thread
open(p, "w").write("for a child")
print("child", subprocess.run(["cat", p], capture_output=True).stdout)
r, w = os.pipe()
open(w, "w").write("piped")
print("pipe", os.read(r, 100), os.read(r, 100))
os.close(r)
c = subprocess.Popen(["cat"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
c.stdin.write("to a child")
c.stdin = None
print("stdin", repr(c.stdout.read()), c.wait())
c.stdout.close()
r, w = os.pipe()
got = []
t = threading.Thread(target=lambda: got.append((os.read(r, 100), os.read(r, 100))))
t.start()
open(w, "w").write("to a thread")
t.join()
print("thread", got)
os.close(r)
c = subprocess.Popen(["sh", "-c", 'while [ ! -s "$0" ]; do sleep 0.01; done; cat "$0"', q + "2"], stdout=subprocess.PIPE)
open(q + "2", "w").write("polled")
for _ in range(500):
    if c.poll() is not None:
        break
    time.sleep(0.01)
else:
    c.kill()
print("polled", c.communicate()[0])
shutil.rmtree(d)
