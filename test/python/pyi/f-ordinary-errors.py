"""python-ordinary-1225: the errors of ordinary slips, their texts CPython's: a misspelt keyword, a wrong count, a wrong type."""
import array
import collections
import datetime
import decimal
import hashlib
import io
import json
import re
import struct
import time


def report(first, /, second, *, key=None):
    pass


class Point:
    def __init__(self, name, *, colour=None):
        self.name = name


class Tagged(dict):
    pass


match = re.match("(?P<word>a+)", "aaa")
day = datetime.date(2020, 1, 2)
stamp = datetime.datetime(2020, 1, 2, 3, 4)
price = decimal.Decimal("1.50")
queue = collections.deque([1, 2, 3], 5)
tally = collections.defaultdict(int)

ROWS = """
# a misspelt keyword, and the one it is close to
print(1, sepp="-")
print(1, ennd="")
print(1, colour=2)
sorted([1], reversed=True)
[1].sort(revers=True)
int("1", bas=2)
"a b".split(sepp=" ")
"a".encode(encodng="ascii")
b"a".decode(encodng="ascii")
enumerate([1], strt=1)
enumerate(start=1)
max([1], defalt=1)
open("x", enc="ascii")
report(1, 2, keyy=3)
report(1, secnd=2)
report(first=1, second=2)
report(0, first=1, secnd=2)
Point("a", color=1)
json.dumps(1, indnt=1)
re.sub("a", "b", "c", cout=1)
re.compile("a").sub("b", strin="c")
hashlib.sha256(strin=b"a")
stamp.replace(yar=1)
datetime.datetime(2020, 1, 1, hours=2)
collections.namedtuple("P", "x y")(1, z=2)
struct.pack("i", 1, valu=2)
time.sleep(seconds=1)
# how many
int(1, 2, 3)
sum()
"a".find()
"a".find(sub="a")
"a".strip("a", "b")
"a".join()
"a".replace("a")
"a".format_map()
b"a".translate()
[].append()
[].append(1, 2)
[].insert(1)
[].sort(1, 2, 3)
{}.get()
{}.clear(1)
Tagged().clear(1)
tally.copy(1)
tally.pop()
{1}.symmetric_difference_update()
queue.append()
queue.append(value=1)
queue.copy(1)
bytearray(b"a").upper(1)
bytearray(b"a").append()
(1.5).is_integer(1)
(1).conjugate(1)
float.fromhex()
ValueError().with_traceback()
ValueError().add_note()
slice(1).indices()
array.array("i").append(value=1)
io.StringIO().write()
io.BytesIO().write()
match.group(name="word")
match.start(1, 2)
match.expand()
# the wrong type: a class of another module than builtins is named with it
day + 1
day < stamp.time()
day - "1"
price + 1.5
price < "1"
decimal.Decimal(day)
len(day)
day[0]
match + 1
list(match)
"a" in match
first, second = match
[1][price]
[1][match]
"a" + price
"a" + day
"-".join([day])
"-".join(1)
"-".join(None)
b"-".join([price])
int(day)
int(queue)
float(match)
queue + [1]
queue["a"]
queue.maxlen = 1
"%d" % day
"%d" % queue
"a".find(1)
"a".count(None)
"a".split(1)
"a".replace(None, "b")
"a".center(3, 1)
"a".encode(None)
b"a".replace("a", "b")
b"a".split("a")
str(b"a", None)
round(day)
abs(queue)
-match
~price
range(price)
chr(price)
next(queue)
day()
queue()
isinstance(1, day)
json.dumps(day)
json.dumps(queue)
io.StringIO(1)
io.StringIO().write(b"a")
struct.pack("i", price)
struct.unpack("i", "abcd")
time.sleep("1")
sum(["a", "b"])
sum([day])
del queue["a"]
del day[0]
del (1)["a"]
with day: pass
with queue: pass
for _ in day: pass
raise day
# a key that cannot be hashed
{[]: 1}
{([], 1): 1}
{1: 2}[[]]
{}.pop([])
{1: 2}.pop([])
{[1]}
collections.Counter([[1]])
collections.OrderedDict()[[]]
collections.Counter("abca").most_common(2)
"""


def tell(row):
    scope = dict(globals())
    try:
        try:
            code = compile(row, "row", "eval")
        except SyntaxError:
            exec(compile(row, "row", "exec"), scope)
            return "done"
        return repr(eval(code, scope))
    except Exception as e:
        return type(e).__name__ + ": " + str(e)


for row in ROWS.strip().splitlines():
    print(row if row.startswith("#") else row + "\n    " + tell(row))

print(copyright.__class__, "Python Software Foundation" in str(copyright), str(credits).split()[0], str(license)[:15])

# an OrderedDict hashes a key once for each operation


class Counted:
    calls = 0

    def __hash__(self):
        Counted.calls += 1
        return 7


from collections import OrderedDict

od, k = OrderedDict(), Counted()
for what, op in (("set", lambda: od.__setitem__(k, 1)), ("set again", lambda: od.__setitem__(k, 2)), ("get", lambda: od[k]), ("del", lambda: od.__delitem__(k))):
    Counted.calls = 0
    op()
    print("OrderedDict", what, "hash calls:", Counted.calls)
