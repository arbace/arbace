import sys, lib
print(lib.div_(6, 2))
lib.quit_if(0)
print("before")
if len(sys.argv) > 1 and sys.argv[1] == "crash":
    lib.crash()
if len(sys.argv) > 1 and sys.argv[1] == "zero":
    lib.div_(1, 0)
lib.quit_if(1)
print("not reached")
