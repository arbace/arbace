; llvm-left-1223: 39 static objects with destructors, more than the 32 handlers of musl's first atexit block (the 33rd called __libc_calloc, which ci's musl
; did not define: status 139 on every road), and an exception, so that the runtime is linked. Lines worked out from the source and the
; order of destruction, the reverse of construction. IR by clang++ 23.1.5 -std=c++20 -O0 -S -emit-llvm.
;   main
;   -31
;   -21
;   -11
;   -1
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.S = type { i32 }

$_ZN1SC2Ev = comdat any

$_ZN1SD2Ev = comdat any

$__clang_call_terminate = comdat any

$_ZZN1SC1EvE1c = comdat any

@a = dso_local global [3 x %struct.S] zeroinitializer, align 4
@__dso_handle = external hidden global i8
@s1 = dso_local global %struct.S zeroinitializer, align 4
@s2 = dso_local global %struct.S zeroinitializer, align 4
@s3 = dso_local global %struct.S zeroinitializer, align 4
@s4 = dso_local global %struct.S zeroinitializer, align 4
@s5 = dso_local global %struct.S zeroinitializer, align 4
@s6 = dso_local global %struct.S zeroinitializer, align 4
@s7 = dso_local global %struct.S zeroinitializer, align 4
@s8 = dso_local global %struct.S zeroinitializer, align 4
@s9 = dso_local global %struct.S zeroinitializer, align 4
@s10 = dso_local global %struct.S zeroinitializer, align 4
@s11 = dso_local global %struct.S zeroinitializer, align 4
@s12 = dso_local global %struct.S zeroinitializer, align 4
@s13 = dso_local global %struct.S zeroinitializer, align 4
@s14 = dso_local global %struct.S zeroinitializer, align 4
@s15 = dso_local global %struct.S zeroinitializer, align 4
@s16 = dso_local global %struct.S zeroinitializer, align 4
@s17 = dso_local global %struct.S zeroinitializer, align 4
@s18 = dso_local global %struct.S zeroinitializer, align 4
@s19 = dso_local global %struct.S zeroinitializer, align 4
@s20 = dso_local global %struct.S zeroinitializer, align 4
@s21 = dso_local global %struct.S zeroinitializer, align 4
@s22 = dso_local global %struct.S zeroinitializer, align 4
@s23 = dso_local global %struct.S zeroinitializer, align 4
@s24 = dso_local global %struct.S zeroinitializer, align 4
@s25 = dso_local global %struct.S zeroinitializer, align 4
@s26 = dso_local global %struct.S zeroinitializer, align 4
@s27 = dso_local global %struct.S zeroinitializer, align 4
@s28 = dso_local global %struct.S zeroinitializer, align 4
@s29 = dso_local global %struct.S zeroinitializer, align 4
@s30 = dso_local global %struct.S zeroinitializer, align 4
@s31 = dso_local global %struct.S zeroinitializer, align 4
@s32 = dso_local global %struct.S zeroinitializer, align 4
@s33 = dso_local global %struct.S zeroinitializer, align 4
@s34 = dso_local global %struct.S zeroinitializer, align 4
@s35 = dso_local global %struct.S zeroinitializer, align 4
@s36 = dso_local global %struct.S zeroinitializer, align 4
@_ZTIi = external constant ptr
@.str = private unnamed_addr constant [5 x i8] c"main\00", align 1
@_ZZN1SC1EvE1c = linkonce_odr dso_local global i32 0, comdat, align 4
@.str.37 = private unnamed_addr constant [5 x i8] c"-%d\0A\00", align 1
@llvm.global_ctors = appending global [1 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @_GLOBAL__sub_I_many2.cpp, ptr null }]

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init() #0 section ".text.startup" personality ptr @__gxx_personality_v0 {
  %1 = alloca ptr, align 8
  %2 = alloca i32, align 4
  br label %3

3:                                                ; preds = %5, %0
  %4 = phi ptr [ @a, %0 ], [ %6, %5 ]
  invoke void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) %4)
          to label %5 unwind label %10

5:                                                ; preds = %3
  %6 = getelementptr inbounds %struct.S, ptr %4, i64 1
  %7 = icmp eq ptr %6, getelementptr inbounds nuw (i8, ptr @a, i64 12)
  br i1 %7, label %8, label %3

8:                                                ; preds = %5
  %9 = call i32 @__cxa_atexit(ptr @__cxx_global_array_dtor, ptr null, ptr @__dso_handle) #2
  ret void

10:                                               ; preds = %3
  %11 = landingpad { ptr, i32 }
          cleanup
  %12 = extractvalue { ptr, i32 } %11, 0
  store ptr %12, ptr %1, align 8
  %13 = extractvalue { ptr, i32 } %11, 1
  store i32 %13, ptr %2, align 4
  %14 = icmp eq ptr @a, %4
  br i1 %14, label %19, label %15

15:                                               ; preds = %15, %10
  %16 = phi ptr [ %4, %10 ], [ %17, %15 ]
  %17 = getelementptr inbounds %struct.S, ptr %16, i64 -1
  call void @_ZN1SD2Ev(ptr noundef nonnull align 4 dead_on_return(4) dereferenceable(4) %17) #2
  %18 = icmp eq ptr %17, @a
  br i1 %18, label %19, label %15

19:                                               ; preds = %15, %10
  br label %20

20:                                               ; preds = %19
  %21 = load ptr, ptr %1, align 8
  %22 = load i32, ptr %2, align 4
  %23 = insertvalue { ptr, i32 } poison, ptr %21, 0
  %24 = insertvalue { ptr, i32 } %23, i32 %22, 1
  resume { ptr, i32 } %24
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) %0) unnamed_addr #1 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = load i32, ptr @_ZZN1SC1EvE1c, align 4
  %5 = add nsw i32 %4, 1
  store i32 %5, ptr @_ZZN1SC1EvE1c, align 4
  %6 = getelementptr inbounds nuw %struct.S, ptr %3, i32 0, i32 0
  store i32 %5, ptr %6, align 4
  ret void
}

declare i32 @__gxx_personality_v0(...)

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1SD2Ev(ptr noundef nonnull align 4 dead_on_return(4) dereferenceable(4) %0) unnamed_addr #1 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %struct.S, ptr %3, i32 0, i32 0
  %5 = load i32, ptr %4, align 4
  %6 = srem i32 %5, 10
  %7 = icmp eq i32 %6, 1
  br i1 %7, label %8, label %13

8:                                                ; preds = %1
  %9 = getelementptr inbounds nuw %struct.S, ptr %3, i32 0, i32 0
  %10 = load i32, ptr %9, align 4
  %11 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.37, i32 noundef %10)
          to label %12 unwind label %14

12:                                               ; preds = %8
  br label %13

13:                                               ; preds = %12, %1
  ret void

14:                                               ; preds = %8
  %15 = landingpad { ptr, i32 }
          catch ptr null
  %16 = extractvalue { ptr, i32 } %15, 0
  call void @__clang_call_terminate(ptr %16) #7
  unreachable
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_array_dtor(ptr noundef %0) #0 section ".text.startup" {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  br label %3

3:                                                ; preds = %3, %1
  %4 = phi ptr [ getelementptr inbounds nuw (i8, ptr @a, i64 12), %1 ], [ %5, %3 ]
  %5 = getelementptr inbounds %struct.S, ptr %4, i64 -1
  call void @_ZN1SD2Ev(ptr noundef nonnull align 4 dead_on_return(4) dereferenceable(4) %5) #2
  %6 = icmp eq ptr %5, @a
  br i1 %6, label %7, label %3

7:                                                ; preds = %3
  ret void
}

; Function Attrs: nounwind
declare i32 @__cxa_atexit(ptr, ptr, ptr) #2

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.1() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s1)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s1, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.2() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s2)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s2, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.3() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s3)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s3, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.4() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s4)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s4, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.5() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s5)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s5, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.6() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s6)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s6, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.7() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s7)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s7, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.8() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s8)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s8, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.9() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s9)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s9, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.10() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s10)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s10, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.11() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s11)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s11, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.12() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s12)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s12, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.13() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s13)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s13, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.14() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s14)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s14, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.15() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s15)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s15, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.16() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s16)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s16, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.17() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s17)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s17, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.18() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s18)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s18, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.19() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s19)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s19, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.20() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s20)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s20, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.21() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s21)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s21, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.22() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s22)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s22, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.23() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s23)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s23, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.24() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s24)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s24, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.25() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s25)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s25, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.26() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s26)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s26, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.27() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s27)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s27, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.28() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s28)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s28, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.29() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s29)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s29, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.30() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s30)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s30, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.31() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s31)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s31, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.32() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s32)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s32, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.33() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s33)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s33, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.34() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s34)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s34, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.35() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s35)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s35, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: noinline sspstrong uwtable
define internal void @__cxx_global_var_init.36() #0 section ".text.startup" {
  call void @_ZN1SC2Ev(ptr noundef nonnull align 4 dereferenceable(4) @s36)
  %1 = call i32 @__cxa_atexit(ptr @_ZN1SD2Ev, ptr @s36, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: mustprogress noinline norecurse optnone sspstrong uwtable
define dso_local noundef i32 @main() #3 personality ptr @__gxx_personality_v0 {
  %1 = alloca ptr, align 8
  %2 = alloca i32, align 4
  %3 = alloca i32, align 4
  %4 = call ptr @__cxa_allocate_exception(i64 4) #2
  store i32 1, ptr %4, align 16
  invoke void @__cxa_throw(ptr %4, ptr @_ZTIi, ptr null) #8
          to label %29 unwind label %5

5:                                                ; preds = %0
  %6 = landingpad { ptr, i32 }
          catch ptr @_ZTIi
  %7 = extractvalue { ptr, i32 } %6, 0
  store ptr %7, ptr %1, align 8
  %8 = extractvalue { ptr, i32 } %6, 1
  store i32 %8, ptr %2, align 4
  br label %9

9:                                                ; preds = %5
  %10 = load i32, ptr %2, align 4
  %11 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #2
  %12 = icmp eq i32 %10, %11
  br i1 %12, label %13, label %24

13:                                               ; preds = %9
  %14 = load ptr, ptr %1, align 8
  %15 = call ptr @__cxa_begin_catch(ptr %14) #2
  %16 = load i32, ptr %15, align 4
  store i32 %16, ptr %3, align 4
  %17 = invoke i32 @puts(ptr noundef @.str)
          to label %18 unwind label %20

18:                                               ; preds = %13
  call void @__cxa_end_catch() #2
  br label %19

19:                                               ; preds = %18
  ret i32 0

20:                                               ; preds = %13
  %21 = landingpad { ptr, i32 }
          cleanup
  %22 = extractvalue { ptr, i32 } %21, 0
  store ptr %22, ptr %1, align 8
  %23 = extractvalue { ptr, i32 } %21, 1
  store i32 %23, ptr %2, align 4
  call void @__cxa_end_catch() #2
  br label %24

24:                                               ; preds = %20, %9
  %25 = load ptr, ptr %1, align 8
  %26 = load i32, ptr %2, align 4
  %27 = insertvalue { ptr, i32 } poison, ptr %25, 0
  %28 = insertvalue { ptr, i32 } %27, i32 %26, 1
  resume { ptr, i32 } %28

29:                                               ; preds = %0
  unreachable
}

declare ptr @__cxa_allocate_exception(i64)

declare void @__cxa_throw(ptr, ptr, ptr)

; Function Attrs: nounwind memory(none)
declare i32 @llvm.eh.typeid.for.p0(ptr) #4

declare ptr @__cxa_begin_catch(ptr)

declare i32 @puts(ptr noundef) #5

declare void @__cxa_end_catch()

declare i32 @printf(ptr noundef, ...) #5

; Function Attrs: noinline noreturn nounwind sspstrong uwtable
define linkonce_odr hidden void @__clang_call_terminate(ptr noundef %0) #6 comdat {
  %2 = call ptr @__cxa_begin_catch(ptr %0) #2
  call void @_ZSt9terminatev() #7
  unreachable
}

declare void @_ZSt9terminatev()

; Function Attrs: noinline sspstrong uwtable
define internal void @_GLOBAL__sub_I_many2.cpp() #0 section ".text.startup" {
  call void @__cxx_global_var_init()
  call void @__cxx_global_var_init.1()
  call void @__cxx_global_var_init.2()
  call void @__cxx_global_var_init.3()
  call void @__cxx_global_var_init.4()
  call void @__cxx_global_var_init.5()
  call void @__cxx_global_var_init.6()
  call void @__cxx_global_var_init.7()
  call void @__cxx_global_var_init.8()
  call void @__cxx_global_var_init.9()
  call void @__cxx_global_var_init.10()
  call void @__cxx_global_var_init.11()
  call void @__cxx_global_var_init.12()
  call void @__cxx_global_var_init.13()
  call void @__cxx_global_var_init.14()
  call void @__cxx_global_var_init.15()
  call void @__cxx_global_var_init.16()
  call void @__cxx_global_var_init.17()
  call void @__cxx_global_var_init.18()
  call void @__cxx_global_var_init.19()
  call void @__cxx_global_var_init.20()
  call void @__cxx_global_var_init.21()
  call void @__cxx_global_var_init.22()
  call void @__cxx_global_var_init.23()
  call void @__cxx_global_var_init.24()
  call void @__cxx_global_var_init.25()
  call void @__cxx_global_var_init.26()
  call void @__cxx_global_var_init.27()
  call void @__cxx_global_var_init.28()
  call void @__cxx_global_var_init.29()
  call void @__cxx_global_var_init.30()
  call void @__cxx_global_var_init.31()
  call void @__cxx_global_var_init.32()
  call void @__cxx_global_var_init.33()
  call void @__cxx_global_var_init.34()
  call void @__cxx_global_var_init.35()
  call void @__cxx_global_var_init.36()
  ret void
}

attributes #0 = { noinline sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { mustprogress noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { nounwind }
attributes #3 = { mustprogress noinline norecurse optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { nounwind memory(none) }
attributes #5 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { noinline noreturn nounwind sspstrong uwtable "frame-pointer"="all" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { noreturn nounwind }
attributes #8 = { noreturn }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 4, !"probe-stack", !"inline-asm"}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"Alpine clang version 23.1.5"}
