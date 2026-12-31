from stats import mean, double, pairs
from rules import longest
print(mean([1.5, 2, 3]), double([1, 2, 3]), pairs(["a", "bb"]), longest([3, 9, 4]))
for f in (lambda: mean([1, "x"]), lambda: mean([]), lambda: mean(5), lambda: double([1, 2.5])):
    try:
        print(f())
    except Exception as e:
        print(e)
