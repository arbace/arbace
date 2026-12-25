; mixed-ordinary-1225: a thread_local a C unit defines, used by C++ through clang's wrapper: `_ZTH`, the initializer C++ would have given it,
; is extern_weak and nothing defines it, so it is null and not called. The native link had named it unresolved (C++'s lowered runtime);
; bin/core-kernel llvm-native runs it, its output (clang 23.1.6's program's)
;   level 3 5
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-musl"

$_ZTW9tls_level = comdat any

@tls_level = dso_local thread_local global i32 3, align 4
@.f = private constant [13 x i8] c"level %d %d\0A\00"

declare i32 @printf(ptr, ...)
declare extern_weak void @_ZTH9tls_level()
declare nonnull ptr @llvm.threadlocal.address.p0(ptr nonnull)

define linkonce_odr hidden noundef ptr @_ZTW9tls_level() comdat {
  %1 = icmp ne ptr @_ZTH9tls_level, null
  br i1 %1, label %2, label %3
2:
  call void @_ZTH9tls_level()
  br label %3
3:
  %4 = call align 4 ptr @llvm.threadlocal.address.p0(ptr align 4 @tls_level)
  ret ptr %4
}

define dso_local noundef i32 @main() {
  %p = call noundef ptr @_ZTW9tls_level()
  %a = load i32, ptr %p, align 4
  %b = add nsw i32 %a, 2
  store i32 %b, ptr %p, align 4
  %q = call noundef ptr @_ZTW9tls_level()
  %c = load i32, ptr %q, align 4
  %r = call i32 (ptr, ...) @printf(ptr noundef @.f, i32 noundef %a, i32 noundef %c)
  ret i32 0
}
