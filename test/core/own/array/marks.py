from marks import sum, sort, halve
xs = [30, 10, 20]
print(sum(xs, 3), sum((1, 2), 2), sum([], 0))
sort(xs, len(xs)); print(xs)
fs = [1, 2.5]
halve(fs, 2); print(fs)
for bad in [lambda: sum([1, "two"], 2), lambda: sort([1, 2 ** 40], 2), lambda: sort((2, 1), 2), lambda: sum(7, 1)]:
    try: bad()
    except Exception as e: print(e)
sum(xs, 4)
