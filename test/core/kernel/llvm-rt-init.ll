; native-runtime-1222 (doc/core/BACKEND-PILOT.md §34; the review's init_a.cpp, init_b.cpp): two C++ modules (llvm-rt-init-2.ll the second), their static objects at
; their priorities, constructor and destructor functions, inline and template statics, thread_local objects in three threads, handlers of atexit, a static made by a
; destructor. Lines and status of clang 23.1.5's program (g++'s order the inline and template statics by its own comdat rule). IR by clang++ 23.1.5 -std=c++20 -O1 -S -emit-llvm.
;=  3
;   a constructor150
;   ctor a-p200
;   ctor b-p250
;   ctor a-p300
;   ctor inline-var
;   ctor tmpl-static
;   a constructor
;   ctor a-g1
;   ctor b-g2
;   main
;   ctor fn-static
;   hi fn-static
;   strongover 20 sel 11 linkw 6 odr 1 1 cnt 5
;   ctor tl-a
;   hi tl-a
;   hi tmpl-static
;   ctor tl-a
;   hi tl-a
;   ctor tl-in
;   ctor tl-x
;   hi tl-x
;   thread end
;   dtor tl-x
;   dtor tl-in
;   dtor tl-a
;   no tl used
;   ctor tl-x
;   hi tl-x
;   main end
;   dtor tl-x
;   dtor tl-a
;   atexit2
;   dtor fn-static
;   atexit1
;   dtor b-g2
;   R at exit
;   ctor late-static
;   atexit from dtor
;   dtor late-static
;   dtor a-g1
;   dtor tmpl-static
;   dtor inline-var
;   dtor a-p300
;   dtor b-p250
;   dtor a-p200
;   a destructor
;   a destructor400
;   a destructor150
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.L = type { ptr }
%struct.R = type { i8 }
%"class.std::unique_ptr" = type { %"struct.std::__uniq_ptr_data" }
%"struct.std::__uniq_ptr_data" = type { %"class.std::__uniq_ptr_impl" }
%"class.std::__uniq_ptr_impl" = type { %"class.std::tuple" }
%"class.std::tuple" = type { %"struct.std::_Tuple_impl" }
%"struct.std::_Tuple_impl" = type { %"struct.std::_Head_base.9" }
%"struct.std::_Head_base.9" = type { ptr }
%"class.std::thread" = type { %"class.std::thread::id" }
%"class.std::thread::id" = type { i64 }

$inl = comdat any

$_ZN1LD2Ev = comdat any

$_Z3odrv = comdat any

$_ZN1RD2Ev = comdat any

$_ZTW3tla = comdat any

$_ZN2TSIiE1sE = comdat any

$__clang_call_terminate = comdat any

$_ZZN1RD1EvENUlvE_8__invokeEv = comdat any

$_ZNSt6thread24_M_thread_deps_never_runEv = comdat any

$_ZZN1RD1EvE4late = comdat any

$_ZGVZN1RD1EvE4late = comdat any

$_ZZ2fsvE1l = comdat any

$_ZGVZ2fsvE1l = comdat any

@inl = linkonce_odr dso_local global %struct.L zeroinitializer, comdat, align 8
@_ZGV3inl = linkonce_odr dso_local global i64 0, comdat($inl), align 8
@.str = private unnamed_addr constant [11 x i8] c"inline-var\00", align 1
@__dso_handle = external hidden global i8
@g1 = dso_local global %struct.L zeroinitializer, align 8
@.str.2 = private unnamed_addr constant [5 x i8] c"a-g1\00", align 1
@p3 = dso_local global %struct.L zeroinitializer, align 8
@.str.4 = private unnamed_addr constant [7 x i8] c"a-p300\00", align 1
@p2 = dso_local global %struct.L zeroinitializer, align 8
@.str.6 = private unnamed_addr constant [7 x i8] c"a-p200\00", align 1
@.str.7 = private unnamed_addr constant [14 x i8] c"a constructor\00", align 1
@.str.8 = private unnamed_addr constant [17 x i8] c"a constructor150\00", align 1
@.str.9 = private unnamed_addr constant [13 x i8] c"a destructor\00", align 1
@.str.10 = private unnamed_addr constant [16 x i8] c"a destructor150\00", align 1
@.str.11 = private unnamed_addr constant [16 x i8] c"a destructor400\00", align 1
@tla = dso_local thread_local global %struct.L zeroinitializer, align 8
@.str.13 = private unnamed_addr constant [5 x i8] c"tl-a\00", align 1
@cnt = dso_local local_unnamed_addr global i32 5, align 4
@r = dso_local global %struct.R zeroinitializer, align 1
@.str.15 = private unnamed_addr constant [5 x i8] c"main\00", align 1
@.str.16 = private unnamed_addr constant [48 x i8] c"strongover %d sel %d linkw %d odr %d %d cnt %d\0A\00", align 1
@_ZN2TSIiE1sE = linkonce_odr dso_local global %struct.L zeroinitializer, comdat, align 8
@tlx = external thread_local local_unnamed_addr global %struct.L, align 8
@.str.17 = private unnamed_addr constant [9 x i8] c"main end\00", align 1
@_ZGVN2TSIiE1sE = linkonce_odr dso_local local_unnamed_addr global i64 0, comdat($_ZN2TSIiE1sE), align 8
@.str.19 = private unnamed_addr constant [12 x i8] c"tmpl-static\00", align 1
@.str.20 = private unnamed_addr constant [9 x i8] c"ctor %s\0A\00", align 1
@.str.21 = private unnamed_addr constant [9 x i8] c"dtor %s\0A\00", align 1
@.str.22 = private unnamed_addr constant [10 x i8] c"R at exit\00", align 1
@_ZZN1RD1EvE4late = linkonce_odr dso_local global %struct.L zeroinitializer, comdat, align 8
@_ZGVZN1RD1EvE4late = linkonce_odr dso_local global i64 0, comdat, align 8
@.str.23 = private unnamed_addr constant [12 x i8] c"late-static\00", align 1
@.str.24 = private unnamed_addr constant [17 x i8] c"atexit from dtor\00", align 1
@.str.25 = private unnamed_addr constant [8 x i8] c"atexit1\00", align 1
@_ZZ2fsvE1l = linkonce_odr dso_local global %struct.L zeroinitializer, comdat, align 8
@_ZGVZ2fsvE1l = linkonce_odr dso_local global i64 0, comdat, align 8
@.str.26 = private unnamed_addr constant [10 x i8] c"fn-static\00", align 1
@.str.27 = private unnamed_addr constant [7 x i8] c"hi %s\0A\00", align 1
@.str.28 = private unnamed_addr constant [8 x i8] c"atexit2\00", align 1
@"_ZTVNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEEE" = internal constant { [5 x ptr] } { [5 x ptr] [ptr null, ptr @"_ZTINSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEEE", ptr @_ZNSt6thread6_StateD2Ev, ptr @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEED0Ev", ptr @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEE6_M_runEv"] }, align 8
@"_ZTINSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEEE" = internal constant { ptr, ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv120__si_class_type_infoE, i64 2), ptr @"_ZTSNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEEE", ptr @_ZTINSt6thread6_StateE }, align 8
@_ZTVN10__cxxabiv120__si_class_type_infoE = external global [0 x ptr]
@"_ZTSNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEEE" = internal constant [65 x i8] c"NSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEEE\00", align 1
@_ZTINSt6thread6_StateE = external constant ptr
@"_ZZZ4mainENK3$_2clEvE2in" = internal thread_local global %struct.L zeroinitializer, align 8
@"_ZGVZZ4mainENK3$_2clEvE2in" = internal thread_local unnamed_addr global i1 false, align 1
@.str.29 = private unnamed_addr constant [6 x i8] c"tl-in\00", align 1
@.str.30 = private unnamed_addr constant [11 x i8] c"thread end\00", align 1
@"_ZTVNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEEE" = internal constant { [5 x ptr] } { [5 x ptr] [ptr null, ptr @"_ZTINSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEEE", ptr @_ZNSt6thread6_StateD2Ev, ptr @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEED0Ev", ptr @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEE6_M_runEv"] }, align 8
@"_ZTINSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEEE" = internal constant { ptr, ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv120__si_class_type_infoE, i64 2), ptr @"_ZTSNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEEE", ptr @_ZTINSt6thread6_StateE }, align 8
@"_ZTSNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEEE" = internal constant [65 x i8] c"NSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEEE\00", align 1
@.str.31 = private unnamed_addr constant [11 x i8] c"no tl used\00", align 1
@__tls_guard = internal thread_local global i8 0, align 1
@llvm.global_ctors = appending global [7 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @__cxx_global_var_init, ptr @inl }, { i32, ptr, ptr } { i32 65535, ptr @__cxx_global_var_init.18, ptr @_ZN2TSIiE1sE }, { i32, ptr, ptr } { i32 65535, ptr @_Z2c0v, ptr null }, { i32, ptr, ptr } { i32 150, ptr @_Z2c1v, ptr null }, { i32, ptr, ptr } { i32 200, ptr @_GLOBAL__I_000200, ptr null }, { i32, ptr, ptr } { i32 300, ptr @_GLOBAL__I_000300, ptr null }, { i32, ptr, ptr } { i32 65535, ptr @_GLOBAL__sub_I_init_a.cpp, ptr null }]
@llvm.global_dtors = appending global [3 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @_Z2d0v, ptr null }, { i32, ptr, ptr } { i32 150, ptr @_Z2d1v, ptr null }, { i32, ptr, ptr } { i32 400, ptr @_Z2d4v, ptr null }]
@llvm.used = appending global [2 x ptr] [ptr @_ZN2TSIiE1sE, ptr @inl], section "llvm.metadata"

; Function Attrs: nounwind sspstrong uwtable
define internal void @__cxx_global_var_init() #0 section ".text.startup" comdat($inl) personality ptr @__gxx_personality_v0 {
  %1 = load atomic i8, ptr @_ZGV3inl acquire, align 8
  %2 = icmp eq i8 %1, 0
  br i1 %2, label %3, label %9

3:                                                ; preds = %0
  %4 = tail call i32 @__cxa_guard_acquire(ptr nonnull @_ZGV3inl) #5
  %5 = icmp eq i32 %4, 0
  br i1 %5, label %9, label %6

6:                                                ; preds = %3
  store ptr @.str, ptr @inl, align 8, !tbaa !10
  %7 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str)
  %8 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @inl, ptr nonnull @__dso_handle) #5
  tail call void @__cxa_guard_release(ptr nonnull @_ZGV3inl) #5
  br label %9

9:                                                ; preds = %6, %3, %0
  ret void
}

; Function Attrs: nofree nounwind
declare i32 @__cxa_guard_acquire(ptr) local_unnamed_addr #1

declare i32 @__gxx_personality_v0(...)

; Function Attrs: mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZN1LD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #2 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = load ptr, ptr %0, align 8, !tbaa !10
  %3 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef %2)
  ret void
}

; Function Attrs: nofree nounwind
declare i32 @__cxa_atexit(ptr, ptr, ptr) local_unnamed_addr #1

; Function Attrs: nofree nounwind
declare void @__cxa_guard_release(ptr) local_unnamed_addr #1

; Function Attrs: mustprogress nofree nounwind sspstrong uwtable
define dso_local void @_Z2c0v() #3 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.7)
  ret void
}

; Function Attrs: nofree nounwind
declare noundef i32 @puts(ptr noundef readonly captures(none)) local_unnamed_addr #4

; Function Attrs: mustprogress nofree nounwind sspstrong uwtable
define dso_local void @_Z2c1v() #3 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.8)
  ret void
}

; Function Attrs: mustprogress nofree nounwind sspstrong uwtable
define dso_local void @_Z2d0v() #3 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.9)
  ret void
}

; Function Attrs: mustprogress nofree nounwind sspstrong uwtable
define dso_local void @_Z2d1v() #3 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.10)
  ret void
}

; Function Attrs: mustprogress nofree nounwind sspstrong uwtable
define dso_local void @_Z2d4v() #3 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.11)
  ret void
}

; Function Attrs: nounwind sspstrong uwtable
define internal fastcc void @__cxx_global_var_init.12() unnamed_addr #0 section ".text.startup" {
  store ptr @.str.13, ptr @tla, align 8, !tbaa !10
  %1 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.13)
  %2 = tail call i32 @__cxa_thread_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @tla, ptr nonnull @__dso_handle) #5
  ret void
}

; Function Attrs: nounwind
declare i32 @__cxa_thread_atexit(ptr, ptr, ptr) local_unnamed_addr #5

; Function Attrs: mustprogress sspstrong uwtable
define weak dso_local noundef i32 @_Z10strongoverv() local_unnamed_addr #6 {
  ret i32 10
}

; Function Attrs: mustprogress sspstrong uwtable
define weak dso_local noundef i32 @_Z3selv() local_unnamed_addr #6 {
  ret i32 11
}

; Function Attrs: mustprogress sspstrong uwtable
define weak dso_local i32 @linkw(i32 noundef %0) local_unnamed_addr #6 {
  ret i32 %0
}

; Function Attrs: mustprogress nounwind sspstrong uwtable
define dso_local noundef i32 @_Z4odrav() local_unnamed_addr #2 {
  %1 = tail call noundef i32 @_Z3odrv()
  ret i32 %1
}

; Function Attrs: mustprogress noinline nounwind sspstrong uwtable
define linkonce_odr dso_local noundef i32 @_Z3odrv() local_unnamed_addr #7 comdat {
  ret i32 1
}

; Function Attrs: mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZN1RD2Ev(ptr noundef nonnull align 1 dereferenceable(1) %0) unnamed_addr #2 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.22)
  %3 = load atomic i8, ptr @_ZGVZN1RD1EvE4late acquire, align 8
  %4 = icmp eq i8 %3, 0
  br i1 %4, label %5, label %11, !prof !14

5:                                                ; preds = %1
  %6 = tail call i32 @__cxa_guard_acquire(ptr nonnull @_ZGVZN1RD1EvE4late) #5
  %7 = icmp eq i32 %6, 0
  br i1 %7, label %11, label %8

8:                                                ; preds = %5
  store ptr @.str.23, ptr @_ZZN1RD1EvE4late, align 8, !tbaa !10
  %9 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.23)
  %10 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @_ZZN1RD1EvE4late, ptr nonnull @__dso_handle) #5
  tail call void @__cxa_guard_release(ptr nonnull @_ZGVZN1RD1EvE4late) #5
  br label %11

11:                                               ; preds = %8, %5, %1
  %12 = invoke i32 @atexit(ptr noundef nonnull @_ZZN1RD1EvENUlvE_8__invokeEv)
          to label %13 unwind label %14

13:                                               ; preds = %11
  ret void

14:                                               ; preds = %11
  %15 = landingpad { ptr, i32 }
          catch ptr null
  %16 = extractvalue { ptr, i32 } %15, 0
  tail call void @__clang_call_terminate(ptr %16) #23
  unreachable
}

; Function Attrs: norecurse sspstrong uwtable
define dso_local noundef i32 @main() local_unnamed_addr #8 personality ptr @__gxx_personality_v0 {
  %1 = alloca %"class.std::unique_ptr", align 8
  %2 = alloca %"class.std::unique_ptr", align 8
  %3 = alloca %"class.std::thread", align 8
  %4 = alloca %"class.std::thread", align 8
  %5 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.15)
  %6 = tail call i32 @atexit(ptr noundef nonnull @"_ZZ4mainEN3$_08__invokeEv")
  %7 = load atomic i8, ptr @_ZGVZ2fsvE1l acquire, align 8
  %8 = icmp eq i8 %7, 0
  br i1 %8, label %9, label %15, !prof !14

9:                                                ; preds = %0
  %10 = tail call i32 @__cxa_guard_acquire(ptr nonnull @_ZGVZ2fsvE1l) #5
  %11 = icmp eq i32 %10, 0
  br i1 %11, label %15, label %12

12:                                               ; preds = %9
  store ptr @.str.26, ptr @_ZZ2fsvE1l, align 8, !tbaa !10
  %13 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.26)
  %14 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @_ZZ2fsvE1l, ptr nonnull @__dso_handle) #5
  tail call void @__cxa_guard_release(ptr nonnull @_ZGVZ2fsvE1l) #5
  br label %15

15:                                               ; preds = %0, %9, %12
  %16 = load ptr, ptr @_ZZ2fsvE1l, align 8, !tbaa !10
  %17 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.27, ptr noundef %16)
  %18 = tail call i32 @atexit(ptr noundef nonnull @"_ZZ4mainEN3$_18__invokeEv")
  %19 = tail call noundef i32 @_Z10strongoverv()
  %20 = tail call noundef i32 @_Z3selv()
  %21 = tail call i32 @linkw(i32 noundef 3)
  %22 = tail call noundef i32 @_Z3odrv()
  %23 = tail call noundef i32 @_Z4odrbv()
  %24 = load i32, ptr @cnt, align 4, !tbaa !15
  %25 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.16, i32 noundef %19, i32 noundef %20, i32 noundef %21, i32 noundef %22, i32 noundef %23, i32 noundef %24)
  %26 = load i8, ptr @__tls_guard, align 1
  %27 = icmp eq i8 %26, 0
  br i1 %27, label %28, label %30, !prof !16

28:                                               ; preds = %15
  store i8 1, ptr @__tls_guard, align 1
  %29 = tail call ptr @llvm.invariant.start.p0(i64 1, ptr nonnull @__tls_guard)
  tail call fastcc void @__cxx_global_var_init.12()
  br label %30

30:                                               ; preds = %15, %28
  %31 = tail call noundef align 8 ptr @llvm.threadlocal.address.p0(ptr align 8 @tla)
  %32 = load ptr, ptr %31, align 8, !tbaa !10
  %33 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.27, ptr noundef %32)
  %34 = load ptr, ptr @_ZN2TSIiE1sE, align 8, !tbaa !10
  %35 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.27, ptr noundef %34)
  call void @llvm.lifetime.start.p0(ptr nonnull %3) #5
  call void @llvm.lifetime.start.p0(ptr nonnull %2)
  store i64 0, ptr %3, align 8, !tbaa !17
  %36 = tail call noalias noundef nonnull dereferenceable(16) ptr @_Znwm(i64 noundef 16) #24
  store ptr getelementptr inbounds nuw inrange(-16, 24) (i8, ptr @"_ZTVNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEEE", i64 16), ptr %36, align 8, !tbaa !20
  store ptr %36, ptr %2, align 8, !tbaa !22
  invoke void @_ZNSt6thread15_M_start_threadESt10unique_ptrINS_6_StateESt14default_deleteIS1_EEPFvvE(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 8 %2, ptr noundef nonnull @_ZNSt6thread24_M_thread_deps_never_runEv)
          to label %37 unwind label %44

37:                                               ; preds = %30
  %38 = load ptr, ptr %2, align 8, !tbaa !22
  %39 = icmp eq ptr %38, null
  br i1 %39, label %55, label %40

40:                                               ; preds = %37
  %41 = load ptr, ptr %38, align 8, !tbaa !20
  %42 = getelementptr inbounds nuw i8, ptr %41, i64 8
  %43 = load ptr, ptr %42, align 8
  call void %43(ptr noundef nonnull align 8 dereferenceable(8) %38) #5, !inline_history !24
  br label %55

44:                                               ; preds = %30
  %45 = landingpad { ptr, i32 }
          cleanup
  %46 = load ptr, ptr %2, align 8, !tbaa !22
  %47 = icmp eq ptr %46, null
  br i1 %47, label %54, label %48

48:                                               ; preds = %44
  %49 = load ptr, ptr %46, align 8, !tbaa !20
  %50 = getelementptr inbounds nuw i8, ptr %49, i64 8
  %51 = load ptr, ptr %50, align 8
  call void %51(ptr noundef nonnull align 8 dereferenceable(8) %46) #5, !inline_history !24
  br label %54

52:                                               ; preds = %108, %54
  %53 = phi { ptr, i32 } [ %45, %54 ], [ %104, %108 ]
  resume { ptr, i32 } %53

54:                                               ; preds = %48, %44
  store ptr null, ptr %2, align 8, !tbaa !22
  br label %52

55:                                               ; preds = %37, %40
  store ptr null, ptr %2, align 8, !tbaa !22
  call void @llvm.lifetime.end.p0(ptr nonnull %2)
  invoke void @_ZNSt6thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8) %3)
          to label %56 unwind label %92

56:                                               ; preds = %55
  call void @llvm.lifetime.start.p0(ptr nonnull %4) #5
  call void @llvm.lifetime.start.p0(ptr nonnull %1)
  store i64 0, ptr %4, align 8, !tbaa !17
  %57 = invoke noalias noundef nonnull dereferenceable(16) ptr @_Znwm(i64 noundef 16) #24
          to label %58 unwind label %94

58:                                               ; preds = %56
  store ptr getelementptr inbounds nuw inrange(-16, 24) (i8, ptr @"_ZTVNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEEE", i64 16), ptr %57, align 8, !tbaa !20
  store ptr %57, ptr %1, align 8, !tbaa !22
  invoke void @_ZNSt6thread15_M_start_threadESt10unique_ptrINS_6_StateESt14default_deleteIS1_EEPFvvE(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef nonnull align 8 %1, ptr noundef nonnull @_ZNSt6thread24_M_thread_deps_never_runEv)
          to label %59 unwind label %66

59:                                               ; preds = %58
  %60 = load ptr, ptr %1, align 8, !tbaa !22
  %61 = icmp eq ptr %60, null
  br i1 %61, label %75, label %62

62:                                               ; preds = %59
  %63 = load ptr, ptr %60, align 8, !tbaa !20
  %64 = getelementptr inbounds nuw i8, ptr %63, i64 8
  %65 = load ptr, ptr %64, align 8
  call void %65(ptr noundef nonnull align 8 dereferenceable(8) %60) #5, !inline_history !25
  br label %75

66:                                               ; preds = %58
  %67 = landingpad { ptr, i32 }
          cleanup
  %68 = load ptr, ptr %1, align 8, !tbaa !22
  %69 = icmp eq ptr %68, null
  br i1 %69, label %74, label %70

70:                                               ; preds = %66
  %71 = load ptr, ptr %68, align 8, !tbaa !20
  %72 = getelementptr inbounds nuw i8, ptr %71, i64 8
  %73 = load ptr, ptr %72, align 8
  call void %73(ptr noundef nonnull align 8 dereferenceable(8) %68) #5, !inline_history !25
  br label %74

74:                                               ; preds = %70, %66
  store ptr null, ptr %1, align 8, !tbaa !22
  br label %101

75:                                               ; preds = %59, %62
  store ptr null, ptr %1, align 8, !tbaa !22
  call void @llvm.lifetime.end.p0(ptr nonnull %1)
  invoke void @_ZNSt6thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8) %4)
          to label %76 unwind label %96

76:                                               ; preds = %75
  %77 = icmp eq ptr @_ZTH3tlx, null
  br i1 %77, label %79, label %78

78:                                               ; preds = %76
  call void @_ZTH3tlx()
  br label %79

79:                                               ; preds = %76, %78
  %80 = call noundef align 8 ptr @llvm.threadlocal.address.p0(ptr align 8 @tlx)
  %81 = load ptr, ptr %80, align 8, !tbaa !10
  %82 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.27, ptr noundef %81)
  %83 = call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.17)
  %84 = load i64, ptr %4, align 8, !tbaa !26
  %85 = icmp eq i64 %84, 0
  br i1 %85, label %87, label %86

86:                                               ; preds = %79
  call void @_ZSt9terminatev() #25
  unreachable

87:                                               ; preds = %79
  call void @llvm.lifetime.end.p0(ptr nonnull %4) #5
  %88 = load i64, ptr %3, align 8, !tbaa !26
  %89 = icmp eq i64 %88, 0
  br i1 %89, label %91, label %90

90:                                               ; preds = %87
  call void @_ZSt9terminatev() #25
  unreachable

91:                                               ; preds = %87
  call void @llvm.lifetime.end.p0(ptr nonnull %3) #5
  ret i32 3

92:                                               ; preds = %55
  %93 = landingpad { ptr, i32 }
          cleanup
  br label %103

94:                                               ; preds = %56
  %95 = landingpad { ptr, i32 }
          cleanup
  br label %101

96:                                               ; preds = %75
  %97 = landingpad { ptr, i32 }
          cleanup
  %98 = load i64, ptr %4, align 8, !tbaa !26
  %99 = icmp eq i64 %98, 0
  br i1 %99, label %101, label %100

100:                                              ; preds = %96
  call void @_ZSt9terminatev() #25
  unreachable

101:                                              ; preds = %96, %94, %74
  %102 = phi { ptr, i32 } [ %67, %74 ], [ %95, %94 ], [ %97, %96 ]
  call void @llvm.lifetime.end.p0(ptr nonnull %4) #5
  br label %103

103:                                              ; preds = %101, %92
  %104 = phi { ptr, i32 } [ %102, %101 ], [ %93, %92 ]
  %105 = load i64, ptr %3, align 8, !tbaa !26
  %106 = icmp eq i64 %105, 0
  br i1 %106, label %108, label %107

107:                                              ; preds = %103
  call void @_ZSt9terminatev() #25
  unreachable

108:                                              ; preds = %103
  call void @llvm.lifetime.end.p0(ptr nonnull %3) #5
  br label %52
}

; Function Attrs: nofree
declare i32 @atexit(ptr noundef) local_unnamed_addr #9

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #10

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #10

; Function Attrs: nofree nounwind
declare noundef i32 @printf(ptr noundef readonly captures(none), ...) local_unnamed_addr #4

declare noundef i32 @_Z4odrbv() local_unnamed_addr #11

; Function Attrs: sspstrong uwtable
define weak_odr hidden noundef ptr @_ZTW3tla() local_unnamed_addr #12 comdat {
  %1 = load i8, ptr @__tls_guard, align 1
  %2 = icmp eq i8 %1, 0
  br i1 %2, label %3, label %5, !prof !16

3:                                                ; preds = %0
  store i8 1, ptr @__tls_guard, align 1
  %4 = tail call ptr @llvm.invariant.start.p0(i64 1, ptr nonnull @__tls_guard)
  tail call fastcc void @__cxx_global_var_init.12()
  br label %5

5:                                                ; preds = %0, %3
  %6 = tail call align 8 ptr @llvm.threadlocal.address.p0(ptr align 8 @tla)
  ret ptr %6
}

declare void @_ZNSt6thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8)) local_unnamed_addr #11

; Function Attrs: nofree nounwind sspstrong uwtable
define internal void @__cxx_global_var_init.18() #13 section ".text.startup" comdat($_ZN2TSIiE1sE) {
  %1 = load i8, ptr @_ZGVN2TSIiE1sE, align 8
  %2 = icmp eq i8 %1, 0
  br i1 %2, label %3, label %6

3:                                                ; preds = %0
  store i8 1, ptr @_ZGVN2TSIiE1sE, align 8
  store ptr @.str.19, ptr @_ZN2TSIiE1sE, align 8, !tbaa !10
  %4 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.19)
  %5 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @_ZN2TSIiE1sE, ptr nonnull @__dso_handle) #5
  br label %6

6:                                                ; preds = %3, %0
  ret void
}

; Function Attrs: noinline noreturn nounwind sspstrong uwtable
define linkonce_odr hidden void @__clang_call_terminate(ptr noundef %0) local_unnamed_addr #14 comdat {
  %2 = tail call ptr @__cxa_begin_catch(ptr %0) #5
  tail call void @_ZSt9terminatev() #23
  unreachable
}

declare ptr @__cxa_begin_catch(ptr) local_unnamed_addr

; Function Attrs: cold nofree noreturn
declare void @_ZSt9terminatev() local_unnamed_addr #15

; Function Attrs: inlinehint mustprogress sspstrong uwtable
define linkonce_odr dso_local void @_ZZN1RD1EvENUlvE_8__invokeEv() #16 comdat align 2 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.24)
  ret void
}

; Function Attrs: inlinehint mustprogress nofree nounwind sspstrong uwtable
define internal void @"_ZZ4mainEN3$_08__invokeEv"() #17 align 2 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.25)
  ret void
}

; Function Attrs: inlinehint mustprogress nofree nounwind sspstrong uwtable
define internal void @"_ZZ4mainEN3$_18__invokeEv"() #17 align 2 {
  %1 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.28)
  ret void
}

declare void @_ZNSt6thread15_M_start_threadESt10unique_ptrINS_6_StateESt14default_deleteIS1_EEPFvvE(ptr noundef nonnull align 8 dereferenceable(8), ptr noundef align 8, ptr noundef) local_unnamed_addr #11

; Function Attrs: nobuiltin allocsize(0)
declare noalias noundef nonnull ptr @_Znwm(i64 noundef) local_unnamed_addr #18

; Function Attrs: nobuiltin nounwind
declare void @_ZdlPvm(ptr noundef, i64 noundef) local_unnamed_addr #19

; Function Attrs: mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt6thread24_M_thread_deps_never_runEv() #2 comdat align 2 {
  ret void
}

; Function Attrs: inlinehint mustprogress nounwind sspstrong uwtable
define internal void @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEED0Ev"(ptr noundef nonnull align 8 dereferenceable(9) %0) unnamed_addr #20 align 2 {
  tail call void @_ZNSt6thread6_StateD2Ev(ptr noundef nonnull align 8 dead_on_return(9) dereferenceable(9) %0) #5
  tail call void @_ZdlPvm(ptr noundef %0, i64 noundef 16) #26
  ret void
}

; Function Attrs: sspstrong uwtable
define internal void @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_2EEEEE6_M_runEv"(ptr nofree nonnull readnone align 8 captures(none) %0) unnamed_addr #12 align 2 {
  %2 = load i8, ptr @__tls_guard, align 1
  %3 = icmp eq i8 %2, 0
  br i1 %3, label %4, label %6, !prof !16

4:                                                ; preds = %1
  store i8 1, ptr @__tls_guard, align 1
  %5 = tail call ptr @llvm.invariant.start.p0(i64 1, ptr nonnull @__tls_guard)
  tail call fastcc void @__cxx_global_var_init.12()
  br label %6

6:                                                ; preds = %4, %1
  %7 = tail call noundef align 8 ptr @llvm.threadlocal.address.p0(ptr align 8 @tla)
  %8 = load ptr, ptr %7, align 8, !tbaa !10
  %9 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.27, ptr noundef %8)
  %10 = load i1, ptr @"_ZGVZZ4mainENK3$_2clEvE2in", align 1
  br i1 %10, label %14, label %11, !prof !27

11:                                               ; preds = %6
  store ptr @.str.29, ptr @"_ZZZ4mainENK3$_2clEvE2in", align 8, !tbaa !10
  %12 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.29)
  %13 = tail call i32 @__cxa_thread_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @"_ZZZ4mainENK3$_2clEvE2in", ptr nonnull @__dso_handle) #5
  store i1 true, ptr @"_ZGVZZ4mainENK3$_2clEvE2in", align 1
  br label %14

14:                                               ; preds = %11, %6
  %15 = icmp eq ptr @_ZTH3tlx, null
  br i1 %15, label %17, label %16

16:                                               ; preds = %14
  tail call void @_ZTH3tlx()
  br label %17

17:                                               ; preds = %14, %16
  %18 = tail call noundef align 8 ptr @llvm.threadlocal.address.p0(ptr align 8 @tlx)
  %19 = load ptr, ptr %18, align 8, !tbaa !10
  %20 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.27, ptr noundef %19)
  %21 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.30)
  ret void
}

; Function Attrs: nounwind
declare void @_ZNSt6thread6_StateD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8)) unnamed_addr #21

; Function Attrs: inlinehint mustprogress nounwind sspstrong uwtable
define internal void @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEED0Ev"(ptr noundef nonnull align 8 dereferenceable(9) %0) unnamed_addr #20 align 2 {
  tail call void @_ZNSt6thread6_StateD2Ev(ptr noundef nonnull align 8 dead_on_return(9) dereferenceable(9) %0) #5
  tail call void @_ZdlPvm(ptr noundef %0, i64 noundef 16) #26
  ret void
}

; Function Attrs: mustprogress nofree nounwind sspstrong uwtable
define internal void @"_ZNSt6thread11_State_implINS_8_InvokerISt5tupleIJZ4mainE3$_3EEEEE6_M_runEv"(ptr nofree nonnull readnone align 8 captures(none) %0) unnamed_addr #3 align 2 {
  %2 = tail call i32 @puts(ptr noundef nonnull dereferenceable(1) @.str.31)
  ret void
}

; Function Attrs: nofree nounwind sspstrong uwtable
define internal void @_GLOBAL__I_000200() #13 section ".text.startup" {
  store ptr @.str.6, ptr @p2, align 8, !tbaa !10
  %1 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.6)
  %2 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @p2, ptr nonnull @__dso_handle) #5
  ret void
}

; Function Attrs: nofree nounwind sspstrong uwtable
define internal void @_GLOBAL__I_000300() #13 section ".text.startup" {
  store ptr @.str.4, ptr @p3, align 8, !tbaa !10
  %1 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.4)
  %2 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @p3, ptr nonnull @__dso_handle) #5
  ret void
}

; Function Attrs: nofree nounwind sspstrong uwtable
define internal void @_GLOBAL__sub_I_init_a.cpp() #13 section ".text.startup" {
  store ptr @.str.2, ptr @g1, align 8, !tbaa !10
  %1 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20, ptr noundef nonnull @.str.2)
  %2 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1LD2Ev, ptr nonnull @g1, ptr nonnull @__dso_handle) #5
  %3 = tail call i32 @__cxa_atexit(ptr nonnull @_ZN1RD2Ev, ptr nonnull @r, ptr nonnull @__dso_handle) #5
  ret void
}

; Function Attrs: nounwind sspstrong uwtable
define dso_local void @_ZTH3tla() local_unnamed_addr #0 {
  %1 = load i8, ptr @__tls_guard, align 1
  %2 = icmp eq i8 %1, 0
  br i1 %2, label %3, label %5, !prof !16

3:                                                ; preds = %0
  store i8 1, ptr @__tls_guard, align 1
  %4 = tail call ptr @llvm.invariant.start.p0(i64 1, ptr nonnull @__tls_guard)
  tail call fastcc void @__cxx_global_var_init.12()
  br label %5

5:                                                ; preds = %3, %0
  ret void
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare ptr @llvm.invariant.start.p0(i64 immarg, ptr captures(none)) #10

; Function Attrs: mustprogress nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare nonnull ptr @llvm.threadlocal.address.p0(ptr nonnull) #22

declare extern_weak void @_ZTH3tlx() #11

attributes #0 = { nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nofree nounwind }
attributes #2 = { mustprogress nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { mustprogress nofree nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { nofree nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { nounwind }
attributes #6 = { mustprogress sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { mustprogress noinline nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #8 = { norecurse sspstrong uwtable "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #9 = { nofree "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #10 = { mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #11 = { "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #12 = { sspstrong uwtable "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #13 = { nofree nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #14 = { noinline noreturn nounwind sspstrong uwtable "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #15 = { cold nofree noreturn }
attributes #16 = { inlinehint mustprogress sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #17 = { inlinehint mustprogress nofree nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #18 = { nobuiltin allocsize(0) "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #19 = { nobuiltin nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #20 = { inlinehint mustprogress nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #21 = { nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #22 = { mustprogress nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #23 = { noreturn nounwind }
attributes #24 = { builtin allocsize(0) }
attributes #25 = { cold noreturn nounwind }
attributes #26 = { builtin nounwind }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}
!llvm.errno.tbaa = !{!5}

!0 = !{i32 4, !"probe-stack", !"inline-asm"}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{!"Alpine clang version 23.1.5"}
!5 = !{!6, !7, i64 0}
!6 = !{!"__libc_errno", !7, i64 0}
!7 = !{!"int", !8, i64 0}
!8 = !{!"omnipotent char", !9, i64 0}
!9 = !{!"Simple C++ TBAA"}
!10 = !{!11, !12, i64 0}
!11 = !{!"_ZTS1L", !12, i64 0}
!12 = !{!"p1 omnipotent char", !13, i64 0}
!13 = !{!"any pointer", !8, i64 0}
!14 = !{!"branch_weights", i32 1, i32 1048575}
!15 = !{!7, !7, i64 0}
!16 = !{!"branch_weights", i32 1, i32 1023}
!17 = !{!18, !19, i64 0}
!18 = !{!"_ZTSNSt6thread2idE", !19, i64 0}
!19 = !{!"long", !8, i64 0}
!20 = !{!21, !21, i64 0}
!21 = !{!"vtable pointer", !9, i64 0}
!22 = !{!23, !23, i64 0}
!23 = !{!"p1 _ZTSNSt6thread6_StateE", !13, i64 0}
!24 = distinct !{null, null, null}
!25 = distinct !{null, null, null}
!26 = !{!19, !19, i64 0}
!27 = !{!"branch_weights", i32 1023, i32 1}
