; hex integer literals as switch cases
@fmt = private constant [6 x i8] c"%llx\0A\00"
@x = global [4 x i8] [i8 -1, i8 -2, i8 127, i8 0]
declare i32 @printf(ptr, ...)
define i32 @main() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %n, %next ]
  %p = getelementptr [4 x i8], ptr @x, i64 0, i64 %i
  %v = load volatile i8, ptr %p
  switch i8 %v, label %d [ i8 s0x7F, label %a
                           i8 u0x1FE, label %b
                           i8 u0x7F, label %c ]
a:
  br label %next
b:
  br label %next
c:
  br label %next
d:
  br label %next
next:
  %r = phi i64 [ 1, %a ], [ 2, %b ], [ 3, %c ], [ 0, %d ]
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %r)
  %n = add i64 %i, 1
  %done = icmp eq i64 %n, 4
  br i1 %done, label %out, label %loop
out:
  ret i32 0
}
