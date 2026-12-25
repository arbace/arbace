; eh-search-1224: test/core/kernel/llvm-rt-search.cpp (what an exception leaves when nothing takes it, and when something does) by clang 23.1.5 (-std=c++20 -O2), its path and
; target lines cut; linked with C++'s lowered runtime (bin/core-kernel llvm-native --runtime). The lines are clang's own program's, and g++ 15.2's -O0's.
;   0: ~l ~l ~l ~l 24 ~leaf ~leaf ~leaf B r ~leaf after end ~one
;   1: handler 1
;   2: caught handler 1
;   3: handler 1
;   4: ~one
;   5: ~T handler 1
;   6: handler 1
;   7: handler 1
;   8: ~leaf handler 1
;   9: ~in B handler 1
;   10: ~leaf B handler 1
;   11: ~leaf 5 handler 1
;   12: handler 1
;   13: ~leaf s int handler 1
;   14: ~one
;   15: ~leaf ~sj B handler 1
;   16: ~leaf ~both B ~both 6 handler 1
;   17: co8 ~r ~leaf ~co unhandled ~r B end ~one
;   18: co8 ~r ~leaf ~co unhandled handler 1
;   19: handler 1
;    end ~one
;   20: no end ~one
;   21: ~leaf ~ints B handler 1
;   22: handler 1
;=  7
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

%struct.__jmp_buf_tag = type { [8 x i64], i64, [16 x i64] }
%"class.std::__exception_ptr::exception_ptr" = type { ptr }
%struct.T = type { i8 }
%"class.std::runtime_error" = type { %"class.std::exception", %"struct.std::__cow_string" }
%"class.std::exception" = type { ptr }
%"struct.std::__cow_string" = type { %union.anon }
%union.anon = type { ptr }

$_ZN1TD2Ev = comdat any

$__clang_call_terminate = comdat any

$_ZSt18make_exception_ptrIiENSt15__exception_ptr13exception_ptrET_ = comdat any

$_ZSt17throw_with_nestedISt13runtime_errorEvOT_ = comdat any

$_ZN1BD2Ev = comdat any

$_ZN1CD0Ev = comdat any

$_ZNSt15__exception_ptr12__dest_thunkIiEEvPv = comdat any

$_ZNSt17_Nested_exceptionISt13runtime_errorEC2EOS0_ = comdat any

$_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev = comdat any

$_ZNSt17_Nested_exceptionISt13runtime_errorED0Ev = comdat any

$_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED1Ev = comdat any

$_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED0Ev = comdat any

$_ZTI1B = comdat any

$_ZTS1B = comdat any

$_ZTI1C = comdat any

$_ZTS1C = comdat any

$_ZTV1C = comdat any

$_ZTISt17_Nested_exceptionISt13runtime_errorE = comdat any

$_ZTSSt17_Nested_exceptionISt13runtime_errorE = comdat any

$_ZTVSt17_Nested_exceptionISt13runtime_errorE = comdat any

@_ZL3top = internal global [1 x %struct.__jmp_buf_tag] zeroinitializer, align 16
@.str = private unnamed_addr constant [4 x i8] c"%d:\00", align 1
@.str.2 = private unnamed_addr constant [13 x i8] c" handler %d\0A\00", align 1
@_ZL4last = internal unnamed_addr global i1 false, align 1
@stdout = external local_unnamed_addr constant ptr, align 8
@_ZL6thread = internal unnamed_addr global i1 false, align 1
@.str.3 = private unnamed_addr constant [4 x i8] c"one\00", align 1
@_ZTIi = external constant ptr
@.str.4 = private unnamed_addr constant [4 x i8] c" no\00", align 1
@_ZL2jb = internal global [1 x %struct.__jmp_buf_tag] zeroinitializer, align 16
@.str.5 = private unnamed_addr constant [2 x i8] c"p\00", align 1
@_ZTI1B = linkonce_odr dso_local constant { ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv117__class_type_infoE, i64 2), ptr @_ZTS1B }, comdat, align 8
@_ZTVN10__cxxabiv117__class_type_infoE = external global [0 x ptr]
@_ZTS1B = linkonce_odr dso_local constant [3 x i8] c"1B\00", comdat, align 1
@.str.6 = private unnamed_addr constant [3 x i8] c" B\00", align 1
@.str.7 = private unnamed_addr constant [4 x i8] c" %d\00", align 1
@.str.8 = private unnamed_addr constant [2 x i8] c"h\00", align 1
@.str.9 = private unnamed_addr constant [5 x i8] c" int\00", align 1
@.str.10 = private unnamed_addr constant [3 x i8] c"sj\00", align 1
@.str.11 = private unnamed_addr constant [6 x i8] c"after\00", align 1
@_ZTISt9exception = external constant ptr
@.str.12 = private unnamed_addr constant [2 x i8] c"r\00", align 1
@.str.13 = private unnamed_addr constant [4 x i8] c" %s\00", align 1
@.str.14 = private unnamed_addr constant [7 x i8] c" after\00", align 1
@.str.15 = private unnamed_addr constant [5 x i8] c" end\00", align 1
@.str.16 = private unnamed_addr constant [5 x i8] c"leaf\00", align 1
@_ZTI1C = linkonce_odr dso_local constant { ptr, ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv120__si_class_type_infoE, i64 2), ptr @_ZTS1C, ptr @_ZTI1B }, comdat, align 8
@_ZTVN10__cxxabiv120__si_class_type_infoE = external global [0 x ptr]
@_ZTS1C = linkonce_odr dso_local constant [3 x i8] c"1C\00", comdat, align 1
@_ZTV1C = linkonce_odr dso_local constant { [4 x ptr] } { [4 x ptr] [ptr null, ptr @_ZTI1C, ptr @_ZN1BD2Ev, ptr @_ZN1CD0Ev] }, comdat, align 8
@.str.17 = private unnamed_addr constant [6 x i8] c"inner\00", align 1
@.str.18 = private unnamed_addr constant [8 x i8] c" caught\00", align 1
@.str.19 = private unnamed_addr constant [2 x i8] c"T\00", align 1
@.str.20 = private unnamed_addr constant [6 x i8] c" deep\00", align 1
@.str.21 = private unnamed_addr constant [5 x i8] c" ~%s\00", align 1
@.str.22 = private unnamed_addr constant [3 x i8] c"in\00", align 1
@.str.23 = private unnamed_addr constant [3 x i8] c" s\00", align 1
@.str.24 = private unnamed_addr constant [5 x i8] c"both\00", align 1
@.str.25 = private unnamed_addr constant [3 x i8] c"co\00", align 1
@.str.26 = private unnamed_addr constant [6 x i8] c" co%d\00", align 1
@.str.27 = private unnamed_addr constant [11 x i8] c" unhandled\00", align 1
@.str.28 = private unnamed_addr constant [4 x i8] c"run\00", align 1
@.str.29 = private unnamed_addr constant [5 x i8] c"ints\00", align 1
@.str.30 = private unnamed_addr constant [3 x i8] c"at\00", align 1
@.str.31 = private unnamed_addr constant [2 x i8] c"l\00", align 1
@_ZTISt17_Nested_exceptionISt13runtime_errorE = linkonce_odr dso_local constant { ptr, ptr, i32, i32, ptr, i64, ptr, i64 } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv121__vmi_class_type_infoE, i64 2), ptr @_ZTSSt17_Nested_exceptionISt13runtime_errorE, i32 0, i32 2, ptr @_ZTISt13runtime_error, i64 2, ptr @_ZTISt16nested_exception, i64 4098 }, comdat, align 8
@_ZTVN10__cxxabiv121__vmi_class_type_infoE = external global [0 x ptr]
@_ZTSSt17_Nested_exceptionISt13runtime_errorE = linkonce_odr dso_local constant [41 x i8] c"St17_Nested_exceptionISt13runtime_errorE\00", comdat, align 1
@_ZTISt13runtime_error = external constant ptr
@_ZTISt16nested_exception = external constant ptr
@_ZTVSt17_Nested_exceptionISt13runtime_errorE = linkonce_odr dso_local constant { [5 x ptr], [4 x ptr] } { [5 x ptr] [ptr null, ptr @_ZTISt17_Nested_exceptionISt13runtime_errorE, ptr @_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev, ptr @_ZNSt17_Nested_exceptionISt13runtime_errorED0Ev, ptr @_ZNKSt13runtime_error4whatEv], [4 x ptr] [ptr inttoptr (i64 -16 to ptr), ptr @_ZTISt17_Nested_exceptionISt13runtime_errorE, ptr @_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED1Ev, ptr @_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED0Ev] }, comdat, align 8
@_ZTVSt16nested_exception = external constant { [4 x ptr] }, align 8

; Function Attrs: mustprogress norecurse sspstrong uwtable
define dso_local noundef i32 @main() local_unnamed_addr #0 {
  %1 = alloca i32, align 4
  %2 = call noundef ptr @_ZSt13set_terminatePFvvE(ptr noundef nonnull @_ZL1hv) #28
  call void @llvm.lifetime.start.p0(ptr nonnull %1)
  store volatile i32 0, ptr %1, align 4, !tbaa !10
  %3 = load volatile i32, ptr %1, align 4, !tbaa !10
  %4 = icmp slt i32 %3, 23
  br i1 %4, label %6, label %5

5:                                                ; preds = %14, %0
  call void @llvm.lifetime.end.p0(ptr nonnull %1)
  ret i32 0

6:                                                ; preds = %0, %14
  %7 = call i32 @setjmp(ptr noundef nonnull @_ZL3top) #29
  %8 = icmp eq i32 %7, 0
  br i1 %8, label %9, label %14

9:                                                ; preds = %6
  %10 = load volatile i32, ptr %1, align 4, !tbaa !10
  %11 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, i32 noundef %10)
  %12 = load volatile i32, ptr %1, align 4, !tbaa !10
  call fastcc void @_ZL3onei(i32 noundef %12)
  %13 = call i32 @putchar(i32 10)
  br label %14

14:                                               ; preds = %6, %9
  %15 = load volatile i32, ptr %1, align 4, !tbaa !10
  %16 = add nsw i32 %15, 1
  store volatile i32 %16, ptr %1, align 4, !tbaa !10
  %17 = load volatile i32, ptr %1, align 4, !tbaa !10
  %18 = icmp slt i32 %17, 23
  br i1 %18, label %6, label %5, !llvm.loop !11
}

; Function Attrs: nounwind
declare noundef ptr @_ZSt13set_terminatePFvvE(ptr noundef) local_unnamed_addr #1

; Function Attrs: mustprogress noreturn sspstrong uwtable
define internal void @_ZL1hv() #2 personality ptr @__gxx_personality_v0 {
  %1 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  call void @llvm.lifetime.start.p0(ptr nonnull %1) #28
  call void @_ZSt17current_exceptionv(ptr dead_on_unwind nonnull writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %1) #28
  %2 = load ptr, ptr %1, align 8, !tbaa !13
  %3 = icmp ne ptr %2, null
  %4 = zext i1 %3 to i32
  %5 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.2, i32 noundef %4)
  %6 = load ptr, ptr %1, align 8, !tbaa !13
  %7 = icmp eq ptr %6, null
  br i1 %7, label %9, label %8

8:                                                ; preds = %0
  call void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8) %1) #28
  br label %9

9:                                                ; preds = %0, %8
  call void @llvm.lifetime.end.p0(ptr nonnull %1) #28
  %10 = load i1, ptr @_ZL4last, align 1
  br i1 %10, label %11, label %14

11:                                               ; preds = %9
  %12 = load ptr, ptr @stdout, align 8, !tbaa !16
  %13 = call i32 @fflush(ptr noundef %12)
  call void @_Exit(i32 noundef 7) #10
  unreachable

14:                                               ; preds = %9
  %15 = load i1, ptr @_ZL6thread, align 1
  br i1 %15, label %16, label %17

16:                                               ; preds = %14
  call void @pthread_exit(ptr noundef null) #30
  unreachable

17:                                               ; preds = %14
  call void @longjmp(ptr noundef nonnull @_ZL3top, i32 noundef 1) #30
  unreachable
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #3

; Function Attrs: returns_twice
declare i32 @setjmp(ptr noundef) local_unnamed_addr #4

; Function Attrs: nofree nounwind
declare noundef i32 @printf(ptr noundef readonly captures(none), ...) local_unnamed_addr #5

; Function Attrs: mustprogress norecurse sspstrong uwtable
define internal fastcc void @_ZL3onei(i32 noundef %0) unnamed_addr #0 personality ptr @__gxx_personality_v0 {
  %2 = alloca %struct.T, align 1
  %3 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %4 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %5 = alloca i32, align 4
  %6 = alloca i64, align 8
  %7 = alloca %"class.std::runtime_error", align 8
  switch i32 %0, label %409 [
    i32 1, label %8
    i32 2, label %16
    i32 3, label %17
    i32 4, label %456
    i32 14, label %456
    i32 5, label %30
    i32 6, label %35
    i32 7, label %55
    i32 8, label %72
    i32 9, label %73
    i32 10, label %102
    i32 11, label %120
    i32 12, label %147
    i32 13, label %169
    i32 15, label %180
    i32 16, label %218
    i32 17, label %269
    i32 18, label %320
    i32 19, label %353
    i32 20, label %361
    i32 21, label %379
    i32 22, label %396
  ]

8:                                                ; preds = %1
  %9 = call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %9, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %9, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %13 unwind label %10

10:                                               ; preds = %8
  %11 = landingpad { ptr, i32 }
          cleanup
  %12 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  br label %458

13:                                               ; preds = %8
  unreachable

14:                                               ; preds = %409, %43, %438, %434, %413, %411, %396, %176, %35, %16
  %15 = landingpad { ptr, i32 }
          cleanup
  br label %458

16:                                               ; preds = %1
  invoke fastcc void @_ZL7rethrowv()
          to label %453 unwind label %14

17:                                               ; preds = %1
  %18 = call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %18, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %18, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %25 unwind label %19

19:                                               ; preds = %17
  %20 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %21 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %22 = extractvalue { ptr, i32 } %20, 1
  %23 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %24 = icmp eq i32 %22, %23
  br i1 %24, label %26, label %458

25:                                               ; preds = %17
  unreachable

26:                                               ; preds = %19
  %27 = extractvalue { ptr, i32 } %20, 0
  %28 = call ptr @__cxa_begin_catch(ptr %27) #28
  %29 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %454

30:                                               ; preds = %1
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #28
  %31 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 1, ptr %31, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %31, ptr nonnull @_ZTIi, ptr null) #30
          to label %464 unwind label %32

32:                                               ; preds = %30
  %33 = landingpad { ptr, i32 }
          catch ptr null
  invoke void @_ZN1TD2Ev(ptr noundef nonnull align 1 dereferenceable(1) %2)
          to label %34 unwind label %461

34:                                               ; preds = %32
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #28
  br label %43

35:                                               ; preds = %1
  %36 = invoke i32 @setjmp(ptr noundef nonnull @_ZL2jb) #29
          to label %37 unwind label %14

37:                                               ; preds = %35
  %38 = icmp eq i32 %36, 0
  br i1 %38, label %39, label %49

39:                                               ; preds = %37
  invoke void @longjmp(ptr noundef nonnull @_ZL2jb, i32 noundef 1) #30
          to label %40 unwind label %41

40:                                               ; preds = %39
  unreachable

41:                                               ; preds = %39
  %42 = landingpad { ptr, i32 }
          catch ptr null
  br label %43

43:                                               ; preds = %34, %41
  %44 = phi { ptr, i32 } [ %33, %34 ], [ %42, %41 ]
  %45 = phi ptr [ @.str.4, %34 ], [ @.str.20, %41 ]
  %46 = extractvalue { ptr, i32 } %44, 0
  %47 = call ptr @__cxa_begin_catch(ptr %46) #28
  %48 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) %45)
  invoke void @__cxa_end_catch()
          to label %454 unwind label %14

49:                                               ; preds = %37
  %50 = call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %50, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %50, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %54 unwind label %51

51:                                               ; preds = %49
  %52 = landingpad { ptr, i32 }
          cleanup
  %53 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  br label %458

54:                                               ; preds = %49
  unreachable

55:                                               ; preds = %1
  call void @llvm.lifetime.start.p0(ptr nonnull %3) #28
  call void @_ZSt18make_exception_ptrIiENSt15__exception_ptr13exception_ptrET_(ptr dead_on_unwind nonnull writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %3, i32 noundef 1) #28
  %56 = load ptr, ptr %3, align 8, !tbaa !13
  store ptr %56, ptr %4, align 8, !tbaa !13
  %57 = icmp eq ptr %56, null
  br i1 %57, label %59, label %58

58:                                               ; preds = %55
  call void @_ZNSt15__exception_ptr13exception_ptr9_M_addrefEv(ptr noundef nonnull align 8 dereferenceable(8) %4) #28
  br label %59

59:                                               ; preds = %55, %58
  invoke void @_ZSt17rethrow_exceptionNSt15__exception_ptr13exception_ptrE(ptr noundef nonnull align 8 %4) #30
          to label %60 unwind label %61

60:                                               ; preds = %59
  unreachable

61:                                               ; preds = %59
  %62 = landingpad { ptr, i32 }
          cleanup
  %63 = load ptr, ptr %4, align 8, !tbaa !13
  %64 = icmp eq ptr %63, null
  br i1 %64, label %66, label %65

65:                                               ; preds = %61
  call void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8) %4) #28
  br label %66

66:                                               ; preds = %61, %65
  %67 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.5)
  %68 = load ptr, ptr %3, align 8, !tbaa !13
  %69 = icmp eq ptr %68, null
  br i1 %69, label %71, label %70

70:                                               ; preds = %66
  call void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8) %3) #28
  br label %71

71:                                               ; preds = %66, %70
  call void @llvm.lifetime.end.p0(ptr nonnull %3) #28
  br label %458

72:                                               ; preds = %1
  call fastcc void @_ZL5belowv() #28
  unreachable

73:                                               ; preds = %1
  %74 = call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %74, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %74, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %81 unwind label %75

75:                                               ; preds = %73
  %76 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %77 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.22)
  %78 = extractvalue { ptr, i32 } %76, 1
  %79 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %80 = icmp eq i32 %78, %79
  br i1 %80, label %82, label %458

81:                                               ; preds = %73
  unreachable

82:                                               ; preds = %75
  %83 = extractvalue { ptr, i32 } %76, 0
  %84 = call ptr @__cxa_begin_catch(ptr %83) #28
  %85 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6)
  invoke void @__cxa_end_catch()
          to label %86 unwind label %94

86:                                               ; preds = %82
  %87 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 1, ptr %87, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %87, ptr nonnull @_ZTIi, ptr null) #30
          to label %93 unwind label %88

88:                                               ; preds = %86
  %89 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %90 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.22)
  %91 = extractvalue { ptr, i32 } %89, 1
  %92 = icmp eq i32 %91, %79
  br i1 %92, label %96, label %458

93:                                               ; preds = %86
  unreachable

94:                                               ; preds = %82
  %95 = landingpad { ptr, i32 }
          cleanup
  br label %458

96:                                               ; preds = %88
  %97 = extractvalue { ptr, i32 } %89, 0
  %98 = call ptr @__cxa_begin_catch(ptr %97) #28
  %99 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  invoke void @__cxa_end_catch()
          to label %454 unwind label %100

100:                                              ; preds = %96
  %101 = landingpad { ptr, i32 }
          cleanup
  br label %458

102:                                              ; preds = %1
  %103 = call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %103, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %103, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %110 unwind label %104

104:                                              ; preds = %102
  %105 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %106 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %107 = extractvalue { ptr, i32 } %105, 1
  %108 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %109 = icmp eq i32 %107, %108
  br i1 %109, label %111, label %458

110:                                              ; preds = %102
  unreachable

111:                                              ; preds = %104
  %112 = extractvalue { ptr, i32 } %105, 0
  %113 = call ptr @__cxa_begin_catch(ptr %112) #28
  %114 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6)
  invoke fastcc void @_ZL4leafi(i32 noundef 1)
          to label %115 unwind label %116

115:                                              ; preds = %111
  invoke void @__cxa_end_catch()
          to label %454 unwind label %118

116:                                              ; preds = %111
  %117 = landingpad { ptr, i32 }
          cleanup
  invoke void @__cxa_end_catch()
          to label %458 unwind label %461

118:                                              ; preds = %115
  %119 = landingpad { ptr, i32 }
          cleanup
  br label %458

120:                                              ; preds = %1
  %121 = call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %121, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %121, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %128 unwind label %122

122:                                              ; preds = %120
  %123 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %124 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %125 = extractvalue { ptr, i32 } %123, 1
  %126 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %127 = icmp eq i32 %125, %126
  br i1 %127, label %129, label %458

128:                                              ; preds = %120
  unreachable

129:                                              ; preds = %122
  %130 = extractvalue { ptr, i32 } %123, 0
  %131 = call ptr @__cxa_begin_catch(ptr %130) #28
  %132 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 5, ptr %132, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %132, ptr nonnull @_ZTIi, ptr null) #30
          to label %464 unwind label %133

133:                                              ; preds = %129
  %134 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %135 = extractvalue { ptr, i32 } %134, 1
  %136 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %137 = icmp eq i32 %135, %136
  br i1 %137, label %138, label %145

138:                                              ; preds = %133
  %139 = extractvalue { ptr, i32 } %134, 0
  %140 = call ptr @__cxa_begin_catch(ptr %139) #28
  %141 = load i32, ptr %140, align 4, !tbaa !10
  %142 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.7, i32 noundef %141)
  call void @__cxa_end_catch() #28
  invoke void @__cxa_rethrow() #30
          to label %464 unwind label %143

143:                                              ; preds = %138
  %144 = landingpad { ptr, i32 }
          cleanup
  br label %145

145:                                              ; preds = %143, %133
  %146 = phi { ptr, i32 } [ %144, %143 ], [ %134, %133 ]
  invoke void @__cxa_end_catch()
          to label %458 unwind label %461

147:                                              ; preds = %1
  %148 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 1, ptr %148, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %148, ptr nonnull @_ZTIi, ptr null) #30
          to label %464 unwind label %149

149:                                              ; preds = %147
  %150 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %151 = extractvalue { ptr, i32 } %150, 1
  %152 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %153 = icmp eq i32 %151, %152
  br i1 %153, label %154, label %458

154:                                              ; preds = %149
  %155 = extractvalue { ptr, i32 } %150, 0
  %156 = call ptr @__cxa_begin_catch(ptr %155) #28
  invoke fastcc void @_ZL4leafi(i32 noundef 1)
          to label %165 unwind label %157

157:                                              ; preds = %154
  %158 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %159 = extractvalue { ptr, i32 } %158, 1
  %160 = icmp eq i32 %159, %152
  br i1 %160, label %161, label %167

161:                                              ; preds = %157
  %162 = extractvalue { ptr, i32 } %158, 0
  %163 = call ptr @__cxa_begin_catch(ptr %162) #28
  %164 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %165

165:                                              ; preds = %154, %161
  %166 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.8)
  call void @__cxa_end_catch() #28
  br label %454

167:                                              ; preds = %157
  %168 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.8)
  call void @__cxa_end_catch() #28
  br label %458

169:                                              ; preds = %1
  %170 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 1, ptr %170, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %170, ptr nonnull @_ZTIi, ptr null) #30
          to label %464 unwind label %171

171:                                              ; preds = %169
  %172 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %173 = extractvalue { ptr, i32 } %172, 1
  call fastcc void @_ZZL3oneiEN1SD2Ev() #28
  %174 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %175 = icmp eq i32 %173, %174
  br i1 %175, label %176, label %458

176:                                              ; preds = %171
  %177 = extractvalue { ptr, i32 } %172, 0
  %178 = call ptr @__cxa_begin_catch(ptr %177) #28
  %179 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.9)
  call void @__cxa_end_catch() #28
  invoke fastcc void @_ZL4leafi(i32 noundef 1)
          to label %454 unwind label %14

180:                                              ; preds = %1
  call void @llvm.lifetime.start.p0(ptr nonnull %5)
  store volatile i32 0, ptr %5, align 4, !tbaa !10
  %181 = invoke i32 @setjmp(ptr noundef nonnull @_ZL2jb) #29
          to label %182 unwind label %191

182:                                              ; preds = %180
  %183 = icmp eq i32 %181, 0
  br i1 %183, label %184, label %207

184:                                              ; preds = %182
  invoke void @longjmp(ptr noundef nonnull @_ZL2jb, i32 noundef 1) #30
          to label %185 unwind label %186

185:                                              ; preds = %184
  unreachable

186:                                              ; preds = %184
  %187 = landingpad { ptr, i32 }
          catch ptr null
  %188 = extractvalue { ptr, i32 } %187, 0
  %189 = call ptr @__cxa_begin_catch(ptr %188) #28
  %190 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20)
  invoke void @__cxa_end_catch()
          to label %212 unwind label %191

191:                                              ; preds = %186, %211, %180
  %192 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %193 = extractvalue { ptr, i32 } %192, 1
  %194 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.10)
  %195 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %196 = icmp eq i32 %193, %195
  br i1 %196, label %197, label %216

197:                                              ; preds = %191
  %198 = extractvalue { ptr, i32 } %192, 0
  %199 = call ptr @__cxa_begin_catch(ptr %198) #28
  %200 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6)
  invoke void @__cxa_end_catch()
          to label %201 unwind label %214

201:                                              ; preds = %197, %212
  %202 = call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %202, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %202, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %206 unwind label %203

203:                                              ; preds = %201
  %204 = landingpad { ptr, i32 }
          cleanup
  %205 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  br label %216

206:                                              ; preds = %201
  unreachable

207:                                              ; preds = %182
  %208 = load volatile i32, ptr %5, align 4, !tbaa !10
  %209 = add nsw i32 %208, 1
  store volatile i32 %209, ptr %5, align 4, !tbaa !10
  %210 = icmp eq i32 %208, 0
  br i1 %210, label %211, label %212

211:                                              ; preds = %207
  invoke fastcc void @_ZL4leafi(i32 noundef 1)
          to label %212 unwind label %191

212:                                              ; preds = %186, %207, %211
  %213 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.10)
  br label %201

214:                                              ; preds = %197
  %215 = landingpad { ptr, i32 }
          cleanup
  br label %216

216:                                              ; preds = %203, %214, %191
  %217 = phi { ptr, i32 } [ %192, %191 ], [ %215, %214 ], [ %204, %203 ]
  call void @llvm.lifetime.end.p0(ptr nonnull %5)
  br label %458

218:                                              ; preds = %1
  invoke fastcc void @_ZL4leafi(i32 noundef 1)
          to label %225 unwind label %219

219:                                              ; preds = %225, %218
  %220 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %221 = extractvalue { ptr, i32 } %220, 1
  %222 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.24)
  %223 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %224 = icmp eq i32 %221, %223
  br i1 %224, label %228, label %233

225:                                              ; preds = %218
  %226 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 6, ptr %226, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %226, ptr nonnull @_ZTIi, ptr null) #30
          to label %227 unwind label %219

227:                                              ; preds = %225
  unreachable

228:                                              ; preds = %219
  %229 = extractvalue { ptr, i32 } %220, 0
  %230 = call ptr @__cxa_begin_catch(ptr %229) #28
  %231 = load i32, ptr %230, align 4, !tbaa !10
  %232 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.7, i32 noundef %231)
  call void @__cxa_end_catch() #28
  br label %240

233:                                              ; preds = %219
  %234 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %235 = icmp eq i32 %221, %234
  br i1 %235, label %236, label %458

236:                                              ; preds = %233
  %237 = extractvalue { ptr, i32 } %220, 0
  %238 = call ptr @__cxa_begin_catch(ptr %237) #28
  %239 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6)
  invoke void @__cxa_end_catch()
          to label %240 unwind label %256

240:                                              ; preds = %228, %236
  %241 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 6, ptr %241, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %241, ptr nonnull @_ZTIi, ptr null) #30
          to label %255 unwind label %242

242:                                              ; preds = %240
  %243 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %244 = extractvalue { ptr, i32 } %243, 1
  %245 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.24)
  %246 = icmp eq i32 %244, %223
  br i1 %246, label %247, label %258

247:                                              ; preds = %242
  %248 = extractvalue { ptr, i32 } %243, 0
  %249 = call ptr @__cxa_begin_catch(ptr %248) #28
  %250 = load i32, ptr %249, align 4, !tbaa !10
  %251 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.7, i32 noundef %250)
  invoke void @__cxa_rethrow() #30
          to label %255 unwind label %252

252:                                              ; preds = %247
  %253 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  call void @__cxa_end_catch() #28
  %254 = extractvalue { ptr, i32 } %253, 1
  br label %258

255:                                              ; preds = %240, %247
  unreachable

256:                                              ; preds = %236
  %257 = landingpad { ptr, i32 }
          cleanup
  br label %458

258:                                              ; preds = %242, %252
  %259 = phi i32 [ %244, %242 ], [ %254, %252 ]
  %260 = phi { ptr, i32 } [ %243, %242 ], [ %253, %252 ]
  %261 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %262 = icmp eq i32 %259, %261
  br i1 %262, label %263, label %458

263:                                              ; preds = %258
  %264 = extractvalue { ptr, i32 } %260, 0
  %265 = call ptr @__cxa_begin_catch(ptr %264) #28
  %266 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  invoke void @__cxa_end_catch()
          to label %454 unwind label %267

267:                                              ; preds = %263
  %268 = landingpad { ptr, i32 }
          cleanup
  br label %458

269:                                              ; preds = %1
  %270 = invoke noalias noundef nonnull dereferenceable(24) ptr @_Znwm(i64 noundef 24) #31
          to label %271 unwind label %300, !inline_history !20

271:                                              ; preds = %269
  store ptr @_ZL3genv.resume, ptr %270, align 8
  %272 = getelementptr inbounds nuw i8, ptr %270, i64 8
  store ptr @_ZL3genv.destroy, ptr %272, align 8
  %273 = getelementptr inbounds nuw i8, ptr %270, i64 17
  store i2 0, ptr %273, align 1
  invoke void @_ZL3genv.resume(ptr nonnull %270)
          to label %274 unwind label %300, !inline_history !21

274:                                              ; preds = %271
  invoke void @_ZL3genv.resume(ptr nonnull %270)
          to label %275 unwind label %277, !inline_history !21

275:                                              ; preds = %274
  %276 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  br label %287

277:                                              ; preds = %274
  %278 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %279 = extractvalue { ptr, i32 } %278, 1
  %280 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  %281 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %282 = icmp eq i32 %279, %281
  br i1 %282, label %283, label %302

283:                                              ; preds = %277
  %284 = extractvalue { ptr, i32 } %278, 0
  %285 = call ptr @__cxa_begin_catch(ptr %284) #28
  %286 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %287

287:                                              ; preds = %283, %275
  invoke void @_ZL3genv.resume(ptr nonnull %270)
          to label %288 unwind label %290, !inline_history !21

288:                                              ; preds = %287
  %289 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  br label %311

290:                                              ; preds = %287
  %291 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %292 = extractvalue { ptr, i32 } %291, 1
  %293 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  %294 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %295 = icmp eq i32 %292, %294
  br i1 %295, label %296, label %302

296:                                              ; preds = %290
  %297 = extractvalue { ptr, i32 } %291, 0
  %298 = call ptr @__cxa_begin_catch(ptr %297) #28
  %299 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %311

300:                                              ; preds = %271, %269
  %301 = landingpad { ptr, i32 }
          cleanup
  br label %458

302:                                              ; preds = %290, %277
  %303 = phi i32 [ %292, %290 ], [ %279, %277 ]
  %304 = phi { ptr, i32 } [ %291, %290 ], [ %278, %277 ]
  %305 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %306 = icmp eq i32 %303, %305
  br i1 %306, label %307, label %458

307:                                              ; preds = %302
  %308 = extractvalue { ptr, i32 } %304, 0
  %309 = call ptr @__cxa_begin_catch(ptr %308) #28
  %310 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6)
  invoke void @__cxa_end_catch()
          to label %311 unwind label %318

311:                                              ; preds = %296, %288, %307
  %312 = load i2, ptr %273, align 1
  %313 = add i2 %312, -1
  %314 = icmp sgt i2 %313, -1
  br i1 %314, label %315, label %317

315:                                              ; preds = %311
  %316 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.25)
  br label %317

317:                                              ; preds = %311, %315
  call void @_ZdlPvm(ptr noundef nonnull %270, i64 noundef 24) #28
  br label %454

318:                                              ; preds = %307
  %319 = landingpad { ptr, i32 }
          cleanup
  br label %458

320:                                              ; preds = %1
  %321 = invoke noalias noundef nonnull dereferenceable(24) ptr @_Znwm(i64 noundef 24) #31
          to label %322 unwind label %351, !inline_history !20

322:                                              ; preds = %320
  store ptr @_ZL3genv.resume, ptr %321, align 8
  %323 = getelementptr inbounds nuw i8, ptr %321, i64 8
  store ptr @_ZL3genv.destroy, ptr %323, align 8
  %324 = getelementptr inbounds nuw i8, ptr %321, i64 17
  store i2 0, ptr %324, align 1
  invoke void @_ZL3genv.resume(ptr nonnull %321)
          to label %325 unwind label %351, !inline_history !21

325:                                              ; preds = %322
  invoke void @_ZL3genv.resume(ptr nonnull %321)
          to label %326 unwind label %328, !inline_history !21

326:                                              ; preds = %325
  %327 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  br label %338

328:                                              ; preds = %325
  %329 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %330 = extractvalue { ptr, i32 } %329, 1
  %331 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  %332 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %333 = icmp eq i32 %330, %332
  br i1 %333, label %334, label %458

334:                                              ; preds = %328
  %335 = extractvalue { ptr, i32 } %329, 0
  %336 = call ptr @__cxa_begin_catch(ptr %335) #28
  %337 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %338

338:                                              ; preds = %334, %326
  invoke void @_ZL3genv.resume(ptr nonnull %321)
          to label %339 unwind label %341, !inline_history !21

339:                                              ; preds = %338
  %340 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  br label %454

341:                                              ; preds = %338
  %342 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %343 = extractvalue { ptr, i32 } %342, 1
  %344 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.12)
  %345 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %346 = icmp eq i32 %343, %345
  br i1 %346, label %347, label %458

347:                                              ; preds = %341
  %348 = extractvalue { ptr, i32 } %342, 0
  %349 = call ptr @__cxa_begin_catch(ptr %348) #28
  %350 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %454

351:                                              ; preds = %322, %320
  %352 = landingpad { ptr, i32 }
          cleanup
  br label %458

353:                                              ; preds = %1
  call void @llvm.lifetime.start.p0(ptr nonnull %6) #28
  store i1 true, ptr @_ZL6thread, align 1
  %354 = invoke i32 @pthread_create(ptr noundef nonnull %6, ptr noundef null, ptr noundef nonnull @_ZL3runPv, ptr noundef null)
          to label %355 unwind label %359

355:                                              ; preds = %353
  %356 = load i64, ptr %6, align 8, !tbaa !22
  %357 = invoke i32 @pthread_join(i64 noundef %356, ptr noundef null)
          to label %358 unwind label %359

358:                                              ; preds = %355
  store i1 false, ptr @_ZL6thread, align 1
  call void @llvm.lifetime.end.p0(ptr nonnull %6) #28
  br label %454

359:                                              ; preds = %355, %353
  %360 = landingpad { ptr, i32 }
          cleanup
  call void @llvm.lifetime.end.p0(ptr nonnull %6) #28
  br label %458

361:                                              ; preds = %1
  invoke void @__cxa_rethrow() #30
          to label %464 unwind label %362

362:                                              ; preds = %361
  %363 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %364 = extractvalue { ptr, i32 } %363, 0
  %365 = extractvalue { ptr, i32 } %363, 1
  %366 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %367 = icmp eq i32 %365, %366
  br i1 %367, label %368, label %371

368:                                              ; preds = %362
  %369 = call ptr @__cxa_begin_catch(ptr %364) #28
  %370 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %454

371:                                              ; preds = %362
  %372 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %373 = icmp eq i32 %365, %372
  br i1 %373, label %374, label %458

374:                                              ; preds = %371
  %375 = call ptr @__cxa_begin_catch(ptr %364) #28
  %376 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  invoke void @__cxa_end_catch()
          to label %454 unwind label %377

377:                                              ; preds = %374
  %378 = landingpad { ptr, i32 }
          cleanup
  br label %458

379:                                              ; preds = %1
  invoke fastcc void @_ZL4intsi()
          to label %389 unwind label %380

380:                                              ; preds = %379
  %381 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %382 = extractvalue { ptr, i32 } %381, 1
  %383 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %384 = icmp eq i32 %382, %383
  br i1 %384, label %385, label %458

385:                                              ; preds = %380
  %386 = extractvalue { ptr, i32 } %381, 0
  %387 = call ptr @__cxa_begin_catch(ptr %386) #28
  %388 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6)
  invoke void @__cxa_end_catch()
          to label %389 unwind label %391

389:                                              ; preds = %379, %385
  %390 = call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 1, ptr %390, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %390, ptr nonnull @_ZTIi, ptr null) #30
          to label %464 unwind label %393

391:                                              ; preds = %385
  %392 = landingpad { ptr, i32 }
          cleanup
  br label %458

393:                                              ; preds = %389
  %394 = landingpad { ptr, i32 }
          cleanup
  %395 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.11)
  br label %458

396:                                              ; preds = %1
  store i1 true, ptr @_ZL4last, align 1
  %397 = invoke i32 @atexit(ptr noundef nonnull @_ZL2atv)
          to label %398 unwind label %14

398:                                              ; preds = %396
  invoke void @exit(i32 noundef 0) #30
          to label %399 unwind label %400

399:                                              ; preds = %398
  unreachable

400:                                              ; preds = %398
  %401 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %402 = extractvalue { ptr, i32 } %401, 1
  %403 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %404 = icmp eq i32 %402, %403
  br i1 %404, label %405, label %458

405:                                              ; preds = %400
  %406 = extractvalue { ptr, i32 } %401, 0
  %407 = call ptr @__cxa_begin_catch(ptr %406) #28
  %408 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  call void @__cxa_end_catch() #28
  br label %454

409:                                              ; preds = %1
  %410 = invoke fastcc noundef i32 @_ZL4loopi()
          to label %411 unwind label %14

411:                                              ; preds = %409
  %412 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.7, i32 noundef %410)
  invoke fastcc void @_ZL3twoi(i32 noundef 0)
          to label %413 unwind label %14

413:                                              ; preds = %411
  invoke fastcc void @_ZL3twoi(i32 noundef 1)
          to label %414 unwind label %14

414:                                              ; preds = %413
  call void @llvm.lifetime.start.p0(ptr nonnull %7) #28
  invoke void @_ZNSt13runtime_errorC1EPKc(ptr noundef nonnull align 8 dereferenceable(16) %7, ptr noundef nonnull @.str.12)
          to label %415 unwind label %417

415:                                              ; preds = %414
  invoke void @_ZSt17throw_with_nestedISt13runtime_errorEvOT_(ptr noundef nonnull align 8 dereferenceable(16) %7) #30
          to label %416 unwind label %419

416:                                              ; preds = %415
  unreachable

417:                                              ; preds = %414
  %418 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTISt9exception
  br label %421

419:                                              ; preds = %415
  %420 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTISt9exception
  call void @_ZNSt13runtime_errorD1Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %7) #28
  br label %421

421:                                              ; preds = %419, %417
  %422 = phi { ptr, i32 } [ %420, %419 ], [ %418, %417 ]
  %423 = extractvalue { ptr, i32 } %422, 1
  call void @llvm.lifetime.end.p0(ptr nonnull %7) #28
  %424 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTISt9exception) #28
  %425 = icmp eq i32 %423, %424
  br i1 %425, label %426, label %458

426:                                              ; preds = %421
  %427 = extractvalue { ptr, i32 } %422, 0
  %428 = call ptr @__cxa_begin_catch(ptr %427) #28
  %429 = load ptr, ptr %428, align 8, !tbaa !18
  %430 = getelementptr inbounds nuw i8, ptr %429, i64 16
  %431 = load ptr, ptr %430, align 8
  %432 = call noundef ptr %431(ptr noundef nonnull align 8 dereferenceable(8) %428) #28
  %433 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.13, ptr noundef %432)
  invoke void @__cxa_end_catch()
          to label %434 unwind label %439

434:                                              ; preds = %426
  %435 = invoke i32 @setjmp(ptr noundef nonnull @_ZL2jb) #29
          to label %436 unwind label %14

436:                                              ; preds = %434
  %437 = icmp eq i32 %435, 0
  br i1 %437, label %438, label %441

438:                                              ; preds = %436
  invoke fastcc void @_ZL4deepv()
          to label %441 unwind label %14

439:                                              ; preds = %426
  %440 = landingpad { ptr, i32 }
          cleanup
  br label %458

441:                                              ; preds = %438, %436
  invoke fastcc void @_ZL4leafi(i32 noundef 1)
          to label %454 unwind label %442

442:                                              ; preds = %441
  %443 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %444 = extractvalue { ptr, i32 } %443, 1
  %445 = call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %446 = icmp eq i32 %444, %445
  br i1 %446, label %447, label %458

447:                                              ; preds = %442
  %448 = extractvalue { ptr, i32 } %443, 0
  %449 = call ptr @__cxa_begin_catch(ptr %448) #28
  %450 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.14)
  invoke void @__cxa_end_catch()
          to label %454 unwind label %451

451:                                              ; preds = %447
  %452 = landingpad { ptr, i32 }
          cleanup
  br label %458

453:                                              ; preds = %16
  unreachable

454:                                              ; preds = %317, %43, %339, %347, %447, %374, %263, %115, %96, %441, %368, %176, %26, %405, %358, %165
  %455 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.15)
  br label %456

456:                                              ; preds = %1, %1, %454
  %457 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.3)
  ret void

458:                                              ; preds = %328, %341, %351, %300, %302, %318, %10, %51, %14, %145, %118, %116, %451, %442, %439, %421, %400, %393, %391, %380, %377, %371, %359, %267, %258, %256, %233, %216, %171, %167, %149, %122, %104, %100, %88, %94, %75, %71, %19
  %459 = phi { ptr, i32 } [ %452, %451 ], [ %443, %442 ], [ %146, %145 ], [ %440, %439 ], [ %422, %421 ], [ %20, %19 ], [ %62, %71 ], [ %101, %100 ], [ %89, %88 ], [ %95, %94 ], [ %76, %75 ], [ %401, %400 ], [ %105, %104 ], [ %117, %116 ], [ %123, %122 ], [ %158, %167 ], [ %150, %149 ], [ %172, %171 ], [ %217, %216 ], [ %268, %267 ], [ %260, %258 ], [ %257, %256 ], [ %220, %233 ], [ %52, %51 ], [ %304, %302 ], [ %360, %359 ], [ %378, %377 ], [ %363, %371 ], [ %394, %393 ], [ %392, %391 ], [ %381, %380 ], [ %119, %118 ], [ %11, %10 ], [ %15, %14 ], [ %301, %300 ], [ %319, %318 ], [ %329, %328 ], [ %352, %351 ], [ %342, %341 ]
  %460 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.3)
  resume { ptr, i32 } %459

461:                                              ; preds = %145, %116, %32
  %462 = landingpad { ptr, i32 }
          catch ptr null
  %463 = extractvalue { ptr, i32 } %462, 0
  call void @__clang_call_terminate(ptr %463) #32
  unreachable

464:                                              ; preds = %389, %361, %169, %147, %138, %129, %30
  unreachable
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #3

; Function Attrs: nounwind
declare void @_ZSt17current_exceptionv(ptr dead_on_unwind writable sret(%"class.std::__exception_ptr::exception_ptr") align 8) local_unnamed_addr #1

declare i32 @__gxx_personality_v0(...)

; Function Attrs: nofree nounwind
declare noundef i32 @fflush(ptr noundef captures(none)) local_unnamed_addr #5

; Function Attrs: nofree noreturn
declare void @_Exit(i32 noundef) local_unnamed_addr #6

; Function Attrs: noreturn
declare void @pthread_exit(ptr noundef) local_unnamed_addr #7

; Function Attrs: noreturn
declare void @longjmp(ptr noundef, i32 noundef) local_unnamed_addr #7

; Function Attrs: nounwind
declare void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8)) local_unnamed_addr #1

; Function Attrs: mustprogress norecurse sspstrong uwtable
define internal fastcc void @_ZL4leafi(i32 noundef range(i32 0, 2) %0) unnamed_addr #0 personality ptr @__gxx_personality_v0 {
  %2 = icmp eq i32 %0, 0
  br i1 %2, label %8, label %3

3:                                                ; preds = %1
  %4 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %4, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %4, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %10 unwind label %5

5:                                                ; preds = %3
  %6 = landingpad { ptr, i32 }
          cleanup
  %7 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  resume { ptr, i32 } %6

8:                                                ; preds = %1
  %9 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  ret void

10:                                               ; preds = %3
  unreachable
}

; Function Attrs: cold mustprogress norecurse noreturn sspstrong uwtable
define internal fastcc void @_ZL7rethrowv() unnamed_addr #8 personality ptr @__gxx_personality_v0 {
  %1 = tail call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 1, ptr %1, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %1, ptr nonnull @_ZTIi, ptr null) #30
          to label %16 unwind label %2

2:                                                ; preds = %0
  %3 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %4 = extractvalue { ptr, i32 } %3, 1
  %5 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %6 = icmp eq i32 %4, %5
  br i1 %6, label %7, label %13

7:                                                ; preds = %2
  %8 = extractvalue { ptr, i32 } %3, 0
  %9 = tail call ptr @__cxa_begin_catch(ptr %8) #28
  %10 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.18)
  invoke void @__cxa_rethrow() #30
          to label %16 unwind label %11

11:                                               ; preds = %7
  %12 = landingpad { ptr, i32 }
          cleanup
  tail call void @__cxa_end_catch() #28
  br label %13

13:                                               ; preds = %11, %2
  %14 = phi { ptr, i32 } [ %12, %11 ], [ %3, %2 ]
  %15 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.17)
  resume { ptr, i32 } %14

16:                                               ; preds = %7, %0
  unreachable
}

; Function Attrs: nofree nosync nounwind memory(none)
declare i32 @llvm.eh.typeid.for.p0(ptr) #9

declare ptr @__cxa_begin_catch(ptr) local_unnamed_addr

declare void @__cxa_end_catch() local_unnamed_addr

declare ptr @__cxa_allocate_exception(i64) local_unnamed_addr

; Function Attrs: cold noreturn
declare void @__cxa_throw(ptr, ptr, ptr) local_unnamed_addr #10

; Function Attrs: mustprogress sspstrong uwtable
define linkonce_odr dso_local void @_ZN1TD2Ev(ptr noundef nonnull align 1 dereferenceable(1) %0) unnamed_addr #11 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = tail call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 3, ptr %2, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %2, ptr nonnull @_ZTIi, ptr null) #30
          to label %6 unwind label %3

3:                                                ; preds = %1
  %4 = landingpad { ptr, i32 }
          cleanup
  %5 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.19)
  resume { ptr, i32 } %4

6:                                                ; preds = %1
  unreachable
}

; Function Attrs: noinline noreturn nounwind sspstrong uwtable
define linkonce_odr hidden void @__clang_call_terminate(ptr noundef %0) local_unnamed_addr #12 comdat {
  %2 = tail call ptr @__cxa_begin_catch(ptr %0) #28
  tail call void @_ZSt9terminatev() #32
  unreachable
}

; Function Attrs: cold nofree noreturn
declare void @_ZSt9terminatev() local_unnamed_addr #13

; Function Attrs: mustprogress norecurse sspstrong uwtable
define internal fastcc void @_ZL4deepv() unnamed_addr #0 personality ptr @__gxx_personality_v0 {
  invoke void @longjmp(ptr noundef nonnull @_ZL2jb, i32 noundef 1) #30
          to label %1 unwind label %2

1:                                                ; preds = %0
  unreachable

2:                                                ; preds = %0
  %3 = landingpad { ptr, i32 }
          catch ptr null
  %4 = extractvalue { ptr, i32 } %3, 0
  %5 = tail call ptr @__cxa_begin_catch(ptr %4) #28
  %6 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.20)
  tail call void @__cxa_end_catch()
  ret void
}

; Function Attrs: mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZSt18make_exception_ptrIiENSt15__exception_ptr13exception_ptrET_(ptr dead_on_unwind noalias writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %0, i32 noundef %1) local_unnamed_addr #14 comdat {
  %3 = tail call ptr @__cxa_allocate_exception(i64 noundef 4) #28
  %4 = tail call ptr @__cxa_init_primary_exception(ptr noundef %3, ptr noundef nonnull @_ZTIi, ptr noundef nonnull @_ZNSt15__exception_ptr12__dest_thunkIiEEvPv) #28
  store i32 %1, ptr %3, align 4, !tbaa !10
  tail call void @_ZNSt15__exception_ptr13exception_ptrC1EPv(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull %3) #28
  ret void
}

; Function Attrs: noreturn
declare void @_ZSt17rethrow_exceptionNSt15__exception_ptr13exception_ptrE(ptr noundef align 8) local_unnamed_addr #7

; Function Attrs: cold mustprogress norecurse noreturn nounwind sspstrong uwtable
define internal fastcc void @_ZL5belowv() unnamed_addr #15 personality ptr @__gxx_personality_v0 {
  %1 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %1, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %1, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %6 unwind label %2

2:                                                ; preds = %0
  %3 = landingpad { ptr, i32 }
          catch ptr null
  %4 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %5 = extractvalue { ptr, i32 } %3, 0
  tail call void @__clang_call_terminate(ptr %5) #32
  unreachable

6:                                                ; preds = %0
  unreachable
}

declare void @__cxa_rethrow() local_unnamed_addr

; Function Attrs: cold mustprogress norecurse nounwind sspstrong uwtable
define internal fastcc void @_ZZL3oneiEN1SD2Ev() unnamed_addr #16 align 2 personality ptr @__gxx_personality_v0 {
  %1 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %1, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %1, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %9 unwind label %2

2:                                                ; preds = %0
  %3 = landingpad { ptr, i32 }
          catch ptr @_ZTI1B
          catch ptr null
  %4 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %5 = extractvalue { ptr, i32 } %3, 0
  %6 = extractvalue { ptr, i32 } %3, 1
  %7 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %8 = icmp eq i32 %6, %7
  br i1 %8, label %10, label %17

9:                                                ; preds = %0
  unreachable

10:                                               ; preds = %2
  %11 = tail call ptr @__cxa_begin_catch(ptr %5) #28
  %12 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.23)
  invoke void @__cxa_end_catch()
          to label %13 unwind label %14

13:                                               ; preds = %10
  ret void

14:                                               ; preds = %10
  %15 = landingpad { ptr, i32 }
          catch ptr null
  %16 = extractvalue { ptr, i32 } %15, 0
  tail call void @__clang_call_terminate(ptr %16) #32
  unreachable

17:                                               ; preds = %2
  tail call void @__clang_call_terminate(ptr %5) #32
  unreachable
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) local_unnamed_addr #17

; Function Attrs: cold mustprogress sspstrong uwtable
define internal noalias noundef ptr @_ZL3runPv(ptr nofree readnone captures(none) %0) #18 personality ptr @__gxx_personality_v0 {
  %2 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %2, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %2, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %9 unwind label %3

3:                                                ; preds = %1
  %4 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %5 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %6 = extractvalue { ptr, i32 } %4, 1
  %7 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %8 = icmp eq i32 %6, %7
  br i1 %8, label %10, label %15

9:                                                ; preds = %1
  unreachable

10:                                               ; preds = %3
  %11 = extractvalue { ptr, i32 } %4, 0
  %12 = tail call ptr @__cxa_begin_catch(ptr %11) #28
  %13 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4)
  tail call void @__cxa_end_catch() #28
  %14 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.28)
  ret ptr null

15:                                               ; preds = %3
  %16 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.28)
  resume { ptr, i32 } %4
}

declare i32 @pthread_join(i64 noundef, ptr noundef) local_unnamed_addr #17

; Function Attrs: cold mustprogress norecurse sspstrong uwtable
define internal fastcc void @_ZL4intsi() unnamed_addr #19 personality ptr @__gxx_personality_v0 {
  %1 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %1, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %1, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %8 unwind label %2

2:                                                ; preds = %0
  %3 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %4 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %5 = extractvalue { ptr, i32 } %3, 1
  %6 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %7 = icmp eq i32 %5, %6
  br i1 %7, label %9, label %14

8:                                                ; preds = %0
  unreachable

9:                                                ; preds = %2
  %10 = extractvalue { ptr, i32 } %3, 0
  %11 = tail call ptr @__cxa_begin_catch(ptr %10) #28
  %12 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.9)
  tail call void @__cxa_end_catch() #28
  %13 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.29)
  ret void

14:                                               ; preds = %2
  %15 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.29)
  resume { ptr, i32 } %3
}

; Function Attrs: nofree
declare i32 @atexit(ptr noundef) local_unnamed_addr #20

; Function Attrs: cold mustprogress noreturn sspstrong uwtable
define internal void @_ZL2atv() #21 personality ptr @__gxx_personality_v0 {
  %1 = tail call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 2, ptr %1, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %1, ptr nonnull @_ZTIi, ptr null) #30
          to label %5 unwind label %2

2:                                                ; preds = %0
  %3 = landingpad { ptr, i32 }
          cleanup
  %4 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.30)
  resume { ptr, i32 } %3

5:                                                ; preds = %0
  unreachable
}

; Function Attrs: nofree noreturn
declare void @exit(i32 noundef) local_unnamed_addr #6

; Function Attrs: cold mustprogress norecurse sspstrong uwtable
define internal fastcc noundef i32 @_ZL4loopi() unnamed_addr #19 personality ptr @__gxx_personality_v0 {
  %1 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.31)
  %2 = tail call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 1, ptr %2, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %2, ptr nonnull @_ZTIi, ptr null) #30
          to label %29 unwind label %3

3:                                                ; preds = %0
  %4 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %5 = extractvalue { ptr, i32 } %4, 1
  %6 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.31)
  %7 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %8 = icmp eq i32 %5, %7
  br i1 %8, label %9, label %27

9:                                                ; preds = %3
  %10 = extractvalue { ptr, i32 } %4, 0
  %11 = tail call ptr @__cxa_begin_catch(ptr %10) #28
  %12 = load i32, ptr %11, align 4, !tbaa !10
  tail call void @__cxa_end_catch() #28
  %13 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.31)
  %14 = tail call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 3, ptr %14, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %14, ptr nonnull @_ZTIi, ptr null) #30
          to label %29 unwind label %15

15:                                               ; preds = %9
  %16 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %17 = extractvalue { ptr, i32 } %16, 1
  %18 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.31)
  %19 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %20 = icmp eq i32 %17, %19
  br i1 %20, label %21, label %27

21:                                               ; preds = %15
  %22 = extractvalue { ptr, i32 } %16, 0
  %23 = tail call ptr @__cxa_begin_catch(ptr %22) #28
  %24 = load i32, ptr %23, align 4, !tbaa !10
  tail call void @__cxa_end_catch() #28
  %25 = add nsw i32 %12, 20
  %26 = add nsw i32 %24, %25
  ret i32 %26

27:                                               ; preds = %15, %3
  %28 = phi { ptr, i32 } [ %16, %15 ], [ %4, %3 ]
  resume { ptr, i32 } %28

29:                                               ; preds = %9, %0
  unreachable
}

; Function Attrs: mustprogress norecurse sspstrong uwtable
define internal fastcc void @_ZL3twoi(i32 noundef range(i32 0, 2) %0) unnamed_addr #0 personality ptr @__gxx_personality_v0 {
  %2 = icmp eq i32 %0, 0
  br i1 %2, label %23, label %3

3:                                                ; preds = %1
  %4 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %4, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %4, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %12 unwind label %5

5:                                                ; preds = %3
  %6 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %7 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %8 = extractvalue { ptr, i32 } %6, 0
  %9 = extractvalue { ptr, i32 } %6, 1
  %10 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %11 = icmp eq i32 %9, %10
  br i1 %11, label %13, label %26

12:                                               ; preds = %3
  unreachable

13:                                               ; preds = %5
  %14 = tail call ptr @__cxa_begin_catch(ptr %8) #28
  %15 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.9)
  tail call void @__cxa_end_catch() #28
  %16 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %16, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %16, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %22 unwind label %17

17:                                               ; preds = %13
  %18 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %19 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %20 = extractvalue { ptr, i32 } %18, 0
  %21 = extractvalue { ptr, i32 } %18, 1
  br label %26

22:                                               ; preds = %13
  unreachable

23:                                               ; preds = %1
  %24 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %25 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  br label %35

26:                                               ; preds = %17, %5
  %27 = phi i32 [ %21, %17 ], [ %9, %5 ]
  %28 = phi ptr [ %20, %17 ], [ %8, %5 ]
  %29 = phi { ptr, i32 } [ %18, %17 ], [ %6, %5 ]
  %30 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTI1B) #28
  %31 = icmp eq i32 %27, %30
  br i1 %31, label %32, label %36

32:                                               ; preds = %26
  %33 = tail call ptr @__cxa_begin_catch(ptr %28) #28
  %34 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6)
  tail call void @__cxa_end_catch()
  br label %35

35:                                               ; preds = %23, %32
  ret void

36:                                               ; preds = %26
  resume { ptr, i32 } %29
}

; Function Attrs: inlinehint mustprogress noreturn sspstrong uwtable
define linkonce_odr dso_local void @_ZSt17throw_with_nestedISt13runtime_errorEvOT_(ptr noundef nonnull align 8 dereferenceable(16) %0) local_unnamed_addr #22 comdat personality ptr @__gxx_personality_v0 {
  %2 = tail call ptr @__cxa_allocate_exception(i64 32) #28
  tail call void @_ZNSt17_Nested_exceptionISt13runtime_errorEC2EOS0_(ptr noundef nonnull align 8 dereferenceable(32) %2, ptr noundef nonnull align 8 dereferenceable(16) %0)
  tail call void @__cxa_throw(ptr nonnull %2, ptr nonnull @_ZTISt17_Nested_exceptionISt13runtime_errorE, ptr nonnull @_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev) #30
  unreachable
}

declare void @_ZNSt13runtime_errorC1EPKc(ptr noundef nonnull align 8 dereferenceable(16), ptr noundef) unnamed_addr #17

; Function Attrs: nounwind
declare void @_ZNSt13runtime_errorD1Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16)) unnamed_addr #1

; Function Attrs: mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZN1BD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #14 comdat align 2 {
  ret void
}

; Function Attrs: inlinehint mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZN1CD0Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #23 comdat align 2 {
  tail call void @_ZdlPvm(ptr noundef nonnull %0, i64 noundef 8) #33
  ret void
}

; Function Attrs: nobuiltin nounwind
declare void @_ZdlPvm(ptr noundef, i64 noundef) local_unnamed_addr #24

; Function Attrs: nounwind
declare ptr @__cxa_init_primary_exception(ptr noundef, ptr noundef, ptr noundef) local_unnamed_addr #1

; Function Attrs: inlinehint mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt15__exception_ptr12__dest_thunkIiEEvPv(ptr noundef %0) #23 comdat {
  ret void
}

; Function Attrs: nounwind
declare void @_ZNSt15__exception_ptr13exception_ptrC1EPv(ptr noundef nonnull align 8 dereferenceable(8), ptr noundef) unnamed_addr #1

; Function Attrs: nounwind
declare void @_ZNSt15__exception_ptr13exception_ptr9_M_addrefEv(ptr noundef nonnull align 8 dereferenceable(8)) local_unnamed_addr #1

; Function Attrs: nobuiltin allocsize(0)
declare noalias noundef nonnull ptr @_Znwm(i64 noundef) local_unnamed_addr #25

; Function Attrs: mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt17_Nested_exceptionISt13runtime_errorEC2EOS0_(ptr noundef nonnull align 8 dereferenceable(32) %0, ptr noundef nonnull align 8 dereferenceable(16) %1) unnamed_addr #14 comdat align 2 {
  tail call void @_ZNSt13runtime_errorC2EOS_(ptr noundef nonnull align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(16) %1) #28
  %3 = getelementptr inbounds nuw i8, ptr %0, i64 16
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTVSt16nested_exception, i64 16), ptr %3, align 8, !tbaa !18
  %4 = getelementptr inbounds nuw i8, ptr %0, i64 24
  tail call void @_ZSt17current_exceptionv(ptr dead_on_unwind nonnull writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %4) #28
  store ptr getelementptr inbounds nuw inrange(-16, 24) (i8, ptr @_ZTVSt17_Nested_exceptionISt13runtime_errorE, i64 16), ptr %0, align 8, !tbaa !18
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTVSt17_Nested_exceptionISt13runtime_errorE, i64 56), ptr %3, align 8, !tbaa !18
  ret void
}

; Function Attrs: inlinehint mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev(ptr noundef nonnull align 8 dead_on_return(32) dereferenceable(32) %0) unnamed_addr #23 comdat align 2 {
  %2 = getelementptr inbounds nuw i8, ptr %0, i64 16
  tail call void @_ZNSt16nested_exceptionD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %2) #28
  tail call void @_ZNSt13runtime_errorD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %0) #28
  ret void
}

; Function Attrs: nounwind
declare void @_ZNSt13runtime_errorC2EOS_(ptr noundef nonnull align 8 dereferenceable(16), ptr noundef nonnull align 8 dereferenceable(16)) unnamed_addr #1

; Function Attrs: inlinehint mustprogress nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt17_Nested_exceptionISt13runtime_errorED0Ev(ptr noundef nonnull align 8 dereferenceable(32) %0) unnamed_addr #23 comdat align 2 {
  %2 = getelementptr inbounds nuw i8, ptr %0, i64 16
  tail call void @_ZNSt16nested_exceptionD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %2) #28
  tail call void @_ZNSt13runtime_errorD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(32) %0) #28
  tail call void @_ZdlPvm(ptr noundef nonnull %0, i64 noundef 32) #33
  ret void
}

; Function Attrs: nounwind
declare noundef ptr @_ZNKSt13runtime_error4whatEv(ptr noundef nonnull align 8 dereferenceable(16)) unnamed_addr #1

; Function Attrs: inlinehint nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED1Ev(ptr noundef %0) unnamed_addr #26 comdat align 2 {
  %2 = getelementptr inbounds i8, ptr %0, i64 -16
  tail call void @_ZNSt16nested_exceptionD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %0) #28
  tail call void @_ZNSt13runtime_errorD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(32) %2) #28
  ret void
}

; Function Attrs: inlinehint nounwind sspstrong uwtable
define linkonce_odr dso_local void @_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED0Ev(ptr noundef %0) unnamed_addr #26 comdat align 2 {
  %2 = getelementptr inbounds i8, ptr %0, i64 -16
  tail call void @_ZNSt16nested_exceptionD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %0) #28
  tail call void @_ZNSt13runtime_errorD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(32) %2) #28
  tail call void @_ZdlPvm(ptr noundef nonnull align 8 dereferenceable(32) %2, i64 noundef 32) #33
  ret void
}

; Function Attrs: nounwind
declare void @_ZNSt16nested_exceptionD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16)) unnamed_addr #1

; Function Attrs: nounwind
declare void @_ZNSt13runtime_errorD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16)) unnamed_addr #1

; Function Attrs: nofree nounwind
declare noundef i32 @putchar(i32 noundef) local_unnamed_addr #27

; Function Attrs: mustprogress sspstrong uwtable
define internal void @_ZL3genv.resume(ptr nofree noundef nonnull align 8 captures(none) dereferenceable(24) %0) #11 personality ptr @__gxx_personality_v0 {
  %2 = getelementptr inbounds nuw i8, ptr %0, i64 17
  %3 = load i2, ptr %2, align 1
  switch i2 %3, label %38 [
    i2 0, label %31
    i2 1, label %4
    i2 -2, label %16
  ]

4:                                                ; preds = %1
  %5 = tail call ptr @__cxa_allocate_exception(i64 4) #28
  store i32 8, ptr %5, align 16, !tbaa !10
  invoke void @__cxa_throw(ptr nonnull %5, ptr nonnull @_ZTIi, ptr null) #30
          to label %37 unwind label %6

6:                                                ; preds = %4
  %7 = landingpad { ptr, i32 }
          catch ptr @_ZTIi
          catch ptr null
  %8 = extractvalue { ptr, i32 } %7, 0
  %9 = extractvalue { ptr, i32 } %7, 1
  %10 = tail call i32 @llvm.eh.typeid.for.p0(ptr nonnull @_ZTIi) #28
  %11 = icmp eq i32 %9, %10
  br i1 %11, label %12, label %23

12:                                               ; preds = %6
  %13 = tail call ptr @__cxa_begin_catch(ptr %8) #28
  %14 = load i32, ptr %13, align 4, !tbaa !10
  %15 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.26, i32 noundef %14)
  tail call void @__cxa_end_catch() #28
  br label %31

16:                                               ; preds = %1
  %17 = tail call ptr @__cxa_allocate_exception(i64 8) #28
  store ptr getelementptr inbounds nuw inrange(-16, 16) (i8, ptr @_ZTV1C, i64 16), ptr %17, align 8, !tbaa !18
  invoke void @__cxa_throw(ptr nonnull %17, ptr nonnull @_ZTI1C, ptr nonnull @_ZN1BD2Ev) #30
          to label %22 unwind label %18

18:                                               ; preds = %16
  %19 = landingpad { ptr, i32 }
          catch ptr null
  %20 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.16)
  %21 = extractvalue { ptr, i32 } %19, 0
  br label %23

22:                                               ; preds = %16
  unreachable

23:                                               ; preds = %6, %18
  %24 = phi ptr [ %21, %18 ], [ %8, %6 ]
  %25 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.25)
  %26 = tail call ptr @__cxa_begin_catch(ptr %24) #28
  %27 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.27)
  invoke void @__cxa_rethrow() #30
          to label %28 unwind label %29

28:                                               ; preds = %23
  unreachable

29:                                               ; preds = %23
  %30 = landingpad { ptr, i32 }
          cleanup
  invoke void @__cxa_end_catch()
          to label %33 unwind label %34

31:                                               ; preds = %1, %12
  %32 = phi i2 [ -2, %12 ], [ 1, %1 ]
  store i2 %32, ptr %2, align 1
  ret void

33:                                               ; preds = %29
  store ptr null, ptr %0, align 8
  store i2 -1, ptr %2, align 1
  resume { ptr, i32 } %30

34:                                               ; preds = %29
  %35 = landingpad { ptr, i32 }
          catch ptr null
  %36 = extractvalue { ptr, i32 } %35, 0
  tail call void @__clang_call_terminate(ptr %36) #32
  unreachable

37:                                               ; preds = %4
  unreachable

38:                                               ; preds = %1
  unreachable
}

; Function Attrs: mustprogress nounwind sspstrong uwtable
define internal void @_ZL3genv.destroy(ptr nofree noundef nonnull readonly align 8 captures(address) dereferenceable(24) %0) #14 personality ptr @__gxx_personality_v0 {
  %2 = getelementptr inbounds nuw i8, ptr %0, i64 17
  %3 = load i2, ptr %2, align 1
  %4 = add i2 %3, -1
  %5 = icmp sgt i2 %4, -1
  br i1 %5, label %6, label %8

6:                                                ; preds = %1
  %7 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.21, ptr noundef nonnull @.str.25)
  br label %8

8:                                                ; preds = %6, %1
  tail call void @_ZdlPvm(ptr noundef nonnull %0, i64 noundef 24) #28
  ret void
}

attributes #0 = { mustprogress norecurse sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { mustprogress noreturn sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #4 = { returns_twice "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { nofree nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { nofree noreturn "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { noreturn "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #8 = { cold mustprogress norecurse noreturn sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #9 = { nofree nosync nounwind memory(none) }
attributes #10 = { cold noreturn }
attributes #11 = { mustprogress sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #12 = { noinline noreturn nounwind sspstrong uwtable "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #13 = { cold nofree noreturn }
attributes #14 = { mustprogress nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #15 = { cold mustprogress norecurse noreturn nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #16 = { cold mustprogress norecurse nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #17 = { "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #18 = { cold mustprogress sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #19 = { cold mustprogress norecurse sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #20 = { nofree "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #21 = { cold mustprogress noreturn sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #22 = { inlinehint mustprogress noreturn sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #23 = { inlinehint mustprogress nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #24 = { nobuiltin nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #25 = { nobuiltin allocsize(0) "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #26 = { inlinehint nounwind sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #27 = { nofree nounwind }
attributes #28 = { nounwind }
attributes #29 = { returns_twice }
attributes #30 = { noreturn }
attributes #31 = { allocsize(0) }
attributes #32 = { noreturn nounwind }
attributes #33 = { builtin nounwind }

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
!10 = !{!7, !7, i64 0}
!11 = distinct !{!11, !12}
!12 = !{!"llvm.loop.mustprogress"}
!13 = !{!14, !15, i64 0}
!14 = !{!"_ZTSNSt15__exception_ptr13exception_ptrE", !15, i64 0}
!15 = !{!"any pointer", !8, i64 0}
!16 = !{!17, !17, i64 0}
!17 = !{!"p1 _ZTS8_IO_FILE", !15, i64 0}
!18 = !{!19, !19, i64 0}
!19 = !{!"vtable pointer", !9, i64 0}
!20 = distinct !{null}
!21 = distinct !{null}
!22 = !{!23, !23, i64 0}
!23 = !{!"long", !8, i64 0}
