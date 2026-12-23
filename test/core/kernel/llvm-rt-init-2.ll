; the second module of llvm-rt-init.ll
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.L = type { ptr }

$inl = comdat any

$_ZN1LC2EPKc = comdat any

$_ZN1LD2Ev = comdat any

$_Z3odrv = comdat any

$__clang_call_terminate = comdat any

$_ZTW3tlx = comdat any

@inl = linkonce_odr dso_local global %struct.L zeroinitializer, comdat, align 8
@_ZGV3inl = linkonce_odr dso_local global i64 0, comdat($inl), align 8
@.str = private unnamed_addr constant [11 x i8] c"inline-var\00", align 1
@__dso_handle = external hidden global i8
@g2 = dso_local global %struct.L zeroinitializer, align 8
@.str.2 = private unnamed_addr constant [5 x i8] c"b-g2\00", align 1
@p25 = dso_local global %struct.L zeroinitializer, align 8
@.str.4 = private unnamed_addr constant [7 x i8] c"b-p250\00", align 1
@tlx = dso_local thread_local global %struct.L zeroinitializer, align 8
@.str.6 = private unnamed_addr constant [5 x i8] c"tl-x\00", align 1
@.str.7 = private unnamed_addr constant [9 x i8] c"ctor %s\0A\00", align 1
@.str.8 = private unnamed_addr constant [9 x i8] c"dtor %s\0A\00", align 1
@__tls_guard = internal thread_local global i8 0, align 1
@llvm.global_ctors = appending global [3 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @__cxx_global_var_init, ptr @inl }, { i32, ptr, ptr } { i32 250, ptr @_GLOBAL__I_000250, ptr null }, { i32, ptr, ptr } { i32 65535, ptr @_GLOBAL__sub_I_init_b.cpp, ptr null }]
@llvm.used = appending global [1 x ptr] [ptr @inl], section "llvm.metadata"

@_ZTH3tlx = dso_local alias void (), ptr @__tls_init

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init() #0 section ".text.startup" comdat($inl) personality ptr @__gxx_personality_v0 {
  %1 = alloca ptr, align 8
  %2 = alloca i32, align 4
  %3 = load atomic i8, ptr @_ZGV3inl acquire, align 8
  %4 = icmp eq i8 %3, 0
  br i1 %4, label %5, label %11

5:                                                ; preds = %0
  %6 = call i32 @__cxa_guard_acquire(ptr @_ZGV3inl) #1
  %7 = icmp ne i32 %6, 0
  br i1 %7, label %8, label %11

8:                                                ; preds = %5
  invoke void @_ZN1LC2EPKc(ptr noundef nonnull align 8 dereferenceable(8) @inl, ptr noundef @.str)
          to label %9 unwind label %12

9:                                                ; preds = %8
  %10 = call i32 @__cxa_atexit(ptr @_ZN1LD2Ev, ptr @inl, ptr @__dso_handle) #1
  call void @__cxa_guard_release(ptr @_ZGV3inl) #1
  br label %11

11:                                               ; preds = %9, %5, %0
  ret void

12:                                               ; preds = %8
  %13 = landingpad { ptr, i32 }
          cleanup
  %14 = extractvalue { ptr, i32 } %13, 0
  store ptr %14, ptr %1, align 8
  %15 = extractvalue { ptr, i32 } %13, 1
  store i32 %15, ptr %2, align 4
  call void @__cxa_guard_abort(ptr @_ZGV3inl) #1
  br label %16

16:                                               ; preds = %12
  %17 = load ptr, ptr %1, align 8
  %18 = load i32, ptr %2, align 4
  %19 = insertvalue { ptr, i32 } poison, ptr %17, 0
  %20 = insertvalue { ptr, i32 } %19, i32 %18, 1
  resume { ptr, i32 } %20
}

; Function Attrs: nounwind
declare i32 @__cxa_guard_acquire(ptr) #1

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1LC2EPKc(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #2 comdat align 2 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %5 = load ptr, ptr %3, align 8
  %6 = getelementptr inbounds nuw %struct.L, ptr %5, i32 0, i32 0
  %7 = load ptr, ptr %4, align 8
  store ptr %7, ptr %6, align 8
  %8 = load ptr, ptr %4, align 8
  %9 = call i32 (ptr, ...) @printf(ptr noundef @.str.7, ptr noundef %8)
  ret void
}

declare i32 @__gxx_personality_v0(...)

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1LD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #3 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %struct.L, ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.8, ptr noundef %5)
          to label %7 unwind label %8

7:                                                ; preds = %1
  ret void

8:                                                ; preds = %1
  %9 = landingpad { ptr, i32 }
          catch ptr null
  %10 = extractvalue { ptr, i32 } %9, 0
  call void @__clang_call_terminate(ptr %10) #8
  unreachable
}

; Function Attrs: nounwind
declare i32 @__cxa_atexit(ptr, ptr, ptr) #1

; Function Attrs: nounwind
declare void @__cxa_guard_abort(ptr) #1

; Function Attrs: nounwind
declare void @__cxa_guard_release(ptr) #1

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.1() #0 section ".text.startup" {
  call void @_ZN1LC2EPKc(ptr noundef nonnull align 8 dereferenceable(8) @g2, ptr noundef @.str.2)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1LD2Ev, ptr @g2, ptr @__dso_handle) #1
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.3() #0 section ".text.startup" {
  call void @_ZN1LC2EPKc(ptr noundef nonnull align 8 dereferenceable(8) @p25, ptr noundef @.str.4)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1LD2Ev, ptr @p25, ptr @__dso_handle) #1
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.5() #0 section ".text.startup" {
  call void @_ZN1LC2EPKc(ptr noundef nonnull align 8 dereferenceable(8) @tlx, ptr noundef @.str.6)
  %1 = call i32 @__cxa_thread_atexit(ptr @_ZN1LD2Ev, ptr @tlx, ptr @__dso_handle) #1
  ret void
}

; Function Attrs: nounwind
declare i32 @__cxa_thread_atexit(ptr, ptr, ptr) #1

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define dso_local noundef i32 @_Z10strongoverv() #3 {
  ret i32 20
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define weak dso_local noundef i32 @_Z3selv() #2 {
  ret i32 21
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define dso_local i32 @linkw(i32 noundef %0) #3 {
  %2 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  %3 = load i32, ptr %2, align 4
  %4 = mul nsw i32 %3, 2
  ret i32 %4
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define dso_local noundef i32 @_Z4odrbv() #2 {
  %1 = call noundef i32 @_Z3odrv()
  ret i32 %1
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local noundef i32 @_Z3odrv() #3 comdat {
  ret i32 2
}

declare i32 @printf(ptr noundef, ...) #4

; Function Attrs: noinline noreturn nounwind sspstrong uwtable
define linkonce_odr hidden void @__clang_call_terminate(ptr noundef %0) #5 comdat {
  %2 = call ptr @__cxa_begin_catch(ptr %0) #1
  call void @_ZSt9terminatev() #8
  unreachable
}

declare ptr @__cxa_begin_catch(ptr)

declare void @_ZSt9terminatev()

; Function Attrs: noinline sspstrong uwtable
define internal void @_GLOBAL__I_000250() #0 section ".text.startup" {
  call void @__cxx_global_var_init.3()
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @_GLOBAL__sub_I_init_b.cpp() #0 section ".text.startup" {
  call void @__cxx_global_var_init.1()
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__tls_init() #0 {
  %1 = load i8, ptr @__tls_guard, align 1
  %2 = icmp eq i8 %1, 0
  br i1 %2, label %3, label %4, !prof !6

3:                                                ; preds = %0
  store i8 1, ptr @__tls_guard, align 1
  call void @__cxx_global_var_init.5()
  br label %4

4:                                                ; preds = %3, %0
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define weak_odr hidden noundef ptr @_ZTW3tlx() #6 comdat {
  call void @_ZTH3tlx()
  %1 = call align 8 ptr @llvm.threadlocal.address.p0(ptr align 8 @tlx)
  ret ptr %1
}

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare nonnull ptr @llvm.threadlocal.address.p0(ptr nonnull) #7

attributes #0 = { noinline sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nounwind }
attributes #2 = { mustprogress noinline optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { mustprogress noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { noinline noreturn nounwind sspstrong uwtable "frame-pointer"="all" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { noinline sspstrong uwtable "frame-pointer"="all" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #8 = { noreturn nounwind }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 4, !"probe-stack", !"inline-asm"}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"Alpine clang version 23.1.5"}
!6 = !{!"branch_weights", i32 1, i32 1023}
