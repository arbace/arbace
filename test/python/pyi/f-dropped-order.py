"""pyi-drop-1223: a file dropped without close() is written before a reader opened earlier reads on, and before what changes the file next."""
import fcntl
import gc
import os
import subprocess
import sys
import tempfile
import threading
from concurrent import interpreters

d = tempfile.mkdtemp()
P = os.path.join(d, "order.txt")


def text():
    with open(P) as f:
        return f.read()


def drop(data, mode="ab"):
    open(P, mode).write(data)


def reader(*args):
    open(P, "wb").close()
    return open(P, *args)


# a reader opened before the drop
reads = dict(
    read=lambda g: g.read(), read_n=lambda g: g.read(5), read1=lambda g: g.read1(5), peek=lambda g: g.peek(3), readline=lambda g: g.readline(),
    lines=lambda g: list(g), readinto=lambda g: g.readinto(bytearray(4)), raw_read=lambda g: g.raw.read(4), raw_all=lambda g: g.raw.readall(),
    raw_into=lambda g: g.raw.readinto(bytearray(4)), os_read=lambda g: os.read(g.fileno(), 4), os_readinto=lambda g: os.readinto(g.fileno(), bytearray(4)),
    pread=lambda g: os.pread(g.fileno(), 4, 0), readv=lambda g: os.readv(g.fileno(), [bytearray(2), bytearray(2)]),
    preadv=lambda g: os.preadv(g.fileno(), [bytearray(4)], 0), seek_end=lambda g: g.seek(0, 2), fstat=lambda g: os.fstat(g.fileno()).st_size)
for name, read in reads.items():
    g = reader("rb")
    drop(b"123")
    print(name, read(g))
    g.close()
for name, read in dict(text_n=lambda g: g.read(2), text_line=lambda g: g.readline(), text_next=lambda g: next(g)).items():
    g = reader()
    drop(b"1234\n")
    print(name, repr(read(g)))
    g.close()

# what changes the file after the drop
g = reader("r+b")
for name, change in dict(os_truncate=lambda: os.truncate(P, 2), ftruncate=lambda: os.ftruncate(g.fileno(), 2), truncate=lambda: g.truncate(2),
                         pwrite=lambda: os.pwrite(g.fileno(), b"X", 1), pwritev=lambda: os.pwritev(g.fileno(), [b"Y"], 1),
                         fallocate=lambda: os.posix_fallocate(g.fileno(), 0, 7)).items():
    os.truncate(P, 0)
    drop(b"hello")
    change()
    print(name, repr(text()))
g.close()
drop(b"hello", "wb")
os.utime(P, (1, 1))
print("utime", os.stat(P).st_mtime)
for name, write in dict(write=lambda g: (g.write(b"2"), g.flush()), os_write=lambda g: os.write(g.fileno(), b"2"),
                        writev=lambda g: os.writev(g.fileno(), [b"2", b"3"])).items():
    g = reader("ab")
    drop(b"1")
    write(g)
    print(name, repr(text()))
    g.close()


# a lock ends with its file
def locked(lock):
    f = open(P, "w")
    lock(f, fcntl.LOCK_EX)


locked(fcntl.flock)
with open(P, "w") as g:
    fcntl.flock(g, fcntl.LOCK_EX | fcntl.LOCK_NB)
    print("flock free")

# a pipe's writer dropped, its reader's buffer asked by the line and by the count
for name, read in dict(pipe_line=lambda f: f.readline(), pipe_n=lambda f: f.read(9), pipe_all=lambda f: f.read()).items():
    p = subprocess.Popen(["cat"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
    p.stdin.write("hi")
    p.stdin = None
    print(name, repr(read(p.stdout)), p.wait())
    p.stdout.close()

# threads that drop and look at once, one of them holding a file
def work(k):
    path = "%s.%d" % (P, k)
    held = open(path + "h", "w")
    held.write("held")
    for i in range(40):
        s = "%d-%d" % (k, i)
        open(path, "w").write(s)
        with open(path) as f:
            if f.read() != s:
                wrong.append(s)
    if os.path.getsize(path + "h"):
        wrong.append("held")
    held.close()
    os.unlink(path)
    os.unlink(path + "h")


wrong = []
for n in (2, 6):
    ts = [threading.Thread(target=work, args=(k,)) for k in range(n)]
    for t in ts:
        t.start()
    for t in ts:
        t.join()
    print("threads", n, wrong)


# a finalizer that writes to the file it alone holds
class Late:
    def __init__(self):
        self.f = open(P, "w")

    def __del__(self):
        self.f.write("late")
        self.f.flush()


Late()
print("__del__", os.path.getsize(P), repr(text()))

# a look runs no finalizer of another object: this one takes a lock that the looking thread holds
class Locks:
    def __del__(self):
        got.append(lock.acquire(timeout=5))
        if got[-1]:
            lock.release()


got, lock = [], threading.Lock()
Locks()
with lock:
    drop(b"looked", "wb")
    print("look under a lock", repr(text()))
gc.collect()
print("the other finalizer", got)

# what a look finds dead in a subinterpreter runs before that one ends
sub = interpreters.create()
sub.exec(f"""
class Marks:
    def __del__(self, open=open):
        with open({P + ".mark"!r}, "w") as f:
            f.write("marked")
Marks()
open({P!r}, "w").write("in sub")
assert open({P!r}).read() == "in sub"
""")
sub.close()
print("subinterpreter", repr(text()), os.path.exists(P + ".mark"))
os.unlink(P + ".mark")

# a dropped file's descriptor by its number
f = open(P, "w")
fd = f.fileno()
f.write("number")
f = None
try:
    os.close(fd)
    print("close: open still")
except OSError as e:
    print("close", e.errno, repr(text()))

# the process's end without finalization
for name, end in dict(_exit="os._exit(0)", kill="os.kill(os.getpid(), 9)").items():
    os.unlink(P)
    subprocess.run([sys.executable, "-c", "import os, sys\nopen(sys.argv[1], 'w').write('last')\n" + end, P])
    print(name, repr(text()))
os.unlink(P)
os.rmdir(d)
