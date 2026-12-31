from price import total
import sys
print(sys.argv, total(int(sys.argv[1]), int(sys.argv[2])))
for line in sys.stdin:
    count, each = line.split()
    print(total(int(count), int(each)))
