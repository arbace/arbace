"""pydt-1230: datetime's subclasses, made by the C module's call_subclass_fold: its further arguments go through a va_list to
Py_VaBuildValue, which read x86-64's va_list as the address of the first argument: SystemError, or numbers of the structure's."""
import datetime as d


class DT(d.datetime):
    def __new__(cls, *args, **kwargs):
        print("  new", args, kwargs)
        return super().__new__(cls, *args, **kwargs)


class T(d.time):
    def __new__(cls, *args, **kwargs):
        print("  new", args, kwargs)
        return super().__new__(cls, *args, **kwargs)


class D(d.date):
    def __new__(cls, *args, **kwargs):
        print("  new", args, kwargs)
        return super().__new__(cls, *args, **kwargs)


def show(name, f):
    print(name)
    try:
        r = f()
        print("  ", type(r).__name__, r, getattr(r, "fold", None), getattr(r, "tzinfo", None))
    except Exception as e:
        print("  ", type(e).__name__, e)


east = d.timezone(d.timedelta(hours=5, minutes=30), "EAST")
a = DT(2024, 2, 29, 13, 14, 15, 161718)
b = DT(2024, 10, 27, 1, 2, 3, 4, tzinfo=east, fold=1)

# seven ints and an object
show("replace", lambda: a.replace(year=2028))
show("add", lambda: a + d.timedelta(days=1, microseconds=1))
show("sub", lambda: b - d.timedelta(hours=2))
show("combine", lambda: DT.combine(d.date(2001, 2, 3), d.time(4, 5, 6, 7), east))
show("fromisoformat", lambda: DT.fromisoformat("2011-11-04T00:05:23.000283+05:30"))
show("strptime", lambda: DT.strptime("2012-03-04 05:06:07", "%Y-%m-%d %H:%M:%S"))
show("fromtimestamp", lambda: DT.fromtimestamp(86399.5, east))
show("fromordinal", lambda: DT.fromordinal(735000))
# with the fold: the arguments are a tuple, the fold a keyword
show("replace, fold", lambda: b.replace(minute=59))
show("replace, no tzinfo", lambda: b.replace(tzinfo=None))
# four ints and an object
show("time.replace", lambda: T(1, 2, 3, 4, east).replace(hour=23))
show("time.replace, fold", lambda: T(1, 2, 3, 4, fold=1).replace(second=59))
show("time.fromisoformat", lambda: T.fromisoformat("04:23:01.000384+05:30"))
# three ints
show("date.replace", lambda: D(2020, 1, 2).replace(month=12))
show("date.fromisocalendar", lambda: D.fromisocalendar(2021, 1, 1))
