; eh-search-1224: test/core/kernel/llvm-rt-search.cpp (what an exception leaves when nothing takes it, and when something does) by clang 23.1.5 (-std=c++20 -O0), its path and
; target lines cut; linked with C++'s lowered runtime (bin/core-kernel llvm-native --runtime). The lines are clang's own program's, and g++ 15.2's.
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
%struct.D = type { ptr }
%struct.T = type { i8 }
%struct.S = type { i8 }
%struct.co = type { %"struct.std::__n4861::coroutine_handle" }
%"struct.std::__n4861::coroutine_handle" = type { ptr }
%"class.std::runtime_error" = type { %"class.std::exception", %"struct.std::__cow_string" }
%"class.std::exception" = type { ptr }
%"struct.std::__cow_string" = type { %union.anon }
%union.anon = type { ptr }
%"struct.std::__n4861::suspend_always" = type { i8 }
%"struct.std::__n4861::coroutine_handle.0" = type { ptr }
%"class.std::nested_exception" = type { ptr, %"class.std::__exception_ptr::exception_ptr" }

$_ZNSt15__exception_ptreqERKNS_13exception_ptrES2_ = comdat any

$_ZNSt15__exception_ptr13exception_ptrC2EDn = comdat any

$_ZNSt15__exception_ptr13exception_ptrD2Ev = comdat any

$_ZN1TD2Ev = comdat any

$__clang_call_terminate = comdat any

$_ZSt18make_exception_ptrIiENSt15__exception_ptr13exception_ptrET_ = comdat any

$_ZNSt15__exception_ptr13exception_ptrC2ERKS0_ = comdat any

$_ZN1DD2Ev = comdat any

$_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE6resumeEv = comdat any

$_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE7destroyEv = comdat any

$_ZSt17throw_with_nestedISt13runtime_errorEvOT_ = comdat any

$_ZN1CC2Ev = comdat any

$_ZN1CD2Ev = comdat any

$_ZN1BC2Ev = comdat any

$_ZN1CD0Ev = comdat any

$_ZN1BD2Ev = comdat any

$_ZN1BD0Ev = comdat any

$_ZNSt15__exception_ptr12__dest_thunkIiEEvPv = comdat any

$_ZN2co12promise_type17get_return_objectEv = comdat any

$_ZN2co12promise_type15initial_suspendEv = comdat any

$_ZNKSt7__n486114suspend_always11await_readyEv = comdat any

$_ZNKSt7__n486114suspend_always13await_suspendENS_16coroutine_handleIvEE = comdat any

$_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_addressEPv = comdat any

$_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEEcvNS0_IvEEEv = comdat any

$_ZNKSt7__n486114suspend_always12await_resumeEv = comdat any

$_ZN2co12promise_type11return_voidEv = comdat any

$_ZN2co12promise_type19unhandled_exceptionEv = comdat any

$_ZN2co12promise_type13final_suspendEv = comdat any

$_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_promiseERS2_ = comdat any

$_ZNSt7__n486116coroutine_handleIN2co12promise_typeEEC2Ev = comdat any

$_ZNSt7__n486116coroutine_handleIvE12from_addressEPv = comdat any

$_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE7addressEv = comdat any

$_ZNSt7__n486116coroutine_handleIvEC2Ev = comdat any

$_ZNSt17_Nested_exceptionISt13runtime_errorEC2EOS0_ = comdat any

$_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev = comdat any

$_ZNSt16nested_exceptionC2Ev = comdat any

$_ZNSt17_Nested_exceptionISt13runtime_errorED0Ev = comdat any

$_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED1Ev = comdat any

$_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED0Ev = comdat any

$_ZTI1B = comdat any

$_ZTS1B = comdat any

$_ZTI1C = comdat any

$_ZTS1C = comdat any

$_ZTV1C = comdat any

$_ZTV1B = comdat any

$_ZTISt17_Nested_exceptionISt13runtime_errorE = comdat any

$_ZTSSt17_Nested_exceptionISt13runtime_errorE = comdat any

$_ZTVSt17_Nested_exceptionISt13runtime_errorE = comdat any

@_ZL3top = internal global [1 x %struct.__jmp_buf_tag] zeroinitializer, align 16
@.str = private unnamed_addr constant [4 x i8] c"%d:\00", align 1
@.str.1 = private unnamed_addr constant [2 x i8] c"\0A\00", align 1
@.str.2 = private unnamed_addr constant [13 x i8] c" handler %d\0A\00", align 1
@_ZL4last = internal global i8 0, align 1
@stdout = external constant ptr, align 8
@_ZL6thread = internal global i8 0, align 1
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
@_ZTV1C = linkonce_odr dso_local constant { [4 x ptr] } { [4 x ptr] [ptr null, ptr @_ZTI1C, ptr @_ZN1CD2Ev, ptr @_ZN1CD0Ev] }, comdat, align 8
@_ZTV1B = linkonce_odr dso_local constant { [4 x ptr] } { [4 x ptr] [ptr null, ptr @_ZTI1B, ptr @_ZN1BD2Ev, ptr @_ZN1BD0Ev] }, comdat, align 8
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

; Function Attrs: mustprogress noinline norecurse optnone sspstrong uwtable
define dso_local noundef i32 @main() #0 {
  %1 = alloca i32, align 4
  %2 = alloca i32, align 4
  store i32 0, ptr %1, align 4
  %3 = call noundef ptr @_ZSt13set_terminatePFvvE(ptr noundef @_ZL1hv) #16
  store volatile i32 0, ptr %2, align 4
  br label %4

4:                                                ; preds = %16, %0
  %5 = load volatile i32, ptr %2, align 4
  %6 = icmp slt i32 %5, 23
  br i1 %6, label %7, label %19

7:                                                ; preds = %4
  %8 = call i32 @setjmp(ptr noundef @_ZL3top) #17
  %9 = icmp ne i32 %8, 0
  br i1 %9, label %15, label %10

10:                                               ; preds = %7
  %11 = load volatile i32, ptr %2, align 4
  %12 = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %11)
  %13 = load volatile i32, ptr %2, align 4
  call void @_ZL3onei(i32 noundef %13)
  %14 = call i32 (ptr, ...) @printf(ptr noundef @.str.1)
  br label %15

15:                                               ; preds = %10, %7
  br label %16

16:                                               ; preds = %15
  %17 = load volatile i32, ptr %2, align 4
  %18 = add nsw i32 %17, 1
  store volatile i32 %18, ptr %2, align 4
  br label %4, !llvm.loop !6

19:                                               ; preds = %4
  %20 = load i32, ptr %1, align 4
  ret i32 %20
}

; Function Attrs: nounwind
declare noundef ptr @_ZSt13set_terminatePFvvE(ptr noundef) #1

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL1hv() #2 personality ptr @__gxx_personality_v0 {
  %1 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %2 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %3 = alloca ptr, align 8
  %4 = alloca i32, align 4
  call void @_ZSt17current_exceptionv(ptr dead_on_unwind writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %1) #16
  call void @_ZNSt15__exception_ptr13exception_ptrC2EDn(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr null) #16
  %5 = call noundef zeroext i1 @_ZNSt15__exception_ptreqERKNS_13exception_ptrES2_(ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 8 dereferenceable(8) %2) #16
  %6 = xor i1 %5, true
  %7 = zext i1 %6 to i32
  %8 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.2, i32 noundef %7)
          to label %9 unwind label %15

9:                                                ; preds = %0
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %2) #16
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %1) #16
  %10 = load i8, ptr @_ZL4last, align 1
  %11 = icmp ne i8 %10, 0
  br i1 %11, label %12, label %19

12:                                               ; preds = %9
  %13 = load ptr, ptr @stdout, align 8
  %14 = call i32 @fflush(ptr noundef %13)
  call void @_Exit(i32 noundef 7) #18
  unreachable

15:                                               ; preds = %0
  %16 = landingpad { ptr, i32 }
          cleanup
  %17 = extractvalue { ptr, i32 } %16, 0
  store ptr %17, ptr %3, align 8
  %18 = extractvalue { ptr, i32 } %16, 1
  store i32 %18, ptr %4, align 4
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %2) #16
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %1) #16
  br label %24

19:                                               ; preds = %9
  %20 = load i8, ptr @_ZL6thread, align 1
  %21 = icmp ne i8 %20, 0
  br i1 %21, label %22, label %23

22:                                               ; preds = %19
  call void @pthread_exit(ptr noundef null) #18
  unreachable

23:                                               ; preds = %19
  call void @longjmp(ptr noundef @_ZL3top, i32 noundef 1) #18
  unreachable

24:                                               ; preds = %15
  %25 = load ptr, ptr %3, align 8
  %26 = load i32, ptr %4, align 4
  %27 = insertvalue { ptr, i32 } poison, ptr %25, 0
  %28 = insertvalue { ptr, i32 } %27, i32 %26, 1
  resume { ptr, i32 } %28
}

; Function Attrs: returns_twice
declare i32 @setjmp(ptr noundef) #3

declare i32 @printf(ptr noundef, ...) #4

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL3onei(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  %6 = alloca i32, align 4
  %7 = alloca i32, align 4
  %8 = alloca %struct.D, align 8
  %9 = alloca ptr, align 8
  %10 = alloca i32, align 4
  %11 = alloca i32, align 4
  %12 = alloca i32, align 4
  %13 = alloca %struct.D, align 8
  %14 = alloca ptr, align 8
  %15 = alloca i32, align 4
  %16 = alloca i32, align 4
  %17 = alloca %struct.D, align 8
  %18 = alloca ptr, align 8
  %19 = alloca i32, align 4
  %20 = alloca i32, align 4
  %21 = alloca %struct.D, align 8
  %22 = alloca ptr, align 8
  %23 = alloca i32, align 4
  %24 = alloca i32, align 4
  %25 = alloca i32, align 4
  %26 = alloca %struct.T, align 1
  %27 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %28 = alloca %struct.D, align 8
  %29 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %30 = alloca ptr, align 8
  %31 = alloca ptr, align 8
  %32 = alloca ptr, align 8
  %33 = alloca ptr, align 8
  %34 = alloca i32, align 4
  %35 = alloca i32, align 4
  %36 = alloca %struct.D, align 8
  %37 = alloca i32, align 4
  %38 = alloca %struct.S, align 1
  %39 = alloca i32, align 4
  %40 = alloca i32, align 4
  %41 = alloca %struct.D, align 8
  %42 = alloca ptr, align 8
  %43 = alloca ptr, align 8
  %44 = alloca ptr, align 8
  %45 = alloca %struct.co, align 8
  %46 = alloca ptr, align 8
  %47 = alloca %struct.co, align 8
  %48 = alloca i64, align 8
  %49 = alloca i32, align 4
  %50 = alloca ptr, align 8
  %51 = alloca ptr, align 8
  %52 = alloca %struct.D, align 8
  %53 = alloca i32, align 4
  %54 = alloca %"class.std::runtime_error", align 8
  %55 = alloca ptr, align 8
  %56 = alloca ptr, align 8
  store i32 %0, ptr %20, align 4
  %57 = getelementptr inbounds nuw %struct.D, ptr %21, i32 0, i32 0
  store ptr @.str.3, ptr %57, align 8
  %58 = load i32, ptr %20, align 4
  switch i32 %58, label %619 [
    i32 1, label %59
    i32 2, label %65
    i32 3, label %67
    i32 4, label %88
    i32 14, label %88
    i32 5, label %89
    i32 6, label %108
    i32 7, label %117
    i32 8, label %124
    i32 9, label %125
    i32 10, label %210
    i32 11, label %233
    i32 12, label %274
    i32 13, label %311
    i32 15, label %333
    i32 16, label %369
    i32 17, label %486
    i32 18, label %517
    i32 19, label %526
    i32 20, label %532
    i32 21, label %568
    i32 22, label %596
  ]

59:                                               ; preds = %1
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %60 unwind label %61

60:                                               ; preds = %59
  br label %684

61:                                               ; preds = %684, %676, %655, %651, %649, %624, %623, %621, %619, %596, %582, %560, %528, %526, %524, %523, %519, %517, %509, %507, %488, %486, %478, %420, %354, %352, %327, %225, %202, %160, %114, %112, %108, %100, %65, %59
  %62 = landingpad { ptr, i32 }
          cleanup
  %63 = extractvalue { ptr, i32 } %62, 0
  store ptr %63, ptr %22, align 8
  %64 = extractvalue { ptr, i32 } %62, 1
  store i32 %64, ptr %23, align 4
  br label %690

65:                                               ; preds = %1
  invoke void @_ZL7rethrowv()
          to label %66 unwind label %61

66:                                               ; preds = %65
  br label %684

67:                                               ; preds = %1
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %68 unwind label %69

68:                                               ; preds = %67
  br label %83

69:                                               ; preds = %67
  %70 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %71 = extractvalue { ptr, i32 } %70, 0
  store ptr %71, ptr %22, align 8
  %72 = extractvalue { ptr, i32 } %70, 1
  store i32 %72, ptr %23, align 4
  br label %73

73:                                               ; preds = %69
  %74 = load i32, ptr %23, align 4
  %75 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %76 = icmp eq i32 %74, %75
  br i1 %76, label %77, label %690

77:                                               ; preds = %73
  %78 = load ptr, ptr %22, align 8
  %79 = call ptr @__cxa_begin_catch(ptr %78) #16
  %80 = load i32, ptr %79, align 4
  store i32 %80, ptr %24, align 4
  %81 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %82 unwind label %84

82:                                               ; preds = %77
  call void @__cxa_end_catch() #16
  br label %83

83:                                               ; preds = %82, %68
  br label %684

84:                                               ; preds = %77
  %85 = landingpad { ptr, i32 }
          cleanup
  %86 = extractvalue { ptr, i32 } %85, 0
  store ptr %86, ptr %22, align 8
  %87 = extractvalue { ptr, i32 } %85, 1
  store i32 %87, ptr %23, align 4
  call void @__cxa_end_catch() #16
  br label %690

88:                                               ; preds = %1, %1
  store i32 1, ptr %25, align 4
  br label %687

89:                                               ; preds = %1
  %90 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 1, ptr %90, align 16
  invoke void @__cxa_throw(ptr %90, ptr @_ZTIi, ptr null) #18
          to label %699 unwind label %91

91:                                               ; preds = %89
  %92 = landingpad { ptr, i32 }
          catch ptr null
  %93 = extractvalue { ptr, i32 } %92, 0
  store ptr %93, ptr %22, align 8
  %94 = extractvalue { ptr, i32 } %92, 1
  store i32 %94, ptr %23, align 4
  invoke void @_ZN1TD2Ev(ptr noundef nonnull align 1 dereferenceable(1) %26)
          to label %95 unwind label %696

95:                                               ; preds = %91
  br label %96

96:                                               ; preds = %95
  %97 = load ptr, ptr %22, align 8
  %98 = call ptr @__cxa_begin_catch(ptr %97) #16
  %99 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %100 unwind label %103

100:                                              ; preds = %96
  invoke void @__cxa_end_catch()
          to label %101 unwind label %61

101:                                              ; preds = %100
  br label %102

102:                                              ; preds = %101
  br label %684

103:                                              ; preds = %96
  %104 = landingpad { ptr, i32 }
          cleanup
  %105 = extractvalue { ptr, i32 } %104, 0
  store ptr %105, ptr %22, align 8
  %106 = extractvalue { ptr, i32 } %104, 1
  store i32 %106, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %107 unwind label %696

107:                                              ; preds = %103
  br label %690

108:                                              ; preds = %1
  %109 = invoke i32 @setjmp(ptr noundef @_ZL2jb) #17
          to label %110 unwind label %61

110:                                              ; preds = %108
  %111 = icmp ne i32 %109, 0
  br i1 %111, label %114, label %112

112:                                              ; preds = %110
  invoke void @_ZL4deepv()
          to label %113 unwind label %61

113:                                              ; preds = %112
  br label %116

114:                                              ; preds = %110
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %115 unwind label %61

115:                                              ; preds = %114
  br label %116

116:                                              ; preds = %115, %113
  br label %684

117:                                              ; preds = %1
  call void @_ZSt18make_exception_ptrIiENSt15__exception_ptr13exception_ptrET_(ptr dead_on_unwind writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %27, i32 noundef 1) #16
  %118 = getelementptr inbounds nuw %struct.D, ptr %28, i32 0, i32 0
  store ptr @.str.5, ptr %118, align 8
  call void @_ZNSt15__exception_ptr13exception_ptrC2ERKS0_(ptr noundef nonnull align 8 dereferenceable(8) %29, ptr noundef nonnull align 8 dereferenceable(8) %27) #16
  invoke void @_ZSt17rethrow_exceptionNSt15__exception_ptr13exception_ptrE(ptr noundef align 8 %29) #18
          to label %119 unwind label %120

119:                                              ; preds = %117
  unreachable

120:                                              ; preds = %117
  %121 = landingpad { ptr, i32 }
          cleanup
  %122 = extractvalue { ptr, i32 } %121, 0
  store ptr %122, ptr %22, align 8
  %123 = extractvalue { ptr, i32 } %121, 1
  store i32 %123, ptr %23, align 4
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %29) #16
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %28) #16
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %27) #16
  br label %690

124:                                              ; preds = %1
  call void @_ZL5belowv() #16
  br label %684

125:                                              ; preds = %1
  store i32 2, ptr %12, align 4
  store ptr @.str.22, ptr %13, align 8
  %126 = load i32, ptr %12, align 4
  %127 = icmp eq i32 %126, 1
  br i1 %127, label %128, label %138

128:                                              ; preds = %125
  %129 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 1, ptr %129, align 16
  invoke void @__cxa_throw(ptr %129, ptr @_ZTIi, ptr null) #18
          to label %143 unwind label %130

130:                                              ; preds = %141, %128
  %131 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %132 = extractvalue { ptr, i32 } %131, 0
  store ptr %132, ptr %14, align 8
  %133 = extractvalue { ptr, i32 } %131, 1
  store i32 %133, ptr %15, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %13) #16
  %134 = load ptr, ptr %14, align 8
  %135 = load i32, ptr %15, align 4
  %136 = insertvalue { ptr, i32 } poison, ptr %134, 0
  %137 = insertvalue { ptr, i32 } %136, i32 %135, 1
  br label %148

138:                                              ; preds = %125
  %139 = load i32, ptr %12, align 4
  %140 = icmp eq i32 %139, 2
  br i1 %140, label %141, label %144

141:                                              ; preds = %138
  %142 = call ptr @__cxa_allocate_exception(i64 8) #16
  call void @llvm.memset.p0.i64(ptr align 16 %142, i8 0, i64 8, i1 false)
  call void @_ZN1CC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %142) #16
  invoke void @__cxa_throw(ptr %142, ptr @_ZTI1C, ptr @_ZN1CD2Ev) #18
          to label %143 unwind label %130

143:                                              ; preds = %141, %128
  unreachable

144:                                              ; preds = %138
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %13) #16
  br label %145

145:                                              ; preds = %144
  br label %162

146:                                              ; No predecessors!
  %147 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  br label %148

148:                                              ; preds = %130, %146
  %149 = phi { ptr, i32 } [ %147, %146 ], [ %137, %130 ]
  %150 = extractvalue { ptr, i32 } %149, 0
  store ptr %150, ptr %22, align 8
  %151 = extractvalue { ptr, i32 } %149, 1
  store i32 %151, ptr %23, align 4
  br label %152

152:                                              ; preds = %148
  %153 = load i32, ptr %23, align 4
  %154 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %155 = icmp eq i32 %153, %154
  br i1 %155, label %156, label %690

156:                                              ; preds = %152
  %157 = load ptr, ptr %22, align 8
  %158 = call ptr @__cxa_begin_catch(ptr %157) #16
  store ptr %158, ptr %30, align 8
  %159 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %160 unwind label %183

160:                                              ; preds = %156
  invoke void @__cxa_end_catch()
          to label %161 unwind label %61

161:                                              ; preds = %160
  br label %162

162:                                              ; preds = %161, %145
  store i32 1, ptr %16, align 4
  store ptr @.str.22, ptr %17, align 8
  %163 = load i32, ptr %16, align 4
  %164 = icmp eq i32 %163, 1
  br i1 %164, label %165, label %175

165:                                              ; preds = %162
  %166 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 1, ptr %166, align 16
  invoke void @__cxa_throw(ptr %166, ptr @_ZTIi, ptr null) #18
          to label %180 unwind label %167

167:                                              ; preds = %178, %165
  %168 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %169 = extractvalue { ptr, i32 } %168, 0
  store ptr %169, ptr %18, align 8
  %170 = extractvalue { ptr, i32 } %168, 1
  store i32 %170, ptr %19, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %17) #16
  %171 = load ptr, ptr %18, align 8
  %172 = load i32, ptr %19, align 4
  %173 = insertvalue { ptr, i32 } poison, ptr %171, 0
  %174 = insertvalue { ptr, i32 } %173, i32 %172, 1
  br label %190

175:                                              ; preds = %162
  %176 = load i32, ptr %16, align 4
  %177 = icmp eq i32 %176, 2
  br i1 %177, label %178, label %181

178:                                              ; preds = %175
  %179 = call ptr @__cxa_allocate_exception(i64 8) #16
  call void @llvm.memset.p0.i64(ptr align 16 %179, i8 0, i64 8, i1 false)
  call void @_ZN1CC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %179) #16
  invoke void @__cxa_throw(ptr %179, ptr @_ZTI1C, ptr @_ZN1CD2Ev) #18
          to label %180 unwind label %167

180:                                              ; preds = %178, %165
  unreachable

181:                                              ; preds = %175
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %17) #16
  br label %182

182:                                              ; preds = %181
  br label %204

183:                                              ; preds = %156
  %184 = landingpad { ptr, i32 }
          cleanup
  %185 = extractvalue { ptr, i32 } %184, 0
  store ptr %185, ptr %22, align 8
  %186 = extractvalue { ptr, i32 } %184, 1
  store i32 %186, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %187 unwind label %696

187:                                              ; preds = %183
  br label %690

188:                                              ; No predecessors!
  %189 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  br label %190

190:                                              ; preds = %167, %188
  %191 = phi { ptr, i32 } [ %189, %188 ], [ %174, %167 ]
  %192 = extractvalue { ptr, i32 } %191, 0
  store ptr %192, ptr %22, align 8
  %193 = extractvalue { ptr, i32 } %191, 1
  store i32 %193, ptr %23, align 4
  br label %194

194:                                              ; preds = %190
  %195 = load i32, ptr %23, align 4
  %196 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %197 = icmp eq i32 %195, %196
  br i1 %197, label %198, label %690

198:                                              ; preds = %194
  %199 = load ptr, ptr %22, align 8
  %200 = call ptr @__cxa_begin_catch(ptr %199) #16
  store ptr %200, ptr %31, align 8
  %201 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %202 unwind label %205

202:                                              ; preds = %198
  invoke void @__cxa_end_catch()
          to label %203 unwind label %61

203:                                              ; preds = %202
  br label %204

204:                                              ; preds = %203, %182
  br label %684

205:                                              ; preds = %198
  %206 = landingpad { ptr, i32 }
          cleanup
  %207 = extractvalue { ptr, i32 } %206, 0
  store ptr %207, ptr %22, align 8
  %208 = extractvalue { ptr, i32 } %206, 1
  store i32 %208, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %209 unwind label %696

209:                                              ; preds = %205
  br label %690

210:                                              ; preds = %1
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %211 unwind label %212

211:                                              ; preds = %210
  br label %227

212:                                              ; preds = %210
  %213 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %214 = extractvalue { ptr, i32 } %213, 0
  store ptr %214, ptr %22, align 8
  %215 = extractvalue { ptr, i32 } %213, 1
  store i32 %215, ptr %23, align 4
  br label %216

216:                                              ; preds = %212
  %217 = load i32, ptr %23, align 4
  %218 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %219 = icmp eq i32 %217, %218
  br i1 %219, label %220, label %690

220:                                              ; preds = %216
  %221 = load ptr, ptr %22, align 8
  %222 = call ptr @__cxa_begin_catch(ptr %221) #16
  store ptr %222, ptr %32, align 8
  %223 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %224 unwind label %228

224:                                              ; preds = %220
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %225 unwind label %228

225:                                              ; preds = %224
  invoke void @__cxa_end_catch()
          to label %226 unwind label %61

226:                                              ; preds = %225
  br label %227

227:                                              ; preds = %226, %211
  br label %684

228:                                              ; preds = %224, %220
  %229 = landingpad { ptr, i32 }
          cleanup
  %230 = extractvalue { ptr, i32 } %229, 0
  store ptr %230, ptr %22, align 8
  %231 = extractvalue { ptr, i32 } %229, 1
  store i32 %231, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %232 unwind label %696

232:                                              ; preds = %228
  br label %690

233:                                              ; preds = %1
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %234 unwind label %235

234:                                              ; preds = %233
  br label %273

235:                                              ; preds = %233
  %236 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %237 = extractvalue { ptr, i32 } %236, 0
  store ptr %237, ptr %22, align 8
  %238 = extractvalue { ptr, i32 } %236, 1
  store i32 %238, ptr %23, align 4
  br label %239

239:                                              ; preds = %235
  %240 = load i32, ptr %23, align 4
  %241 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %242 = icmp eq i32 %240, %241
  br i1 %242, label %243, label %690

243:                                              ; preds = %239
  %244 = load ptr, ptr %22, align 8
  %245 = call ptr @__cxa_begin_catch(ptr %244) #16
  store ptr %245, ptr %33, align 8
  %246 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 5, ptr %246, align 16
  invoke void @__cxa_throw(ptr %246, ptr @_ZTIi, ptr null) #18
          to label %699 unwind label %247

247:                                              ; preds = %243
  %248 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %249 = extractvalue { ptr, i32 } %248, 0
  store ptr %249, ptr %22, align 8
  %250 = extractvalue { ptr, i32 } %248, 1
  store i32 %250, ptr %23, align 4
  br label %251

251:                                              ; preds = %247
  %252 = load i32, ptr %23, align 4
  %253 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %254 = icmp eq i32 %252, %253
  br i1 %254, label %255, label %271

255:                                              ; preds = %251
  %256 = load ptr, ptr %22, align 8
  %257 = call ptr @__cxa_begin_catch(ptr %256) #16
  %258 = load i32, ptr %257, align 4
  store i32 %258, ptr %34, align 4
  %259 = load i32, ptr %34, align 4
  %260 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.7, i32 noundef %259)
          to label %261 unwind label %263

261:                                              ; preds = %255
  call void @__cxa_end_catch() #16
  br label %262

262:                                              ; preds = %261
  invoke void @__cxa_rethrow() #18
          to label %699 unwind label %267

263:                                              ; preds = %255
  %264 = landingpad { ptr, i32 }
          cleanup
  %265 = extractvalue { ptr, i32 } %264, 0
  store ptr %265, ptr %22, align 8
  %266 = extractvalue { ptr, i32 } %264, 1
  store i32 %266, ptr %23, align 4
  call void @__cxa_end_catch() #16
  br label %271

267:                                              ; preds = %262
  %268 = landingpad { ptr, i32 }
          cleanup
  %269 = extractvalue { ptr, i32 } %268, 0
  store ptr %269, ptr %22, align 8
  %270 = extractvalue { ptr, i32 } %268, 1
  store i32 %270, ptr %23, align 4
  br label %271

271:                                              ; preds = %267, %263, %251
  invoke void @__cxa_end_catch()
          to label %272 unwind label %696

272:                                              ; preds = %271
  br label %690

273:                                              ; preds = %234
  br label %684

274:                                              ; preds = %1
  %275 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 1, ptr %275, align 16
  invoke void @__cxa_throw(ptr %275, ptr @_ZTIi, ptr null) #18
          to label %699 unwind label %276

276:                                              ; preds = %274
  %277 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %278 = extractvalue { ptr, i32 } %277, 0
  store ptr %278, ptr %22, align 8
  %279 = extractvalue { ptr, i32 } %277, 1
  store i32 %279, ptr %23, align 4
  br label %280

280:                                              ; preds = %276
  %281 = load i32, ptr %23, align 4
  %282 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %283 = icmp eq i32 %281, %282
  br i1 %283, label %284, label %690

284:                                              ; preds = %280
  %285 = load ptr, ptr %22, align 8
  %286 = call ptr @__cxa_begin_catch(ptr %285) #16
  %287 = load i32, ptr %286, align 4
  store i32 %287, ptr %35, align 4
  %288 = getelementptr inbounds nuw %struct.D, ptr %36, i32 0, i32 0
  store ptr @.str.8, ptr %288, align 8
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %289 unwind label %290

289:                                              ; preds = %284
  br label %304

290:                                              ; preds = %284
  %291 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %292 = extractvalue { ptr, i32 } %291, 0
  store ptr %292, ptr %22, align 8
  %293 = extractvalue { ptr, i32 } %291, 1
  store i32 %293, ptr %23, align 4
  br label %294

294:                                              ; preds = %290
  %295 = load i32, ptr %23, align 4
  %296 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %297 = icmp eq i32 %295, %296
  br i1 %297, label %298, label %310

298:                                              ; preds = %294
  %299 = load ptr, ptr %22, align 8
  %300 = call ptr @__cxa_begin_catch(ptr %299) #16
  %301 = load i32, ptr %300, align 4
  store i32 %301, ptr %37, align 4
  %302 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %303 unwind label %306

303:                                              ; preds = %298
  call void @__cxa_end_catch() #16
  br label %304

304:                                              ; preds = %303, %289
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %36) #16
  call void @__cxa_end_catch() #16
  br label %305

305:                                              ; preds = %304
  br label %684

306:                                              ; preds = %298
  %307 = landingpad { ptr, i32 }
          cleanup
  %308 = extractvalue { ptr, i32 } %307, 0
  store ptr %308, ptr %22, align 8
  %309 = extractvalue { ptr, i32 } %307, 1
  store i32 %309, ptr %23, align 4
  call void @__cxa_end_catch() #16
  br label %310

310:                                              ; preds = %306, %294
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %36) #16
  call void @__cxa_end_catch() #16
  br label %690

311:                                              ; preds = %1
  %312 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 1, ptr %312, align 16
  invoke void @__cxa_throw(ptr %312, ptr @_ZTIi, ptr null) #18
          to label %699 unwind label %313

313:                                              ; preds = %311
  %314 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %315 = extractvalue { ptr, i32 } %314, 0
  store ptr %315, ptr %22, align 8
  %316 = extractvalue { ptr, i32 } %314, 1
  store i32 %316, ptr %23, align 4
  call void @_ZZL3oneiEN1SD2Ev(ptr noundef nonnull align 1 dereferenceable(1) %38) #16
  br label %317

317:                                              ; preds = %313
  %318 = load i32, ptr %23, align 4
  %319 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %320 = icmp eq i32 %318, %319
  br i1 %320, label %321, label %690

321:                                              ; preds = %317
  %322 = load ptr, ptr %22, align 8
  %323 = call ptr @__cxa_begin_catch(ptr %322) #16
  %324 = load i32, ptr %323, align 4
  store i32 %324, ptr %39, align 4
  %325 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.9)
          to label %326 unwind label %329

326:                                              ; preds = %321
  call void @__cxa_end_catch() #16
  br label %327

327:                                              ; preds = %326
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %328 unwind label %61

328:                                              ; preds = %327
  br label %684

329:                                              ; preds = %321
  %330 = landingpad { ptr, i32 }
          cleanup
  %331 = extractvalue { ptr, i32 } %330, 0
  store ptr %331, ptr %22, align 8
  %332 = extractvalue { ptr, i32 } %330, 1
  store i32 %332, ptr %23, align 4
  call void @__cxa_end_catch() #16
  br label %690

333:                                              ; preds = %1
  store volatile i32 0, ptr %40, align 4
  %334 = getelementptr inbounds nuw %struct.D, ptr %41, i32 0, i32 0
  store ptr @.str.10, ptr %334, align 8
  %335 = invoke i32 @setjmp(ptr noundef @_ZL2jb) #17
          to label %336 unwind label %340

336:                                              ; preds = %333
  %337 = icmp eq i32 %335, 0
  br i1 %337, label %338, label %356

338:                                              ; preds = %336
  invoke void @_ZL4deepv()
          to label %339 unwind label %340

339:                                              ; preds = %338
  br label %363

340:                                              ; preds = %360, %338, %333
  %341 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %342 = extractvalue { ptr, i32 } %341, 0
  store ptr %342, ptr %22, align 8
  %343 = extractvalue { ptr, i32 } %341, 1
  store i32 %343, ptr %23, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %41) #16
  br label %344

344:                                              ; preds = %340
  %345 = load i32, ptr %23, align 4
  %346 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %347 = icmp eq i32 %345, %346
  br i1 %347, label %348, label %690

348:                                              ; preds = %344
  %349 = load ptr, ptr %22, align 8
  %350 = call ptr @__cxa_begin_catch(ptr %349) #16
  store ptr %350, ptr %42, align 8
  %351 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %352 unwind label %364

352:                                              ; preds = %348
  invoke void @__cxa_end_catch()
          to label %353 unwind label %61

353:                                              ; preds = %352
  br label %354

354:                                              ; preds = %353, %363
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %355 unwind label %61

355:                                              ; preds = %354
  br label %684

356:                                              ; preds = %336
  %357 = load volatile i32, ptr %40, align 4
  %358 = add nsw i32 %357, 1
  store volatile i32 %358, ptr %40, align 4
  %359 = icmp eq i32 %357, 0
  br i1 %359, label %360, label %362

360:                                              ; preds = %356
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %361 unwind label %340

361:                                              ; preds = %360
  br label %362

362:                                              ; preds = %361, %356
  br label %363

363:                                              ; preds = %362, %339
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %41) #16
  br label %354

364:                                              ; preds = %348
  %365 = landingpad { ptr, i32 }
          cleanup
  %366 = extractvalue { ptr, i32 } %365, 0
  store ptr %366, ptr %22, align 8
  %367 = extractvalue { ptr, i32 } %365, 1
  store i32 %367, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %368 unwind label %696

368:                                              ; preds = %364
  br label %690

369:                                              ; preds = %1
  store i32 1, ptr %2, align 4
  store ptr @.str.24, ptr %3, align 8
  %370 = load i32, ptr %2, align 4
  %371 = icmp ne i32 %370, 0
  br i1 %371, label %372, label %392

372:                                              ; preds = %369
  %373 = load i32, ptr %2, align 4
  invoke void @_ZL4leafi(i32 noundef %373)
          to label %374 unwind label %375

374:                                              ; preds = %372
  br label %392

375:                                              ; preds = %392, %372
  %376 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %377 = extractvalue { ptr, i32 } %376, 0
  store ptr %377, ptr %4, align 8
  %378 = extractvalue { ptr, i32 } %376, 1
  store i32 %378, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  %379 = load i32, ptr %5, align 4
  %380 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %381 = icmp eq i32 %379, %380
  br i1 %381, label %382, label %398

382:                                              ; preds = %375
  %383 = load ptr, ptr %4, align 8
  %384 = call ptr @__cxa_begin_catch(ptr %383) #16
  %385 = load i32, ptr %384, align 4
  store i32 %385, ptr %6, align 4
  %386 = load i32, ptr %6, align 4
  %387 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.7, i32 noundef %386)
          to label %388 unwind label %394

388:                                              ; preds = %382
  %389 = load i32, ptr %2, align 4
  %390 = icmp eq i32 %389, 0
  br i1 %390, label %391, label %404

391:                                              ; preds = %388
  invoke void @__cxa_rethrow() #18
          to label %403 unwind label %394

392:                                              ; preds = %374, %369
  %393 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 6, ptr %393, align 16
  invoke void @__cxa_throw(ptr %393, ptr @_ZTIi, ptr null) #18
          to label %403 unwind label %375

394:                                              ; preds = %391, %382
  %395 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %396 = extractvalue { ptr, i32 } %395, 0
  store ptr %396, ptr %4, align 8
  %397 = extractvalue { ptr, i32 } %395, 1
  store i32 %397, ptr %5, align 4
  call void @__cxa_end_catch() #16
  br label %398

398:                                              ; preds = %394, %375
  %399 = load ptr, ptr %4, align 8
  %400 = load i32, ptr %5, align 4
  %401 = insertvalue { ptr, i32 } poison, ptr %399, 0
  %402 = insertvalue { ptr, i32 } %401, i32 %400, 1
  br label %408

403:                                              ; preds = %392, %391
  unreachable

404:                                              ; preds = %388
  call void @__cxa_end_catch() #16
  br label %405

405:                                              ; preds = %404
  br label %422

406:                                              ; No predecessors!
  %407 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  br label %408

408:                                              ; preds = %398, %406
  %409 = phi { ptr, i32 } [ %407, %406 ], [ %402, %398 ]
  %410 = extractvalue { ptr, i32 } %409, 0
  store ptr %410, ptr %22, align 8
  %411 = extractvalue { ptr, i32 } %409, 1
  store i32 %411, ptr %23, align 4
  br label %412

412:                                              ; preds = %408
  %413 = load i32, ptr %23, align 4
  %414 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %415 = icmp eq i32 %413, %414
  br i1 %415, label %416, label %690

416:                                              ; preds = %412
  %417 = load ptr, ptr %22, align 8
  %418 = call ptr @__cxa_begin_catch(ptr %417) #16
  store ptr %418, ptr %43, align 8
  %419 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %420 unwind label %459

420:                                              ; preds = %416
  invoke void @__cxa_end_catch()
          to label %421 unwind label %61

421:                                              ; preds = %420
  br label %422

422:                                              ; preds = %421, %405
  store i32 0, ptr %7, align 4
  store ptr @.str.24, ptr %8, align 8
  %423 = load i32, ptr %7, align 4
  %424 = icmp ne i32 %423, 0
  br i1 %424, label %425, label %445

425:                                              ; preds = %422
  %426 = load i32, ptr %7, align 4
  invoke void @_ZL4leafi(i32 noundef %426)
          to label %427 unwind label %428

427:                                              ; preds = %425
  br label %445

428:                                              ; preds = %445, %425
  %429 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %430 = extractvalue { ptr, i32 } %429, 0
  store ptr %430, ptr %9, align 8
  %431 = extractvalue { ptr, i32 } %429, 1
  store i32 %431, ptr %10, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %8) #16
  %432 = load i32, ptr %10, align 4
  %433 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %434 = icmp eq i32 %432, %433
  br i1 %434, label %435, label %451

435:                                              ; preds = %428
  %436 = load ptr, ptr %9, align 8
  %437 = call ptr @__cxa_begin_catch(ptr %436) #16
  %438 = load i32, ptr %437, align 4
  store i32 %438, ptr %11, align 4
  %439 = load i32, ptr %11, align 4
  %440 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.7, i32 noundef %439)
          to label %441 unwind label %447

441:                                              ; preds = %435
  %442 = load i32, ptr %7, align 4
  %443 = icmp eq i32 %442, 0
  br i1 %443, label %444, label %457

444:                                              ; preds = %441
  invoke void @__cxa_rethrow() #18
          to label %456 unwind label %447

445:                                              ; preds = %427, %422
  %446 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 6, ptr %446, align 16
  invoke void @__cxa_throw(ptr %446, ptr @_ZTIi, ptr null) #18
          to label %456 unwind label %428

447:                                              ; preds = %444, %435
  %448 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %449 = extractvalue { ptr, i32 } %448, 0
  store ptr %449, ptr %9, align 8
  %450 = extractvalue { ptr, i32 } %448, 1
  store i32 %450, ptr %10, align 4
  call void @__cxa_end_catch() #16
  br label %451

451:                                              ; preds = %447, %428
  %452 = load ptr, ptr %9, align 8
  %453 = load i32, ptr %10, align 4
  %454 = insertvalue { ptr, i32 } poison, ptr %452, 0
  %455 = insertvalue { ptr, i32 } %454, i32 %453, 1
  br label %466

456:                                              ; preds = %445, %444
  unreachable

457:                                              ; preds = %441
  call void @__cxa_end_catch() #16
  br label %458

458:                                              ; preds = %457
  br label %480

459:                                              ; preds = %416
  %460 = landingpad { ptr, i32 }
          cleanup
  %461 = extractvalue { ptr, i32 } %460, 0
  store ptr %461, ptr %22, align 8
  %462 = extractvalue { ptr, i32 } %460, 1
  store i32 %462, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %463 unwind label %696

463:                                              ; preds = %459
  br label %690

464:                                              ; No predecessors!
  %465 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  br label %466

466:                                              ; preds = %451, %464
  %467 = phi { ptr, i32 } [ %465, %464 ], [ %455, %451 ]
  %468 = extractvalue { ptr, i32 } %467, 0
  store ptr %468, ptr %22, align 8
  %469 = extractvalue { ptr, i32 } %467, 1
  store i32 %469, ptr %23, align 4
  br label %470

470:                                              ; preds = %466
  %471 = load i32, ptr %23, align 4
  %472 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %473 = icmp eq i32 %471, %472
  br i1 %473, label %474, label %690

474:                                              ; preds = %470
  %475 = load ptr, ptr %22, align 8
  %476 = call ptr @__cxa_begin_catch(ptr %475) #16
  store ptr %476, ptr %44, align 8
  %477 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %478 unwind label %481

478:                                              ; preds = %474
  invoke void @__cxa_end_catch()
          to label %479 unwind label %61

479:                                              ; preds = %478
  br label %480

480:                                              ; preds = %479, %458
  br label %684

481:                                              ; preds = %474
  %482 = landingpad { ptr, i32 }
          cleanup
  %483 = extractvalue { ptr, i32 } %482, 0
  store ptr %483, ptr %22, align 8
  %484 = extractvalue { ptr, i32 } %482, 1
  store i32 %484, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %485 unwind label %696

485:                                              ; preds = %481
  br label %690

486:                                              ; preds = %1
  %487 = invoke ptr @_ZL3genv()
          to label %488 unwind label %61

488:                                              ; preds = %486
  %489 = getelementptr inbounds nuw %struct.co, ptr %45, i32 0, i32 0
  %490 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %489, i32 0, i32 0
  store ptr %487, ptr %490, align 8
  %491 = getelementptr inbounds nuw %struct.co, ptr %45, i32 0, i32 0
  invoke void @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE6resumeEv(ptr noundef nonnull align 8 dereferenceable(8) %491)
          to label %492 unwind label %61

492:                                              ; preds = %488
  invoke void @_ZL6resumeR2co(ptr noundef nonnull align 8 dereferenceable(8) %45)
          to label %493 unwind label %495

493:                                              ; preds = %492
  invoke void @_ZL6resumeR2co(ptr noundef nonnull align 8 dereferenceable(8) %45)
          to label %494 unwind label %495

494:                                              ; preds = %493
  br label %509

495:                                              ; preds = %493, %492
  %496 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %497 = extractvalue { ptr, i32 } %496, 0
  store ptr %497, ptr %22, align 8
  %498 = extractvalue { ptr, i32 } %496, 1
  store i32 %498, ptr %23, align 4
  br label %499

499:                                              ; preds = %495
  %500 = load i32, ptr %23, align 4
  %501 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %502 = icmp eq i32 %500, %501
  br i1 %502, label %503, label %690

503:                                              ; preds = %499
  %504 = load ptr, ptr %22, align 8
  %505 = call ptr @__cxa_begin_catch(ptr %504) #16
  store ptr %505, ptr %46, align 8
  %506 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %507 unwind label %512

507:                                              ; preds = %503
  invoke void @__cxa_end_catch()
          to label %508 unwind label %61

508:                                              ; preds = %507
  br label %509

509:                                              ; preds = %508, %494
  %510 = getelementptr inbounds nuw %struct.co, ptr %45, i32 0, i32 0
  invoke void @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE7destroyEv(ptr noundef nonnull align 8 dereferenceable(8) %510)
          to label %511 unwind label %61

511:                                              ; preds = %509
  br label %684

512:                                              ; preds = %503
  %513 = landingpad { ptr, i32 }
          cleanup
  %514 = extractvalue { ptr, i32 } %513, 0
  store ptr %514, ptr %22, align 8
  %515 = extractvalue { ptr, i32 } %513, 1
  store i32 %515, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %516 unwind label %696

516:                                              ; preds = %512
  br label %690

517:                                              ; preds = %1
  %518 = invoke ptr @_ZL3genv()
          to label %519 unwind label %61

519:                                              ; preds = %517
  %520 = getelementptr inbounds nuw %struct.co, ptr %47, i32 0, i32 0
  %521 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %520, i32 0, i32 0
  store ptr %518, ptr %521, align 8
  %522 = getelementptr inbounds nuw %struct.co, ptr %47, i32 0, i32 0
  invoke void @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE6resumeEv(ptr noundef nonnull align 8 dereferenceable(8) %522)
          to label %523 unwind label %61

523:                                              ; preds = %519
  invoke void @_ZL6resumeR2co(ptr noundef nonnull align 8 dereferenceable(8) %47)
          to label %524 unwind label %61

524:                                              ; preds = %523
  invoke void @_ZL6resumeR2co(ptr noundef nonnull align 8 dereferenceable(8) %47)
          to label %525 unwind label %61

525:                                              ; preds = %524
  br label %684

526:                                              ; preds = %1
  store i8 1, ptr @_ZL6thread, align 1
  %527 = invoke i32 @pthread_create(ptr noundef %48, ptr noundef null, ptr noundef @_ZL3runPv, ptr noundef null)
          to label %528 unwind label %61

528:                                              ; preds = %526
  %529 = load i64, ptr %48, align 8
  %530 = invoke i32 @pthread_join(i64 noundef %529, ptr noundef null)
          to label %531 unwind label %61

531:                                              ; preds = %528
  store i8 0, ptr @_ZL6thread, align 1
  br label %684

532:                                              ; preds = %1
  invoke void @__cxa_rethrow() #18
          to label %699 unwind label %533

533:                                              ; preds = %532
  %534 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %535 = extractvalue { ptr, i32 } %534, 0
  store ptr %535, ptr %22, align 8
  %536 = extractvalue { ptr, i32 } %534, 1
  store i32 %536, ptr %23, align 4
  br label %537

537:                                              ; preds = %533
  %538 = load i32, ptr %23, align 4
  %539 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %540 = icmp eq i32 %538, %539
  br i1 %540, label %541, label %552

541:                                              ; preds = %537
  %542 = load ptr, ptr %22, align 8
  %543 = call ptr @__cxa_begin_catch(ptr %542) #16
  %544 = load i32, ptr %543, align 4
  store i32 %544, ptr %49, align 4
  %545 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %546 unwind label %548

546:                                              ; preds = %541
  call void @__cxa_end_catch() #16
  br label %547

547:                                              ; preds = %546
  br label %562

548:                                              ; preds = %541
  %549 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %550 = extractvalue { ptr, i32 } %549, 0
  store ptr %550, ptr %22, align 8
  %551 = extractvalue { ptr, i32 } %549, 1
  store i32 %551, ptr %23, align 4
  call void @__cxa_end_catch() #16
  br label %552

552:                                              ; preds = %548, %537
  %553 = load i32, ptr %23, align 4
  %554 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %555 = icmp eq i32 %553, %554
  br i1 %555, label %556, label %690

556:                                              ; preds = %552
  %557 = load ptr, ptr %22, align 8
  %558 = call ptr @__cxa_begin_catch(ptr %557) #16
  store ptr %558, ptr %50, align 8
  %559 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %560 unwind label %563

560:                                              ; preds = %556
  invoke void @__cxa_end_catch()
          to label %561 unwind label %61

561:                                              ; preds = %560
  br label %562

562:                                              ; preds = %561, %547
  br label %684

563:                                              ; preds = %556
  %564 = landingpad { ptr, i32 }
          cleanup
  %565 = extractvalue { ptr, i32 } %564, 0
  store ptr %565, ptr %22, align 8
  %566 = extractvalue { ptr, i32 } %564, 1
  store i32 %566, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %567 unwind label %696

567:                                              ; preds = %563
  br label %690

568:                                              ; preds = %1
  invoke void @_ZL4intsi(i32 noundef 1)
          to label %569 unwind label %570

569:                                              ; preds = %568
  br label %584

570:                                              ; preds = %568
  %571 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %572 = extractvalue { ptr, i32 } %571, 0
  store ptr %572, ptr %22, align 8
  %573 = extractvalue { ptr, i32 } %571, 1
  store i32 %573, ptr %23, align 4
  br label %574

574:                                              ; preds = %570
  %575 = load i32, ptr %23, align 4
  %576 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %577 = icmp eq i32 %575, %576
  br i1 %577, label %578, label %690

578:                                              ; preds = %574
  %579 = load ptr, ptr %22, align 8
  %580 = call ptr @__cxa_begin_catch(ptr %579) #16
  store ptr %580, ptr %51, align 8
  %581 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %582 unwind label %587

582:                                              ; preds = %578
  invoke void @__cxa_end_catch()
          to label %583 unwind label %61

583:                                              ; preds = %582
  br label %584

584:                                              ; preds = %583, %569
  %585 = getelementptr inbounds nuw %struct.D, ptr %52, i32 0, i32 0
  store ptr @.str.11, ptr %585, align 8
  %586 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 1, ptr %586, align 16
  invoke void @__cxa_throw(ptr %586, ptr @_ZTIi, ptr null) #18
          to label %699 unwind label %592

587:                                              ; preds = %578
  %588 = landingpad { ptr, i32 }
          cleanup
  %589 = extractvalue { ptr, i32 } %588, 0
  store ptr %589, ptr %22, align 8
  %590 = extractvalue { ptr, i32 } %588, 1
  store i32 %590, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %591 unwind label %696

591:                                              ; preds = %587
  br label %690

592:                                              ; preds = %584
  %593 = landingpad { ptr, i32 }
          cleanup
  %594 = extractvalue { ptr, i32 } %593, 0
  store ptr %594, ptr %22, align 8
  %595 = extractvalue { ptr, i32 } %593, 1
  store i32 %595, ptr %23, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %52) #16
  br label %690

596:                                              ; preds = %1
  store i8 1, ptr @_ZL4last, align 1
  %597 = invoke i32 @atexit(ptr noundef @_ZL2atv)
          to label %598 unwind label %61

598:                                              ; preds = %596
  invoke void @exit(i32 noundef 0) #18
          to label %599 unwind label %600

599:                                              ; preds = %598
  unreachable

600:                                              ; preds = %598
  %601 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %602 = extractvalue { ptr, i32 } %601, 0
  store ptr %602, ptr %22, align 8
  %603 = extractvalue { ptr, i32 } %601, 1
  store i32 %603, ptr %23, align 4
  br label %604

604:                                              ; preds = %600
  %605 = load i32, ptr %23, align 4
  %606 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %607 = icmp eq i32 %605, %606
  br i1 %607, label %608, label %690

608:                                              ; preds = %604
  %609 = load ptr, ptr %22, align 8
  %610 = call ptr @__cxa_begin_catch(ptr %609) #16
  %611 = load i32, ptr %610, align 4
  store i32 %611, ptr %53, align 4
  %612 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %613 unwind label %615

613:                                              ; preds = %608
  call void @__cxa_end_catch() #16
  br label %614

614:                                              ; preds = %613
  br label %684

615:                                              ; preds = %608
  %616 = landingpad { ptr, i32 }
          cleanup
  %617 = extractvalue { ptr, i32 } %616, 0
  store ptr %617, ptr %22, align 8
  %618 = extractvalue { ptr, i32 } %616, 1
  store i32 %618, ptr %23, align 4
  call void @__cxa_end_catch() #16
  br label %690

619:                                              ; preds = %1
  %620 = invoke noundef i32 @_ZL4loopi(i32 noundef 4)
          to label %621 unwind label %61

621:                                              ; preds = %619
  %622 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.7, i32 noundef %620)
          to label %623 unwind label %61

623:                                              ; preds = %621
  invoke void @_ZL3twoi(i32 noundef 0)
          to label %624 unwind label %61

624:                                              ; preds = %623
  invoke void @_ZL3twoi(i32 noundef 1)
          to label %625 unwind label %61

625:                                              ; preds = %624
  invoke void @_ZNSt13runtime_errorC1EPKc(ptr noundef nonnull align 8 dereferenceable(16) %54, ptr noundef @.str.12)
          to label %626 unwind label %628

626:                                              ; preds = %625
  invoke void @_ZSt17throw_with_nestedISt13runtime_errorEvOT_(ptr noundef nonnull align 8 dereferenceable(16) %54) #18
          to label %627 unwind label %632

627:                                              ; preds = %626
  unreachable

628:                                              ; preds = %625
  %629 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTISt9exception
  %630 = extractvalue { ptr, i32 } %629, 0
  store ptr %630, ptr %22, align 8
  %631 = extractvalue { ptr, i32 } %629, 1
  store i32 %631, ptr %23, align 4
  br label %636

632:                                              ; preds = %626
  %633 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTISt9exception
  %634 = extractvalue { ptr, i32 } %633, 0
  store ptr %634, ptr %22, align 8
  %635 = extractvalue { ptr, i32 } %633, 1
  store i32 %635, ptr %23, align 4
  call void @_ZNSt13runtime_errorD1Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %54) #16
  br label %636

636:                                              ; preds = %632, %628
  %637 = load i32, ptr %23, align 4
  %638 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTISt9exception) #16
  %639 = icmp eq i32 %637, %638
  br i1 %639, label %640, label %690

640:                                              ; preds = %636
  %641 = load ptr, ptr %22, align 8
  %642 = call ptr @__cxa_begin_catch(ptr %641) #16
  store ptr %642, ptr %55, align 8
  %643 = load ptr, ptr %55, align 8, !nonnull !8, !align !9
  %644 = load ptr, ptr %643, align 8
  %645 = getelementptr inbounds ptr, ptr %644, i64 2
  %646 = load ptr, ptr %645, align 8
  %647 = call noundef ptr %646(ptr noundef nonnull align 8 dereferenceable(8) %643) #16
  %648 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.13, ptr noundef %647)
          to label %649 unwind label %657

649:                                              ; preds = %640
  invoke void @__cxa_end_catch()
          to label %650 unwind label %61

650:                                              ; preds = %649
  br label %651

651:                                              ; preds = %650
  %652 = invoke i32 @setjmp(ptr noundef @_ZL2jb) #17
          to label %653 unwind label %61

653:                                              ; preds = %651
  %654 = icmp ne i32 %652, 0
  br i1 %654, label %662, label %655

655:                                              ; preds = %653
  invoke void @_ZL4deepv()
          to label %656 unwind label %61

656:                                              ; preds = %655
  br label %662

657:                                              ; preds = %640
  %658 = landingpad { ptr, i32 }
          cleanup
  %659 = extractvalue { ptr, i32 } %658, 0
  store ptr %659, ptr %22, align 8
  %660 = extractvalue { ptr, i32 } %658, 1
  store i32 %660, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %661 unwind label %696

661:                                              ; preds = %657
  br label %690

662:                                              ; preds = %656, %653
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %663 unwind label %664

663:                                              ; preds = %662
  br label %678

664:                                              ; preds = %662
  %665 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %666 = extractvalue { ptr, i32 } %665, 0
  store ptr %666, ptr %22, align 8
  %667 = extractvalue { ptr, i32 } %665, 1
  store i32 %667, ptr %23, align 4
  br label %668

668:                                              ; preds = %664
  %669 = load i32, ptr %23, align 4
  %670 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %671 = icmp eq i32 %669, %670
  br i1 %671, label %672, label %690

672:                                              ; preds = %668
  %673 = load ptr, ptr %22, align 8
  %674 = call ptr @__cxa_begin_catch(ptr %673) #16
  store ptr %674, ptr %56, align 8
  %675 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.14)
          to label %676 unwind label %679

676:                                              ; preds = %672
  invoke void @__cxa_end_catch()
          to label %677 unwind label %61

677:                                              ; preds = %676
  br label %678

678:                                              ; preds = %677, %663
  br label %684

679:                                              ; preds = %672
  %680 = landingpad { ptr, i32 }
          cleanup
  %681 = extractvalue { ptr, i32 } %680, 0
  store ptr %681, ptr %22, align 8
  %682 = extractvalue { ptr, i32 } %680, 1
  store i32 %682, ptr %23, align 4
  invoke void @__cxa_end_catch()
          to label %683 unwind label %696

683:                                              ; preds = %679
  br label %690

684:                                              ; preds = %678, %614, %562, %531, %525, %511, %480, %355, %328, %305, %273, %227, %204, %124, %116, %102, %83, %66, %60
  %685 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.15)
          to label %686 unwind label %61

686:                                              ; preds = %684
  store i32 0, ptr %25, align 4
  br label %687

687:                                              ; preds = %686, %88
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %21) #16
  %688 = load i32, ptr %25, align 4
  switch i32 %688, label %699 [
    i32 0, label %689
    i32 1, label %689
  ]

689:                                              ; preds = %687, %687
  ret void

690:                                              ; preds = %683, %668, %661, %636, %615, %604, %592, %591, %574, %567, %552, %516, %499, %485, %470, %463, %412, %368, %344, %329, %317, %310, %280, %272, %239, %232, %216, %209, %194, %187, %152, %120, %107, %84, %73, %61
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %21) #16
  br label %691

691:                                              ; preds = %690
  %692 = load ptr, ptr %22, align 8
  %693 = load i32, ptr %23, align 4
  %694 = insertvalue { ptr, i32 } poison, ptr %692, 0
  %695 = insertvalue { ptr, i32 } %694, i32 %693, 1
  resume { ptr, i32 } %695

696:                                              ; preds = %679, %657, %587, %563, %512, %481, %459, %364, %271, %228, %205, %183, %103, %91
  %697 = landingpad { ptr, i32 }
          catch ptr null
  %698 = extractvalue { ptr, i32 } %697, 0
  call void @__clang_call_terminate(ptr %698) #19
  unreachable

699:                                              ; preds = %687, %584, %532, %311, %274, %262, %243, %89
  unreachable
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local noundef zeroext i1 @_ZNSt15__exception_ptreqERKNS_13exception_ptrES2_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #5 comdat {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %5 = load ptr, ptr %3, align 8, !nonnull !8, !align !9
  %6 = getelementptr inbounds nuw %"class.std::__exception_ptr::exception_ptr", ptr %5, i32 0, i32 0
  %7 = load ptr, ptr %6, align 8
  %8 = load ptr, ptr %4, align 8, !nonnull !8, !align !9
  %9 = getelementptr inbounds nuw %"class.std::__exception_ptr::exception_ptr", ptr %8, i32 0, i32 0
  %10 = load ptr, ptr %9, align 8
  %11 = icmp eq ptr %7, %10
  ret i1 %11
}

; Function Attrs: nounwind
declare void @_ZSt17current_exceptionv(ptr dead_on_unwind writable sret(%"class.std::__exception_ptr::exception_ptr") align 8) #1

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt15__exception_ptr13exception_ptrC2EDn(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr %1) unnamed_addr #5 comdat align 2 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %5 = load ptr, ptr %3, align 8
  %6 = getelementptr inbounds nuw %"class.std::__exception_ptr::exception_ptr", ptr %5, i32 0, i32 0
  store ptr null, ptr %6, align 8
  ret void
}

declare i32 @__gxx_personality_v0(...)

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %"class.std::__exception_ptr::exception_ptr", ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = icmp ne ptr %5, null
  br i1 %6, label %7, label %8

7:                                                ; preds = %1
  call void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8) %3) #16
  br label %8

8:                                                ; preds = %7, %1
  ret void
}

declare i32 @fflush(ptr noundef) #4

; Function Attrs: noreturn
declare void @_Exit(i32 noundef) #6

; Function Attrs: noreturn
declare void @pthread_exit(ptr noundef) #6

; Function Attrs: noreturn
declare void @longjmp(ptr noundef, i32 noundef) #6

; Function Attrs: nounwind
declare void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8)) #1

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL4leafi(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  %6 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.16, ptr %6, align 8
  %7 = load i32, ptr %2, align 4
  %8 = icmp ne i32 %7, 0
  br i1 %8, label %9, label %15

9:                                                ; preds = %1
  %10 = call ptr @__cxa_allocate_exception(i64 8) #16
  call void @llvm.memset.p0.i64(ptr align 16 %10, i8 0, i64 8, i1 false)
  call void @_ZN1CC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %10) #16
  invoke void @__cxa_throw(ptr %10, ptr @_ZTI1C, ptr @_ZN1CD2Ev) #18
          to label %21 unwind label %11

11:                                               ; preds = %9
  %12 = landingpad { ptr, i32 }
          cleanup
  %13 = extractvalue { ptr, i32 } %12, 0
  store ptr %13, ptr %4, align 8
  %14 = extractvalue { ptr, i32 } %12, 1
  store i32 %14, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  br label %16

15:                                               ; preds = %1
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  ret void

16:                                               ; preds = %11
  %17 = load ptr, ptr %4, align 8
  %18 = load i32, ptr %5, align 4
  %19 = insertvalue { ptr, i32 } poison, ptr %17, 0
  %20 = insertvalue { ptr, i32 } %19, i32 %18, 1
  resume { ptr, i32 } %20

21:                                               ; preds = %9
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL7rethrowv() #2 personality ptr @__gxx_personality_v0 {
  %1 = alloca %struct.D, align 8
  %2 = alloca ptr, align 8
  %3 = alloca i32, align 4
  %4 = alloca i32, align 4
  %5 = getelementptr inbounds nuw %struct.D, ptr %1, i32 0, i32 0
  store ptr @.str.17, ptr %5, align 8
  %6 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 1, ptr %6, align 16
  invoke void @__cxa_throw(ptr %6, ptr @_ZTIi, ptr null) #18
          to label %32 unwind label %7

7:                                                ; preds = %0
  %8 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %9 = extractvalue { ptr, i32 } %8, 0
  store ptr %9, ptr %2, align 8
  %10 = extractvalue { ptr, i32 } %8, 1
  store i32 %10, ptr %3, align 4
  br label %11

11:                                               ; preds = %7
  %12 = load i32, ptr %3, align 4
  %13 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %14 = icmp eq i32 %12, %13
  br i1 %14, label %15, label %26

15:                                               ; preds = %11
  %16 = load ptr, ptr %2, align 8
  %17 = call ptr @__cxa_begin_catch(ptr %16) #16
  %18 = load i32, ptr %17, align 4
  store i32 %18, ptr %4, align 4
  %19 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.18)
          to label %20 unwind label %21

20:                                               ; preds = %15
  invoke void @__cxa_rethrow() #18
          to label %32 unwind label %21

21:                                               ; preds = %20, %15
  %22 = landingpad { ptr, i32 }
          cleanup
  %23 = extractvalue { ptr, i32 } %22, 0
  store ptr %23, ptr %2, align 8
  %24 = extractvalue { ptr, i32 } %22, 1
  store i32 %24, ptr %3, align 4
  call void @__cxa_end_catch() #16
  br label %26

25:                                               ; No predecessors!
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %1) #16
  ret void

26:                                               ; preds = %21, %11
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %1) #16
  br label %27

27:                                               ; preds = %26
  %28 = load ptr, ptr %2, align 8
  %29 = load i32, ptr %3, align 4
  %30 = insertvalue { ptr, i32 } poison, ptr %28, 0
  %31 = insertvalue { ptr, i32 } %30, i32 %29, 1
  resume { ptr, i32 } %31

32:                                               ; preds = %20, %0
  unreachable
}

; Function Attrs: nounwind memory(none)
declare i32 @llvm.eh.typeid.for.p0(ptr) #7

declare ptr @__cxa_begin_catch(ptr)

declare void @__cxa_end_catch()

declare ptr @__cxa_allocate_exception(i64)

declare void @__cxa_throw(ptr, ptr, ptr)

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1TD2Ev(ptr noundef nonnull align 1 dereferenceable(1) %0) unnamed_addr #2 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  store ptr %0, ptr %2, align 8
  %6 = load ptr, ptr %2, align 8
  %7 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.19, ptr %7, align 8
  %8 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 3, ptr %8, align 16
  invoke void @__cxa_throw(ptr %8, ptr @_ZTIi, ptr null) #18
          to label %18 unwind label %9

9:                                                ; preds = %1
  %10 = landingpad { ptr, i32 }
          cleanup
  %11 = extractvalue { ptr, i32 } %10, 0
  store ptr %11, ptr %4, align 8
  %12 = extractvalue { ptr, i32 } %10, 1
  store i32 %12, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  br label %13

13:                                               ; preds = %9
  %14 = load ptr, ptr %4, align 8
  %15 = load i32, ptr %5, align 4
  %16 = insertvalue { ptr, i32 } poison, ptr %14, 0
  %17 = insertvalue { ptr, i32 } %16, i32 %15, 1
  resume { ptr, i32 } %17

18:                                               ; preds = %1
  unreachable
}

; Function Attrs: noinline noreturn nounwind sspstrong uwtable
define linkonce_odr hidden void @__clang_call_terminate(ptr noundef %0) #8 comdat {
  %2 = call ptr @__cxa_begin_catch(ptr %0) #16
  call void @_ZSt9terminatev() #19
  unreachable
}

declare void @_ZSt9terminatev()

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL4deepv() #2 personality ptr @__gxx_personality_v0 {
  %1 = alloca ptr, align 8
  %2 = alloca i32, align 4
  invoke void @longjmp(ptr noundef @_ZL2jb, i32 noundef 1) #18
          to label %3 unwind label %4

3:                                                ; preds = %0
  unreachable

4:                                                ; preds = %0
  %5 = landingpad { ptr, i32 }
          catch ptr null
  %6 = extractvalue { ptr, i32 } %5, 0
  store ptr %6, ptr %1, align 8
  %7 = extractvalue { ptr, i32 } %5, 1
  store i32 %7, ptr %2, align 4
  br label %8

8:                                                ; preds = %4
  %9 = load ptr, ptr %1, align 8
  %10 = call ptr @__cxa_begin_catch(ptr %9) #16
  %11 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.20)
          to label %12 unwind label %14

12:                                               ; preds = %8
  call void @__cxa_end_catch()
  br label %13

13:                                               ; preds = %12
  ret void

14:                                               ; preds = %8
  %15 = landingpad { ptr, i32 }
          cleanup
  %16 = extractvalue { ptr, i32 } %15, 0
  store ptr %16, ptr %1, align 8
  %17 = extractvalue { ptr, i32 } %15, 1
  store i32 %17, ptr %2, align 4
  invoke void @__cxa_end_catch()
          to label %18 unwind label %24

18:                                               ; preds = %14
  br label %19

19:                                               ; preds = %18
  %20 = load ptr, ptr %1, align 8
  %21 = load i32, ptr %2, align 4
  %22 = insertvalue { ptr, i32 } poison, ptr %20, 0
  %23 = insertvalue { ptr, i32 } %22, i32 %21, 1
  resume { ptr, i32 } %23

24:                                               ; preds = %14
  %25 = landingpad { ptr, i32 }
          catch ptr null
  %26 = extractvalue { ptr, i32 } %25, 0
  call void @__clang_call_terminate(ptr %26) #19
  unreachable
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZSt18make_exception_ptrIiENSt15__exception_ptr13exception_ptrET_(ptr dead_on_unwind noalias writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %0, i32 noundef %1) #5 comdat {
  %3 = alloca ptr, align 8
  %4 = alloca i32, align 4
  %5 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  store i32 %1, ptr %4, align 4
  %6 = call ptr @__cxa_allocate_exception(i64 noundef 4) #16
  store ptr %6, ptr %5, align 8
  %7 = load ptr, ptr %5, align 8
  %8 = call ptr @__cxa_init_primary_exception(ptr noundef %7, ptr noundef @_ZTIi, ptr noundef @_ZNSt15__exception_ptr12__dest_thunkIiEEvPv) #16
  %9 = load ptr, ptr %5, align 8
  %10 = load i32, ptr %4, align 4
  store i32 %10, ptr %9, align 4
  %11 = load ptr, ptr %5, align 8
  call void @_ZNSt15__exception_ptr13exception_ptrC1EPv(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %11) #16
  ret void
}

; Function Attrs: noreturn
declare void @_ZSt17rethrow_exceptionNSt15__exception_ptr13exception_ptrE(ptr noundef align 8) #6

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt15__exception_ptr13exception_ptrC2ERKS0_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #5 comdat align 2 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %5 = load ptr, ptr %3, align 8
  %6 = getelementptr inbounds nuw %"class.std::__exception_ptr::exception_ptr", ptr %5, i32 0, i32 0
  %7 = load ptr, ptr %4, align 8, !nonnull !8, !align !9
  %8 = getelementptr inbounds nuw %"class.std::__exception_ptr::exception_ptr", ptr %7, i32 0, i32 0
  %9 = load ptr, ptr %8, align 8
  store ptr %9, ptr %6, align 8
  %10 = getelementptr inbounds nuw %"class.std::__exception_ptr::exception_ptr", ptr %5, i32 0, i32 0
  %11 = load ptr, ptr %10, align 8
  %12 = icmp ne ptr %11, null
  br i1 %12, label %13, label %14

13:                                               ; preds = %2
  call void @_ZNSt15__exception_ptr13exception_ptr9_M_addrefEv(ptr noundef nonnull align 8 dereferenceable(8) %5) #16
  br label %14

14:                                               ; preds = %13, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #5 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.21, ptr noundef %5)
          to label %7 unwind label %8

7:                                                ; preds = %1
  ret void

8:                                                ; preds = %1
  %9 = landingpad { ptr, i32 }
          catch ptr null
  %10 = extractvalue { ptr, i32 } %9, 0
  call void @__clang_call_terminate(ptr %10) #19
  unreachable
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define internal void @_ZL5belowv() #5 personality ptr @__gxx_personality_v0 {
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %1 unwind label %2

1:                                                ; preds = %0
  ret void

2:                                                ; preds = %0
  %3 = landingpad { ptr, i32 }
          catch ptr null
  %4 = extractvalue { ptr, i32 } %3, 0
  call void @__clang_call_terminate(ptr %4) #19
  unreachable
}

declare void @__cxa_rethrow()

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define internal void @_ZZL3oneiEN1SD2Ev(ptr noundef nonnull align 1 dereferenceable(1) %0) unnamed_addr #5 align 2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  %3 = alloca ptr, align 8
  %4 = alloca i32, align 4
  %5 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %6 = load ptr, ptr %2, align 8
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %7 unwind label %8

7:                                                ; preds = %1
  br label %22

8:                                                ; preds = %1
  %9 = landingpad { ptr, i32 }
          catch ptr @_ZTI1B
          catch ptr null
  %10 = extractvalue { ptr, i32 } %9, 0
  store ptr %10, ptr %3, align 8
  %11 = extractvalue { ptr, i32 } %9, 1
  store i32 %11, ptr %4, align 4
  br label %12

12:                                               ; preds = %8
  %13 = load i32, ptr %4, align 4
  %14 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %15 = icmp eq i32 %13, %14
  br i1 %15, label %16, label %26

16:                                               ; preds = %12
  %17 = load ptr, ptr %3, align 8
  %18 = call ptr @__cxa_begin_catch(ptr %17) #16
  store ptr %18, ptr %5, align 8
  %19 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.23)
          to label %20 unwind label %23

20:                                               ; preds = %16
  invoke void @__cxa_end_catch()
          to label %21 unwind label %23

21:                                               ; preds = %20
  br label %22

22:                                               ; preds = %21, %7
  ret void

23:                                               ; preds = %20, %16
  %24 = landingpad { ptr, i32 }
          catch ptr null
  %25 = extractvalue { ptr, i32 } %24, 0
  call void @__clang_call_terminate(ptr %25) #19
  unreachable

26:                                               ; preds = %12
  %27 = load ptr, ptr %3, align 8
  call void @__clang_call_terminate(ptr %27) #19
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal ptr @_ZL3genv() #2 personality ptr @__gxx_personality_v0 {
  %1 = alloca %struct.co, align 8
  %2 = alloca %"struct.std::__n4861::suspend_always", align 1
  %3 = alloca i32, align 4
  %4 = alloca %"struct.std::__n4861::suspend_always", align 1
  br i1 true, label %7, label %5

5:                                                ; preds = %0
  %6 = phi ptr [ null, %0 ]
  br label %11

7:                                                ; preds = %0
  %8 = call noalias noundef nonnull ptr @_Znwm(i64 noundef 48) #20
  br label %9

9:                                                ; preds = %7
  %10 = phi ptr [ %8, %7 ]
  br label %11

11:                                               ; preds = %5, %9
  %12 = phi ptr [ %6, %5 ], [ %10, %9 ]
  store ptr @_ZL3genv.resume, ptr %12, align 8
  %13 = select i1 true, ptr @_ZL3genv.destroy, ptr @_ZL3genv.cleanup
  %14 = getelementptr inbounds i8, ptr %12, i64 8
  store ptr %13, ptr %14, align 8
  br label %15

15:                                               ; preds = %11
  %16 = getelementptr inbounds i8, ptr %12, i64 24
  %17 = getelementptr inbounds i8, ptr %12, i64 20
  %18 = getelementptr inbounds i8, ptr %12, i64 18
  %19 = getelementptr inbounds i8, ptr %12, i64 32
  %20 = getelementptr inbounds i8, ptr %12, i64 19
  %21 = getelementptr inbounds i8, ptr %12, i64 40
  %22 = getelementptr inbounds i8, ptr %12, i64 41
  %23 = getelementptr inbounds i8, ptr %12, i64 16
  br label %24

24:                                               ; preds = %15
  %25 = invoke ptr @_ZN2co12promise_type17get_return_objectEv(ptr noundef nonnull align 1 dereferenceable(1) %23)
          to label %26 unwind label %39

26:                                               ; preds = %24
  %27 = getelementptr inbounds nuw %struct.co, ptr %1, i32 0, i32 0
  %28 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %27, i32 0, i32 0
  store ptr %25, ptr %28, align 8
  call void @_ZN2co12promise_type15initial_suspendEv(ptr noundef nonnull align 1 dereferenceable(1) %23) #16
  %29 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %18) #16
  br i1 %29, label %43, label %30

30:                                               ; preds = %26
  %31 = getelementptr inbounds i8, ptr %12, i64 17
  store i2 0, ptr %31, align 1
  br label %32

32:                                               ; preds = %30
  call void @_ZL3genv.__await_suspend_wrapper__init(ptr %18, ptr %12) #16
  br label %33

33:                                               ; preds = %32
  br label %34

34:                                               ; preds = %33
  br label %35

35:                                               ; preds = %34
  switch i8 -1, label %157 [
    i8 0, label %43
    i8 1, label %36
  ]

36:                                               ; preds = %35
  br label %37

37:                                               ; preds = %36
  %38 = phi i32 [ 2, %36 ]
  br label %46

39:                                               ; preds = %24
  %40 = landingpad { ptr, i32 }
          cleanup
  %41 = extractvalue { ptr, i32 } %40, 0
  store ptr %41, ptr %16, align 8
  %42 = extractvalue { ptr, i32 } %40, 1
  store i32 %42, ptr %17, align 4
  br label %167

43:                                               ; preds = %35, %26
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %18) #16
  br label %44

44:                                               ; preds = %43
  %45 = phi i32 [ 0, %43 ]
  br label %46

46:                                               ; preds = %44, %37
  %47 = phi i32 [ %45, %44 ], [ %38, %37 ]
  switch i32 %47, label %179 [
    i32 0, label %48
    i32 2, label %153
  ]

48:                                               ; preds = %46
  %49 = getelementptr inbounds nuw %struct.D, ptr %19, i32 0, i32 0
  store ptr @.str.25, ptr %49, align 8
  %50 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %20) #16
  br i1 %50, label %60, label %51

51:                                               ; preds = %48
  %52 = getelementptr inbounds i8, ptr %12, i64 17
  store i2 1, ptr %52, align 1
  br label %53

53:                                               ; preds = %51
  call void @_ZL3genv.__await_suspend_wrapper__await(ptr %20, ptr %12) #16
  br label %54

54:                                               ; preds = %53
  br label %55

55:                                               ; preds = %54
  br label %56

56:                                               ; preds = %55
  switch i8 -1, label %157 [
    i8 0, label %60
    i8 1, label %57
  ]

57:                                               ; preds = %56
  br label %58

58:                                               ; preds = %57
  %59 = phi i32 [ 2, %57 ]
  br label %63

60:                                               ; preds = %56, %48
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %20) #16
  br label %61

61:                                               ; preds = %60
  %62 = phi i32 [ 0, %60 ]
  br label %63

63:                                               ; preds = %61, %58
  %64 = phi i32 [ %62, %61 ], [ %59, %58 ]
  %65 = icmp eq i32 %64, 0
  br i1 %65, label %68, label %66

66:                                               ; preds = %63
  %67 = phi i32 [ %64, %63 ]
  br label %112

68:                                               ; preds = %63
  %69 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 8, ptr %69, align 16
  invoke void @__cxa_throw(ptr %69, ptr @_ZTIi, ptr null) #18
          to label %179 unwind label %70

70:                                               ; preds = %68
  %71 = landingpad { ptr, i32 }
          catch ptr @_ZTIi
          catch ptr null
  %72 = extractvalue { ptr, i32 } %71, 0
  store ptr %72, ptr %16, align 8
  %73 = extractvalue { ptr, i32 } %71, 1
  store i32 %73, ptr %17, align 4
  br label %74

74:                                               ; preds = %70
  %75 = load i32, ptr %17, align 4
  %76 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %77 = icmp eq i32 %75, %76
  br i1 %77, label %78, label %120

78:                                               ; preds = %74
  call void @llvm.lifetime.start.p0(ptr %3) #16
  %79 = load ptr, ptr %16, align 8
  %80 = call ptr @__cxa_begin_catch(ptr %79) #16
  %81 = load i32, ptr %80, align 4
  store i32 %81, ptr %3, align 4
  %82 = load i32, ptr %3, align 4
  %83 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.26, i32 noundef %82)
          to label %84 unwind label %96

84:                                               ; preds = %78
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %3) #16
  br label %85

85:                                               ; preds = %84
  %86 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %21) #16
  br i1 %86, label %100, label %87

87:                                               ; preds = %85
  %88 = getelementptr inbounds i8, ptr %12, i64 17
  store i2 -2, ptr %88, align 1
  br label %89

89:                                               ; preds = %87
  call void @_ZL3genv.__await_suspend_wrapper__await2(ptr %21, ptr %12) #16
  br label %90

90:                                               ; preds = %89
  br label %91

91:                                               ; preds = %90
  br label %92

92:                                               ; preds = %91
  switch i8 -1, label %157 [
    i8 0, label %100
    i8 1, label %93
  ]

93:                                               ; preds = %92
  br label %94

94:                                               ; preds = %93
  %95 = phi i32 [ 2, %93 ]
  br label %103

96:                                               ; preds = %78
  %97 = landingpad { ptr, i32 }
          catch ptr null
  %98 = extractvalue { ptr, i32 } %97, 0
  store ptr %98, ptr %16, align 8
  %99 = extractvalue { ptr, i32 } %97, 1
  store i32 %99, ptr %17, align 4
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %3) #16
  br label %120

100:                                              ; preds = %92, %85
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %21) #16
  br label %101

101:                                              ; preds = %100
  %102 = phi i32 [ 0, %100 ]
  br label %103

103:                                              ; preds = %101, %94
  %104 = phi i32 [ %102, %101 ], [ %95, %94 ]
  %105 = icmp eq i32 %104, 0
  br i1 %105, label %108, label %106

106:                                              ; preds = %103
  %107 = phi i32 [ %104, %103 ]
  br label %112

108:                                              ; preds = %103
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %109 unwind label %116

109:                                              ; preds = %108
  br label %110

110:                                              ; preds = %109
  %111 = phi i32 [ 0, %109 ]
  br label %112

112:                                              ; preds = %66, %106, %110
  %113 = phi i32 [ %67, %66 ], [ %107, %106 ], [ %111, %110 ]
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %19) #16
  switch i32 %113, label %179 [
    i32 0, label %114
    i32 2, label %153
  ]

114:                                              ; preds = %112
  call void @_ZN2co12promise_type11return_voidEv(ptr noundef nonnull align 1 dereferenceable(1) %23)
  br label %115

115:                                              ; preds = %114
  br label %127

116:                                              ; preds = %108
  %117 = landingpad { ptr, i32 }
          catch ptr null
  %118 = extractvalue { ptr, i32 } %117, 0
  store ptr %118, ptr %16, align 8
  %119 = extractvalue { ptr, i32 } %117, 1
  store i32 %119, ptr %17, align 4
  br label %120

120:                                              ; preds = %116, %96, %74
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %19) #16
  br label %121

121:                                              ; preds = %120
  %122 = load ptr, ptr %16, align 8
  %123 = call ptr @__cxa_begin_catch(ptr %122) #16
  invoke void @_ZN2co12promise_type19unhandled_exceptionEv(ptr noundef nonnull align 1 dereferenceable(1) %23)
          to label %124 unwind label %138

124:                                              ; preds = %121
  invoke void @__cxa_end_catch()
          to label %125 unwind label %142

125:                                              ; preds = %124
  br label %126

126:                                              ; preds = %125
  br label %127

127:                                              ; preds = %126, %115
  call void @_ZN2co12promise_type13final_suspendEv(ptr noundef nonnull align 1 dereferenceable(1) %23) #16
  %128 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %22) #16
  br i1 %128, label %147, label %129

129:                                              ; preds = %127
  store ptr null, ptr %12, align 8
  %130 = getelementptr inbounds i8, ptr %12, i64 17
  store i2 -1, ptr %130, align 1
  br label %131

131:                                              ; preds = %129
  call void @_ZL3genv.__await_suspend_wrapper__final(ptr %22, ptr %12) #16
  br label %132

132:                                              ; preds = %131
  br label %133

133:                                              ; preds = %132
  br label %134

134:                                              ; preds = %133
  switch i8 -1, label %157 [
    i8 0, label %147
    i8 1, label %135
  ]

135:                                              ; preds = %134
  br label %136

136:                                              ; preds = %135
  %137 = phi i32 [ 2, %135 ]
  br label %150

138:                                              ; preds = %121
  %139 = landingpad { ptr, i32 }
          cleanup
  %140 = extractvalue { ptr, i32 } %139, 0
  store ptr %140, ptr %16, align 8
  %141 = extractvalue { ptr, i32 } %139, 1
  store i32 %141, ptr %17, align 4
  invoke void @__cxa_end_catch()
          to label %146 unwind label %176

142:                                              ; preds = %124
  %143 = landingpad { ptr, i32 }
          cleanup
  %144 = extractvalue { ptr, i32 } %143, 0
  store ptr %144, ptr %16, align 8
  %145 = extractvalue { ptr, i32 } %143, 1
  store i32 %145, ptr %17, align 4
  br label %163

146:                                              ; preds = %138
  br label %163

147:                                              ; preds = %134, %127
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %22) #16
  br label %148

148:                                              ; preds = %147
  %149 = phi i32 [ 0, %147 ]
  br label %150

150:                                              ; preds = %148, %136
  %151 = phi i32 [ %149, %148 ], [ %137, %136 ]
  switch i32 %151, label %179 [
    i32 0, label %152
    i32 2, label %153
  ]

152:                                              ; preds = %150
  br label %153

153:                                              ; preds = %152, %150, %112, %46
  %154 = icmp ne ptr %12, null
  br i1 %154, label %155, label %156

155:                                              ; preds = %153
  call void @_ZdlPvm(ptr noundef %12, i64 noundef 48) #16
  br label %156

156:                                              ; preds = %153, %155
  br label %157

157:                                              ; preds = %156, %134, %92, %56, %35
  br label %158

158:                                              ; preds = %157
  br label %159

159:                                              ; preds = %158
  %160 = getelementptr inbounds nuw %struct.co, ptr %1, i32 0, i32 0
  %161 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %160, i32 0, i32 0
  %162 = load ptr, ptr %161, align 8
  ret ptr %162

163:                                              ; preds = %146, %142
  br label %164

164:                                              ; preds = %163
  br label %165

165:                                              ; preds = %164
  br label %166

166:                                              ; preds = %165
  br label %167

167:                                              ; preds = %166, %39
  %168 = icmp ne ptr %12, null
  br i1 %168, label %169, label %170

169:                                              ; preds = %167
  call void @_ZdlPvm(ptr noundef %12, i64 noundef 48) #16
  br label %170

170:                                              ; preds = %167, %169
  br label %171

171:                                              ; preds = %170
  %172 = load ptr, ptr %16, align 8
  %173 = load i32, ptr %17, align 4
  %174 = insertvalue { ptr, i32 } poison, ptr %172, 0
  %175 = insertvalue { ptr, i32 } %174, i32 %173, 1
  resume { ptr, i32 } %175

176:                                              ; preds = %138
  %177 = landingpad { ptr, i32 }
          catch ptr null
  %178 = extractvalue { ptr, i32 } %177, 0
  call void @__clang_call_terminate(ptr %178) #19
  unreachable

179:                                              ; preds = %150, %112, %68, %46
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE6resumeEv(ptr noundef nonnull align 8 dereferenceable(8) %0) #2 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = getelementptr inbounds { ptr, ptr }, ptr %5, i32 0, i32 0
  %7 = load ptr, ptr %6, align 8
  call void %7(ptr %5)
  ret void
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL6resumeR2co(ptr noundef nonnull align 8 dereferenceable(8) %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  %6 = alloca i32, align 4
  store ptr %0, ptr %2, align 8
  %7 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.12, ptr %7, align 8
  %8 = load ptr, ptr %2, align 8, !nonnull !8, !align !9
  %9 = getelementptr inbounds nuw %struct.co, ptr %8, i32 0, i32 0
  invoke void @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE6resumeEv(ptr noundef nonnull align 8 dereferenceable(8) %9)
          to label %10 unwind label %11

10:                                               ; preds = %1
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  br label %25

11:                                               ; preds = %1
  %12 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %13 = extractvalue { ptr, i32 } %12, 0
  store ptr %13, ptr %4, align 8
  %14 = extractvalue { ptr, i32 } %12, 1
  store i32 %14, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  br label %15

15:                                               ; preds = %11
  %16 = load i32, ptr %5, align 4
  %17 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %18 = icmp eq i32 %16, %17
  br i1 %18, label %19, label %30

19:                                               ; preds = %15
  %20 = load ptr, ptr %4, align 8
  %21 = call ptr @__cxa_begin_catch(ptr %20) #16
  %22 = load i32, ptr %21, align 4
  store i32 %22, ptr %6, align 4
  %23 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %24 unwind label %26

24:                                               ; preds = %19
  call void @__cxa_end_catch() #16
  br label %25

25:                                               ; preds = %24, %10
  ret void

26:                                               ; preds = %19
  %27 = landingpad { ptr, i32 }
          cleanup
  %28 = extractvalue { ptr, i32 } %27, 0
  store ptr %28, ptr %4, align 8
  %29 = extractvalue { ptr, i32 } %27, 1
  store i32 %29, ptr %5, align 4
  call void @__cxa_end_catch() #16
  br label %30

30:                                               ; preds = %26, %15
  %31 = load ptr, ptr %4, align 8
  %32 = load i32, ptr %5, align 4
  %33 = insertvalue { ptr, i32 } poison, ptr %31, 0
  %34 = insertvalue { ptr, i32 } %33, i32 %32, 1
  resume { ptr, i32 } %34
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE7destroyEv(ptr noundef nonnull align 8 dereferenceable(8) %0) #2 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = getelementptr inbounds { ptr, ptr }, ptr %5, i32 0, i32 1
  %7 = load ptr, ptr %6, align 8
  call void %7(ptr %5)
  ret void
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) #4

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal noundef ptr @_ZL3runPv(ptr noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  %6 = alloca i32, align 4
  store ptr %0, ptr %2, align 8
  %7 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.28, ptr %7, align 8
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %8 unwind label %9

8:                                                ; preds = %1
  br label %23

9:                                                ; preds = %1
  %10 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %11 = extractvalue { ptr, i32 } %10, 0
  store ptr %11, ptr %4, align 8
  %12 = extractvalue { ptr, i32 } %10, 1
  store i32 %12, ptr %5, align 4
  br label %13

13:                                               ; preds = %9
  %14 = load i32, ptr %5, align 4
  %15 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %16 = icmp eq i32 %14, %15
  br i1 %16, label %17, label %28

17:                                               ; preds = %13
  %18 = load ptr, ptr %4, align 8
  %19 = call ptr @__cxa_begin_catch(ptr %18) #16
  %20 = load i32, ptr %19, align 4
  store i32 %20, ptr %6, align 4
  %21 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.4)
          to label %22 unwind label %24

22:                                               ; preds = %17
  call void @__cxa_end_catch() #16
  br label %23

23:                                               ; preds = %22, %8
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  ret ptr null

24:                                               ; preds = %17
  %25 = landingpad { ptr, i32 }
          cleanup
  %26 = extractvalue { ptr, i32 } %25, 0
  store ptr %26, ptr %4, align 8
  %27 = extractvalue { ptr, i32 } %25, 1
  store i32 %27, ptr %5, align 4
  call void @__cxa_end_catch() #16
  br label %28

28:                                               ; preds = %24, %13
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  br label %29

29:                                               ; preds = %28
  %30 = load ptr, ptr %4, align 8
  %31 = load i32, ptr %5, align 4
  %32 = insertvalue { ptr, i32 } poison, ptr %30, 0
  %33 = insertvalue { ptr, i32 } %32, i32 %31, 1
  resume { ptr, i32 } %33
}

declare i32 @pthread_join(i64 noundef, ptr noundef) #4

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL4intsi(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  %6 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  %7 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.29, ptr %7, align 8
  %8 = load i32, ptr %2, align 4
  invoke void @_ZL4leafi(i32 noundef %8)
          to label %9 unwind label %10

9:                                                ; preds = %1
  br label %24

10:                                               ; preds = %1
  %11 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %12 = extractvalue { ptr, i32 } %11, 0
  store ptr %12, ptr %4, align 8
  %13 = extractvalue { ptr, i32 } %11, 1
  store i32 %13, ptr %5, align 4
  br label %14

14:                                               ; preds = %10
  %15 = load i32, ptr %5, align 4
  %16 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %17 = icmp eq i32 %15, %16
  br i1 %17, label %18, label %29

18:                                               ; preds = %14
  %19 = load ptr, ptr %4, align 8
  %20 = call ptr @__cxa_begin_catch(ptr %19) #16
  %21 = load i32, ptr %20, align 4
  store i32 %21, ptr %6, align 4
  %22 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.9)
          to label %23 unwind label %25

23:                                               ; preds = %18
  call void @__cxa_end_catch() #16
  br label %24

24:                                               ; preds = %23, %9
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  ret void

25:                                               ; preds = %18
  %26 = landingpad { ptr, i32 }
          cleanup
  %27 = extractvalue { ptr, i32 } %26, 0
  store ptr %27, ptr %4, align 8
  %28 = extractvalue { ptr, i32 } %26, 1
  store i32 %28, ptr %5, align 4
  call void @__cxa_end_catch() #16
  br label %29

29:                                               ; preds = %25, %14
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  br label %30

30:                                               ; preds = %29
  %31 = load ptr, ptr %4, align 8
  %32 = load i32, ptr %5, align 4
  %33 = insertvalue { ptr, i32 } poison, ptr %31, 0
  %34 = insertvalue { ptr, i32 } %33, i32 %32, 1
  resume { ptr, i32 } %34
}

declare i32 @atexit(ptr noundef) #4

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL2atv() #2 personality ptr @__gxx_personality_v0 {
  %1 = alloca %struct.D, align 8
  %2 = alloca ptr, align 8
  %3 = alloca i32, align 4
  %4 = getelementptr inbounds nuw %struct.D, ptr %1, i32 0, i32 0
  store ptr @.str.30, ptr %4, align 8
  %5 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 2, ptr %5, align 16
  invoke void @__cxa_throw(ptr %5, ptr @_ZTIi, ptr null) #18
          to label %15 unwind label %6

6:                                                ; preds = %0
  %7 = landingpad { ptr, i32 }
          cleanup
  %8 = extractvalue { ptr, i32 } %7, 0
  store ptr %8, ptr %2, align 8
  %9 = extractvalue { ptr, i32 } %7, 1
  store i32 %9, ptr %3, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %1) #16
  br label %10

10:                                               ; preds = %6
  %11 = load ptr, ptr %2, align 8
  %12 = load i32, ptr %3, align 4
  %13 = insertvalue { ptr, i32 } poison, ptr %11, 0
  %14 = insertvalue { ptr, i32 } %13, i32 %12, 1
  resume { ptr, i32 } %14

15:                                               ; preds = %0
  unreachable
}

; Function Attrs: noreturn
declare void @exit(i32 noundef) #6

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal noundef i32 @_ZL4loopi(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca i32, align 4
  %4 = alloca i32, align 4
  %5 = alloca %struct.D, align 8
  %6 = alloca ptr, align 8
  %7 = alloca i32, align 4
  %8 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  store i32 0, ptr %3, align 4
  store i32 0, ptr %4, align 4
  br label %9

9:                                                ; preds = %37, %1
  %10 = load i32, ptr %4, align 4
  %11 = load i32, ptr %2, align 4
  %12 = icmp slt i32 %10, %11
  br i1 %12, label %13, label %43

13:                                               ; preds = %9
  %14 = getelementptr inbounds nuw %struct.D, ptr %5, i32 0, i32 0
  store ptr @.str.31, ptr %14, align 8
  %15 = load i32, ptr %4, align 4
  %16 = srem i32 %15, 2
  %17 = icmp ne i32 %16, 0
  br i1 %17, label %18, label %40

18:                                               ; preds = %13
  %19 = call ptr @__cxa_allocate_exception(i64 4) #16
  %20 = load i32, ptr %4, align 4
  store i32 %20, ptr %19, align 16
  invoke void @__cxa_throw(ptr %19, ptr @_ZTIi, ptr null) #18
          to label %50 unwind label %21

21:                                               ; preds = %18
  %22 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %23 = extractvalue { ptr, i32 } %22, 0
  store ptr %23, ptr %6, align 8
  %24 = extractvalue { ptr, i32 } %22, 1
  store i32 %24, ptr %7, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %5) #16
  br label %25

25:                                               ; preds = %21
  %26 = load i32, ptr %7, align 4
  %27 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %28 = icmp eq i32 %26, %27
  br i1 %28, label %29, label %45

29:                                               ; preds = %25
  %30 = load ptr, ptr %6, align 8
  %31 = call ptr @__cxa_begin_catch(ptr %30) #16
  %32 = load i32, ptr %31, align 4
  store i32 %32, ptr %8, align 4
  %33 = load i32, ptr %8, align 4
  %34 = load i32, ptr %3, align 4
  %35 = add nsw i32 %34, %33
  store i32 %35, ptr %3, align 4
  call void @__cxa_end_catch() #16
  br label %36

36:                                               ; preds = %29, %40
  br label %37

37:                                               ; preds = %36
  %38 = load i32, ptr %4, align 4
  %39 = add nsw i32 %38, 1
  store i32 %39, ptr %4, align 4
  br label %9, !llvm.loop !10

40:                                               ; preds = %13
  %41 = load i32, ptr %3, align 4
  %42 = add nsw i32 %41, 10
  store i32 %42, ptr %3, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %5) #16
  br label %36

43:                                               ; preds = %9
  %44 = load i32, ptr %3, align 4
  ret i32 %44

45:                                               ; preds = %25
  %46 = load ptr, ptr %6, align 8
  %47 = load i32, ptr %7, align 4
  %48 = insertvalue { ptr, i32 } poison, ptr %46, 0
  %49 = insertvalue { ptr, i32 } %48, i32 %47, 1
  resume { ptr, i32 } %49

50:                                               ; preds = %18
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL3twoi(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca ptr, align 8
  %4 = alloca i32, align 4
  %5 = alloca i32, align 4
  %6 = alloca ptr, align 8
  store i32 %0, ptr %2, align 4
  %7 = load i32, ptr %2, align 4
  invoke void @_ZL4leafi(i32 noundef %7)
          to label %8 unwind label %9

8:                                                ; preds = %1
  br label %23

9:                                                ; preds = %1
  %10 = landingpad { ptr, i32 }
          catch ptr @_ZTIi
          catch ptr @_ZTI1B
  %11 = extractvalue { ptr, i32 } %10, 0
  store ptr %11, ptr %3, align 8
  %12 = extractvalue { ptr, i32 } %10, 1
  store i32 %12, ptr %4, align 4
  br label %13

13:                                               ; preds = %9
  %14 = load i32, ptr %4, align 4
  %15 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %16 = icmp eq i32 %14, %15
  br i1 %16, label %17, label %34

17:                                               ; preds = %13
  %18 = load ptr, ptr %3, align 8
  %19 = call ptr @__cxa_begin_catch(ptr %18) #16
  %20 = load i32, ptr %19, align 4
  store i32 %20, ptr %5, align 4
  %21 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.9)
          to label %22 unwind label %26

22:                                               ; preds = %17
  call void @__cxa_end_catch() #16
  br label %23

23:                                               ; preds = %22, %8
  %24 = load i32, ptr %2, align 4
  invoke void @_ZL4leafi(i32 noundef %24)
          to label %25 unwind label %30

25:                                               ; preds = %23
  br label %43

26:                                               ; preds = %17
  %27 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %28 = extractvalue { ptr, i32 } %27, 0
  store ptr %28, ptr %3, align 8
  %29 = extractvalue { ptr, i32 } %27, 1
  store i32 %29, ptr %4, align 4
  call void @__cxa_end_catch() #16
  br label %34

30:                                               ; preds = %23
  %31 = landingpad { ptr, i32 }
          catch ptr @_ZTI1B
  %32 = extractvalue { ptr, i32 } %31, 0
  store ptr %32, ptr %3, align 8
  %33 = extractvalue { ptr, i32 } %31, 1
  store i32 %33, ptr %4, align 4
  br label %34

34:                                               ; preds = %30, %26, %13
  %35 = load i32, ptr %4, align 4
  %36 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #16
  %37 = icmp eq i32 %35, %36
  br i1 %37, label %38, label %49

38:                                               ; preds = %34
  %39 = load ptr, ptr %3, align 8
  %40 = call ptr @__cxa_begin_catch(ptr %39) #16
  store ptr %40, ptr %6, align 8
  %41 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %42 unwind label %44

42:                                               ; preds = %38
  call void @__cxa_end_catch()
  br label %43

43:                                               ; preds = %42, %25
  ret void

44:                                               ; preds = %38
  %45 = landingpad { ptr, i32 }
          cleanup
  %46 = extractvalue { ptr, i32 } %45, 0
  store ptr %46, ptr %3, align 8
  %47 = extractvalue { ptr, i32 } %45, 1
  store i32 %47, ptr %4, align 4
  invoke void @__cxa_end_catch()
          to label %48 unwind label %54

48:                                               ; preds = %44
  br label %49

49:                                               ; preds = %48, %34
  %50 = load ptr, ptr %3, align 8
  %51 = load i32, ptr %4, align 4
  %52 = insertvalue { ptr, i32 } poison, ptr %50, 0
  %53 = insertvalue { ptr, i32 } %52, i32 %51, 1
  resume { ptr, i32 } %53

54:                                               ; preds = %44
  %55 = landingpad { ptr, i32 }
          catch ptr null
  %56 = extractvalue { ptr, i32 } %55, 0
  call void @__clang_call_terminate(ptr %56) #19
  unreachable
}

; Function Attrs: mustprogress noinline noreturn optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZSt17throw_with_nestedISt13runtime_errorEvOT_(ptr noundef nonnull align 8 dereferenceable(16) %0) #9 comdat personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  %3 = alloca ptr, align 8
  %4 = alloca i32, align 4
  store ptr %0, ptr %2, align 8
  %5 = call ptr @__cxa_allocate_exception(i64 32) #16
  %6 = load ptr, ptr %2, align 8, !nonnull !8, !align !9
  invoke void @_ZNSt17_Nested_exceptionISt13runtime_errorEC2EOS0_(ptr noundef nonnull align 8 dereferenceable(32) %5, ptr noundef nonnull align 8 dereferenceable(16) %6)
          to label %7 unwind label %8

7:                                                ; preds = %1
  call void @__cxa_throw(ptr %5, ptr @_ZTISt17_Nested_exceptionISt13runtime_errorE, ptr @_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev) #18
  unreachable

8:                                                ; preds = %1
  %9 = landingpad { ptr, i32 }
          cleanup
  %10 = extractvalue { ptr, i32 } %9, 0
  store ptr %10, ptr %3, align 8
  %11 = extractvalue { ptr, i32 } %9, 1
  store i32 %11, ptr %4, align 4
  call void @__cxa_free_exception(ptr %5) #16
  br label %12

12:                                               ; preds = %8
  %13 = load ptr, ptr %3, align 8
  %14 = load i32, ptr %4, align 4
  %15 = insertvalue { ptr, i32 } poison, ptr %13, 0
  %16 = insertvalue { ptr, i32 } %15, i32 %14, 1
  resume { ptr, i32 } %16
}

declare void @_ZNSt13runtime_errorC1EPKc(ptr noundef nonnull align 8 dereferenceable(16), ptr noundef) unnamed_addr #4

; Function Attrs: nounwind
declare void @_ZNSt13runtime_errorD1Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16)) unnamed_addr #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: write)
declare void @llvm.memset.p0.i64(ptr writeonly captures(none), i8, i64, i1 immarg) #10

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1CC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  call void @_ZN1BC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #16
  store ptr getelementptr inbounds inrange(-16, 16) ({ [4 x ptr] }, ptr @_ZTV1C, i32 0, i32 0, i32 2), ptr %3, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1CD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  call void @_ZN1BD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1BC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  store ptr getelementptr inbounds inrange(-16, 16) ({ [4 x ptr] }, ptr @_ZTV1B, i32 0, i32 0, i32 2), ptr %3, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1CD0Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  call void @_ZN1CD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  call void @_ZdlPvm(ptr noundef %3, i64 noundef 8) #21
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1BD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1BD0Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  call void @_ZN1BD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #16
  call void @_ZdlPvm(ptr noundef %3, i64 noundef 8) #21
  ret void
}

; Function Attrs: nobuiltin nounwind
declare void @_ZdlPvm(ptr noundef, i64 noundef) #11

; Function Attrs: nounwind
declare ptr @__cxa_init_primary_exception(ptr noundef, ptr noundef, ptr noundef) #1

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt15__exception_ptr12__dest_thunkIiEEvPv(ptr noundef %0) #5 comdat {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  ret void
}

; Function Attrs: nounwind
declare void @_ZNSt15__exception_ptr13exception_ptrC1EPv(ptr noundef nonnull align 8 dereferenceable(8), ptr noundef) unnamed_addr #1

; Function Attrs: nounwind
declare void @_ZNSt15__exception_ptr13exception_ptr9_M_addrefEv(ptr noundef nonnull align 8 dereferenceable(8)) #1

; Function Attrs: nobuiltin allocsize(0)
declare noalias noundef nonnull ptr @_Znwm(i64 noundef) #12

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #13

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define linkonce_odr dso_local ptr @_ZN2co12promise_type17get_return_objectEv(ptr noundef nonnull align 1 dereferenceable(1) %0) #2 comdat align 2 {
  %2 = alloca %struct.co, align 8
  %3 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %struct.co, ptr %2, i32 0, i32 0
  %6 = call ptr @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_promiseERS2_(ptr noundef nonnull align 1 dereferenceable(1) %4)
  %7 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %5, i32 0, i32 0
  store ptr %6, ptr %7, align 8
  %8 = getelementptr inbounds nuw %struct.co, ptr %2, i32 0, i32 0
  %9 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %8, i32 0, i32 0
  %10 = load ptr, ptr %9, align 8
  ret ptr %10
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN2co12promise_type15initial_suspendEv(ptr noundef nonnull align 1 dereferenceable(1) %0) #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %0) #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  ret i1 false
}

; Function Attrs: alwaysinline mustprogress sspstrong uwtable
define internal void @_ZL3genv.__await_suspend_wrapper__init(ptr noundef nonnull %0, ptr noundef %1) #14 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  %5 = alloca %"struct.std::__n4861::coroutine_handle.0", align 8
  %6 = alloca %"struct.std::__n4861::coroutine_handle", align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %7 = load ptr, ptr %3, align 8
  %8 = load ptr, ptr %4, align 8
  %9 = call ptr @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_addressEPv(ptr noundef %8) #16
  %10 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %6, i32 0, i32 0
  store ptr %9, ptr %10, align 8
  %11 = call ptr @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEEcvNS0_IvEEEv(ptr noundef nonnull align 8 dereferenceable(8) %6) #16
  %12 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  store ptr %11, ptr %12, align 8
  %13 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  %14 = load ptr, ptr %13, align 8
  call void @_ZNKSt7__n486114suspend_always13await_suspendENS_16coroutine_handleIvEE(ptr noundef nonnull align 1 dereferenceable(1) %7, ptr %14) #16
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNKSt7__n486114suspend_always13await_suspendENS_16coroutine_handleIvEE(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr %1) #5 comdat align 2 {
  %3 = alloca %"struct.std::__n4861::coroutine_handle.0", align 8
  %4 = alloca ptr, align 8
  %5 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %3, i32 0, i32 0
  store ptr %1, ptr %5, align 8
  store ptr %0, ptr %4, align 8
  %6 = load ptr, ptr %4, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local ptr @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_addressEPv(ptr noundef %0) #5 comdat align 2 {
  %2 = alloca %"struct.std::__n4861::coroutine_handle", align 8
  %3 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  call void @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEEC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #16
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %2, i32 0, i32 0
  store ptr %4, ptr %5, align 8
  %6 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %2, i32 0, i32 0
  %7 = load ptr, ptr %6, align 8
  ret ptr %7
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local ptr @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEEcvNS0_IvEEEv(ptr noundef nonnull align 8 dereferenceable(8) %0) #5 comdat align 2 {
  %2 = alloca %"struct.std::__n4861::coroutine_handle.0", align 8
  %3 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  %4 = load ptr, ptr %3, align 8
  %5 = call noundef ptr @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE7addressEv(ptr noundef nonnull align 8 dereferenceable(8) %4) #16
  %6 = call ptr @_ZNSt7__n486116coroutine_handleIvE12from_addressEPv(ptr noundef %5) #16
  %7 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %2, i32 0, i32 0
  store ptr %6, ptr %7, align 8
  %8 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %2, i32 0, i32 0
  %9 = load ptr, ptr %8, align 8
  ret ptr %9
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %0) #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  ret void
}

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #13

; Function Attrs: alwaysinline mustprogress sspstrong uwtable
define internal void @_ZL3genv.__await_suspend_wrapper__await(ptr noundef nonnull %0, ptr noundef %1) #14 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  %5 = alloca %"struct.std::__n4861::coroutine_handle.0", align 8
  %6 = alloca %"struct.std::__n4861::coroutine_handle", align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %7 = load ptr, ptr %3, align 8
  %8 = load ptr, ptr %4, align 8
  %9 = call ptr @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_addressEPv(ptr noundef %8) #16
  %10 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %6, i32 0, i32 0
  store ptr %9, ptr %10, align 8
  %11 = call ptr @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEEcvNS0_IvEEEv(ptr noundef nonnull align 8 dereferenceable(8) %6) #16
  %12 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  store ptr %11, ptr %12, align 8
  %13 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  %14 = load ptr, ptr %13, align 8
  call void @_ZNKSt7__n486114suspend_always13await_suspendENS_16coroutine_handleIvEE(ptr noundef nonnull align 1 dereferenceable(1) %7, ptr %14) #16
  ret void
}

; Function Attrs: alwaysinline mustprogress sspstrong uwtable
define internal void @_ZL3genv.__await_suspend_wrapper__await2(ptr noundef nonnull %0, ptr noundef %1) #14 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  %5 = alloca %"struct.std::__n4861::coroutine_handle.0", align 8
  %6 = alloca %"struct.std::__n4861::coroutine_handle", align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %7 = load ptr, ptr %3, align 8
  %8 = load ptr, ptr %4, align 8
  %9 = call ptr @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_addressEPv(ptr noundef %8) #16
  %10 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %6, i32 0, i32 0
  store ptr %9, ptr %10, align 8
  %11 = call ptr @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEEcvNS0_IvEEEv(ptr noundef nonnull align 8 dereferenceable(8) %6) #16
  %12 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  store ptr %11, ptr %12, align 8
  %13 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  %14 = load ptr, ptr %13, align 8
  call void @_ZNKSt7__n486114suspend_always13await_suspendENS_16coroutine_handleIvEE(ptr noundef nonnull align 1 dereferenceable(1) %7, ptr %14) #16
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN2co12promise_type11return_voidEv(ptr noundef nonnull align 1 dereferenceable(1) %0) #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  ret void
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN2co12promise_type19unhandled_exceptionEv(ptr noundef nonnull align 1 dereferenceable(1) %0) #2 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = call i32 (ptr, ...) @printf(ptr noundef @.str.27)
  call void @__cxa_rethrow() #18
  unreachable
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN2co12promise_type13final_suspendEv(ptr noundef nonnull align 1 dereferenceable(1) %0) #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  ret void
}

; Function Attrs: alwaysinline mustprogress sspstrong uwtable
define internal void @_ZL3genv.__await_suspend_wrapper__final(ptr noundef nonnull %0, ptr noundef %1) #14 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  %5 = alloca %"struct.std::__n4861::coroutine_handle.0", align 8
  %6 = alloca %"struct.std::__n4861::coroutine_handle", align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %7 = load ptr, ptr %3, align 8
  %8 = load ptr, ptr %4, align 8
  %9 = call ptr @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_addressEPv(ptr noundef %8) #16
  %10 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %6, i32 0, i32 0
  store ptr %9, ptr %10, align 8
  %11 = call ptr @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEEcvNS0_IvEEEv(ptr noundef nonnull align 8 dereferenceable(8) %6) #16
  %12 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  store ptr %11, ptr %12, align 8
  %13 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %5, i32 0, i32 0
  %14 = load ptr, ptr %13, align 8
  call void @_ZNKSt7__n486114suspend_always13await_suspendENS_16coroutine_handleIvEE(ptr noundef nonnull align 1 dereferenceable(1) %7, ptr %14) #16
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local ptr @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEE12from_promiseERS2_(ptr noundef nonnull align 1 dereferenceable(1) %0) #5 comdat align 2 {
  %2 = alloca %"struct.std::__n4861::coroutine_handle", align 8
  %3 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  call void @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEEC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #16
  %4 = load ptr, ptr %3, align 8, !nonnull !8
  %5 = getelementptr inbounds i8, ptr %4, i32 -16
  %6 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %2, i32 0, i32 0
  store ptr %5, ptr %6, align 8
  %7 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %2, i32 0, i32 0
  %8 = load ptr, ptr %7, align 8
  ret ptr %8
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt7__n486116coroutine_handleIN2co12promise_typeEEC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %3, i32 0, i32 0
  store ptr null, ptr %4, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local ptr @_ZNSt7__n486116coroutine_handleIvE12from_addressEPv(ptr noundef %0) #5 comdat align 2 {
  %2 = alloca %"struct.std::__n4861::coroutine_handle.0", align 8
  %3 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  call void @_ZNSt7__n486116coroutine_handleIvEC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #16
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %2, i32 0, i32 0
  store ptr %4, ptr %5, align 8
  %6 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %2, i32 0, i32 0
  %7 = load ptr, ptr %6, align 8
  ret ptr %7
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local noundef ptr @_ZNKSt7__n486116coroutine_handleIN2co12promise_typeEE7addressEv(ptr noundef nonnull align 8 dereferenceable(8) %0) #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle", ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  ret ptr %5
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt7__n486116coroutine_handleIvEC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %"struct.std::__n4861::coroutine_handle.0", ptr %3, i32 0, i32 0
  store ptr null, ptr %4, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt17_Nested_exceptionISt13runtime_errorEC2EOS0_(ptr noundef nonnull align 8 dereferenceable(32) %0, ptr noundef nonnull align 8 dereferenceable(16) %1) unnamed_addr #5 comdat align 2 {
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  store ptr %0, ptr %3, align 8
  store ptr %1, ptr %4, align 8
  %5 = load ptr, ptr %3, align 8
  %6 = load ptr, ptr %4, align 8, !nonnull !8, !align !9
  call void @_ZNSt13runtime_errorC2EOS_(ptr noundef nonnull align 8 dereferenceable(16) %5, ptr noundef nonnull align 8 dereferenceable(16) %6) #16
  %7 = getelementptr inbounds i8, ptr %5, i64 16
  call void @_ZNSt16nested_exceptionC2Ev(ptr noundef nonnull align 8 dereferenceable(16) %7) #16
  store ptr getelementptr inbounds inrange(-16, 24) ({ [5 x ptr], [4 x ptr] }, ptr @_ZTVSt17_Nested_exceptionISt13runtime_errorE, i32 0, i32 0, i32 2), ptr %5, align 8
  %8 = getelementptr inbounds i8, ptr %5, i64 16
  store ptr getelementptr inbounds inrange(-16, 16) ({ [5 x ptr], [4 x ptr] }, ptr @_ZTVSt17_Nested_exceptionISt13runtime_errorE, i32 0, i32 1, i32 2), ptr %8, align 8
  ret void
}

declare void @__cxa_free_exception(ptr)

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev(ptr noundef nonnull align 8 dead_on_return(32) dereferenceable(32) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds i8, ptr %3, i64 16
  call void @_ZNSt16nested_exceptionD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %4) #16
  call void @_ZNSt13runtime_errorD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16) %3) #16
  ret void
}

; Function Attrs: nounwind
declare void @_ZNSt13runtime_errorC2EOS_(ptr noundef nonnull align 8 dereferenceable(16), ptr noundef nonnull align 8 dereferenceable(16)) unnamed_addr #1

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt16nested_exceptionC2Ev(ptr noundef nonnull align 8 dereferenceable(16) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  store ptr getelementptr inbounds inrange(-16, 16) ({ [4 x ptr] }, ptr @_ZTVSt16nested_exception, i32 0, i32 0, i32 2), ptr %3, align 8
  %4 = getelementptr inbounds nuw %"class.std::nested_exception", ptr %3, i32 0, i32 1
  call void @_ZSt17current_exceptionv(ptr dead_on_unwind writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %4) #16
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZNSt17_Nested_exceptionISt13runtime_errorED0Ev(ptr noundef nonnull align 8 dereferenceable(32) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  call void @_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev(ptr noundef nonnull align 8 dead_on_return(32) dereferenceable(32) %3) #16
  call void @_ZdlPvm(ptr noundef %3, i64 noundef 32) #21
  ret void
}

; Function Attrs: nounwind
declare noundef ptr @_ZNKSt13runtime_error4whatEv(ptr noundef nonnull align 8 dereferenceable(16)) unnamed_addr #1

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED1Ev(ptr noundef %0) unnamed_addr #15 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds i8, ptr %3, i64 -16
  tail call void @_ZNSt17_Nested_exceptionISt13runtime_errorED2Ev(ptr noundef nonnull align 8 dead_on_return(32) dereferenceable(32) %4) #16
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZThn16_NSt17_Nested_exceptionISt13runtime_errorED0Ev(ptr noundef %0) unnamed_addr #15 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds i8, ptr %3, i64 -16
  tail call void @_ZNSt17_Nested_exceptionISt13runtime_errorED0Ev(ptr noundef nonnull align 8 dereferenceable(32) %4) #16
  ret void
}

; Function Attrs: nounwind
declare void @_ZNSt16nested_exceptionD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16)) unnamed_addr #1

; Function Attrs: nounwind
declare void @_ZNSt13runtime_errorD2Ev(ptr noundef nonnull align 8 dead_on_return(16) dereferenceable(16)) unnamed_addr #1

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL3genv.resume(ptr noundef nonnull align 8 dereferenceable(48) %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.co, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 24
  %5 = getelementptr inbounds i8, ptr %0, i64 20
  %6 = getelementptr inbounds i8, ptr %0, i64 18
  %7 = getelementptr inbounds i8, ptr %0, i64 32
  %8 = getelementptr inbounds i8, ptr %0, i64 19
  %9 = getelementptr inbounds i8, ptr %0, i64 40
  %10 = getelementptr inbounds i8, ptr %0, i64 41
  %11 = getelementptr inbounds i8, ptr %0, i64 16
  br label %12

12:                                               ; preds = %1
  %13 = getelementptr inbounds i8, ptr %0, i64 17
  %14 = load i2, ptr %13, align 1
  switch i2 %14, label %154 [
    i2 0, label %15
    i2 1, label %33
    i2 -2, label %71
  ]

15:                                               ; preds = %12
  br label %16

16:                                               ; preds = %15
  br label %17

17:                                               ; preds = %16
  switch i8 0, label %139 [
    i8 0, label %21
    i8 1, label %18
  ]

18:                                               ; preds = %17
  br label %19

19:                                               ; preds = %18
  %20 = phi i32 [ 2, %18 ]
  br label %24

21:                                               ; preds = %17
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %6) #16
  br label %22

22:                                               ; preds = %21
  %23 = phi i32 [ 0, %21 ]
  br label %24

24:                                               ; preds = %22, %19
  %25 = phi i32 [ %23, %22 ], [ %20, %19 ]
  switch i32 %25, label %153 [
    i32 0, label %26
    i32 2, label %135
  ]

26:                                               ; preds = %24
  %27 = getelementptr inbounds nuw %struct.D, ptr %7, i32 0, i32 0
  store ptr @.str.25, ptr %27, align 8
  %28 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %8) #16
  br i1 %28, label %40, label %29

29:                                               ; preds = %26
  %30 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 1, ptr %30, align 1
  br label %31

31:                                               ; preds = %29
  call void @_ZL3genv.__await_suspend_wrapper__await(ptr %8, ptr %0) #16
  br label %32

32:                                               ; preds = %31
  br label %34

33:                                               ; preds = %12
  br label %34

34:                                               ; preds = %33, %32
  %35 = phi i8 [ -1, %32 ], [ 0, %33 ]
  br label %36

36:                                               ; preds = %34
  switch i8 %35, label %139 [
    i8 0, label %40
    i8 1, label %37
  ]

37:                                               ; preds = %36
  br label %38

38:                                               ; preds = %37
  %39 = phi i32 [ 2, %37 ]
  br label %43

40:                                               ; preds = %36, %26
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %8) #16
  br label %41

41:                                               ; preds = %40
  %42 = phi i32 [ 0, %40 ]
  br label %43

43:                                               ; preds = %41, %38
  %44 = phi i32 [ %42, %41 ], [ %39, %38 ]
  %45 = icmp eq i32 %44, 0
  br i1 %45, label %48, label %46

46:                                               ; preds = %43
  %47 = phi i32 [ %44, %43 ]
  br label %94

48:                                               ; preds = %43
  %49 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 8, ptr %49, align 16
  invoke void @__cxa_throw(ptr %49, ptr @_ZTIi, ptr null) #18
          to label %153 unwind label %50

50:                                               ; preds = %48
  %51 = landingpad { ptr, i32 }
          catch ptr @_ZTIi
          catch ptr null
  %52 = extractvalue { ptr, i32 } %51, 0
  store ptr %52, ptr %4, align 8
  %53 = extractvalue { ptr, i32 } %51, 1
  store i32 %53, ptr %5, align 4
  br label %54

54:                                               ; preds = %50
  %55 = load i32, ptr %5, align 4
  %56 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %57 = icmp eq i32 %55, %56
  br i1 %57, label %58, label %102

58:                                               ; preds = %54
  call void @llvm.lifetime.start.p0(ptr %2) #16
  %59 = load ptr, ptr %4, align 8
  %60 = call ptr @__cxa_begin_catch(ptr %59) #16
  %61 = load i32, ptr %60, align 4
  store i32 %61, ptr %2, align 4
  %62 = load i32, ptr %2, align 4
  %63 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.26, i32 noundef %62)
          to label %64 unwind label %78

64:                                               ; preds = %58
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %2) #16
  br label %65

65:                                               ; preds = %64
  %66 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %9) #16
  br i1 %66, label %82, label %67

67:                                               ; preds = %65
  %68 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -2, ptr %68, align 1
  br label %69

69:                                               ; preds = %67
  call void @_ZL3genv.__await_suspend_wrapper__await2(ptr %9, ptr %0) #16
  br label %70

70:                                               ; preds = %69
  br label %72

71:                                               ; preds = %12
  br label %72

72:                                               ; preds = %71, %70
  %73 = phi i8 [ -1, %70 ], [ 0, %71 ]
  br label %74

74:                                               ; preds = %72
  switch i8 %73, label %139 [
    i8 0, label %82
    i8 1, label %75
  ]

75:                                               ; preds = %74
  br label %76

76:                                               ; preds = %75
  %77 = phi i32 [ 2, %75 ]
  br label %85

78:                                               ; preds = %58
  %79 = landingpad { ptr, i32 }
          catch ptr null
  %80 = extractvalue { ptr, i32 } %79, 0
  store ptr %80, ptr %4, align 8
  %81 = extractvalue { ptr, i32 } %79, 1
  store i32 %81, ptr %5, align 4
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %2) #16
  br label %102

82:                                               ; preds = %74, %65
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %9) #16
  br label %83

83:                                               ; preds = %82
  %84 = phi i32 [ 0, %82 ]
  br label %85

85:                                               ; preds = %83, %76
  %86 = phi i32 [ %84, %83 ], [ %77, %76 ]
  %87 = icmp eq i32 %86, 0
  br i1 %87, label %90, label %88

88:                                               ; preds = %85
  %89 = phi i32 [ %86, %85 ]
  br label %94

90:                                               ; preds = %85
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %91 unwind label %98

91:                                               ; preds = %90
  br label %92

92:                                               ; preds = %91
  %93 = phi i32 [ 0, %91 ]
  br label %94

94:                                               ; preds = %92, %88, %46
  %95 = phi i32 [ %47, %46 ], [ %89, %88 ], [ %93, %92 ]
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %7) #16
  switch i32 %95, label %153 [
    i32 0, label %96
    i32 2, label %135
  ]

96:                                               ; preds = %94
  call void @_ZN2co12promise_type11return_voidEv(ptr noundef nonnull align 1 dereferenceable(1) %11)
  br label %97

97:                                               ; preds = %96
  br label %109

98:                                               ; preds = %90
  %99 = landingpad { ptr, i32 }
          catch ptr null
  %100 = extractvalue { ptr, i32 } %99, 0
  store ptr %100, ptr %4, align 8
  %101 = extractvalue { ptr, i32 } %99, 1
  store i32 %101, ptr %5, align 4
  br label %102

102:                                              ; preds = %98, %78, %54
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %7) #16
  br label %103

103:                                              ; preds = %102
  %104 = load ptr, ptr %4, align 8
  %105 = call ptr @__cxa_begin_catch(ptr %104) #16
  invoke void @_ZN2co12promise_type19unhandled_exceptionEv(ptr noundef nonnull align 1 dereferenceable(1) %11)
          to label %106 unwind label %120

106:                                              ; preds = %103
  invoke void @__cxa_end_catch()
          to label %107 unwind label %124

107:                                              ; preds = %106
  br label %108

108:                                              ; preds = %107
  br label %109

109:                                              ; preds = %108, %97
  call void @_ZN2co12promise_type13final_suspendEv(ptr noundef nonnull align 1 dereferenceable(1) %11) #16
  %110 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %10) #16
  br i1 %110, label %129, label %111

111:                                              ; preds = %109
  store ptr null, ptr %0, align 8
  %112 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -1, ptr %112, align 1
  br label %113

113:                                              ; preds = %111
  call void @_ZL3genv.__await_suspend_wrapper__final(ptr %10, ptr %0) #16
  br label %114

114:                                              ; preds = %113
  br label %115

115:                                              ; preds = %114
  br label %116

116:                                              ; preds = %115
  switch i8 -1, label %139 [
    i8 0, label %129
    i8 1, label %117
  ]

117:                                              ; preds = %116
  br label %118

118:                                              ; preds = %117
  %119 = phi i32 [ 2, %117 ]
  br label %132

120:                                              ; preds = %103
  %121 = landingpad { ptr, i32 }
          cleanup
  %122 = extractvalue { ptr, i32 } %121, 0
  store ptr %122, ptr %4, align 8
  %123 = extractvalue { ptr, i32 } %121, 1
  store i32 %123, ptr %5, align 4
  invoke void @__cxa_end_catch()
          to label %128 unwind label %150

124:                                              ; preds = %106
  %125 = landingpad { ptr, i32 }
          cleanup
  %126 = extractvalue { ptr, i32 } %125, 0
  store ptr %126, ptr %4, align 8
  %127 = extractvalue { ptr, i32 } %125, 1
  store i32 %127, ptr %5, align 4
  br label %141

128:                                              ; preds = %120
  br label %141

129:                                              ; preds = %116, %109
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %10) #16
  br label %130

130:                                              ; preds = %129
  %131 = phi i32 [ 0, %129 ]
  br label %132

132:                                              ; preds = %130, %118
  %133 = phi i32 [ %131, %130 ], [ %119, %118 ]
  switch i32 %133, label %153 [
    i32 0, label %134
    i32 2, label %135
  ]

134:                                              ; preds = %132
  br label %135

135:                                              ; preds = %134, %132, %94, %24
  %136 = icmp ne ptr %0, null
  br i1 %136, label %137, label %138

137:                                              ; preds = %135
  call void @_ZdlPvm(ptr noundef %0, i64 noundef 48) #16
  br label %138

138:                                              ; preds = %137, %135
  br label %139

139:                                              ; preds = %138, %116, %74, %36, %17
  br label %140

140:                                              ; preds = %139
  ret void

141:                                              ; preds = %128, %124
  br label %142

142:                                              ; preds = %141
  store ptr null, ptr %0, align 8
  %143 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -1, ptr %143, align 1
  br label %144

144:                                              ; preds = %142
  br label %145

145:                                              ; preds = %144
  %146 = load ptr, ptr %4, align 8
  %147 = load i32, ptr %5, align 4
  %148 = insertvalue { ptr, i32 } poison, ptr %146, 0
  %149 = insertvalue { ptr, i32 } %148, i32 %147, 1
  resume { ptr, i32 } %149

150:                                              ; preds = %120
  %151 = landingpad { ptr, i32 }
          catch ptr null
  %152 = extractvalue { ptr, i32 } %151, 0
  call void @__clang_call_terminate(ptr %152) #19
  unreachable

153:                                              ; preds = %132, %94, %48, %24
  unreachable

154:                                              ; preds = %12
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL3genv.destroy(ptr noundef nonnull align 8 dereferenceable(48) %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.co, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 24
  %5 = getelementptr inbounds i8, ptr %0, i64 20
  %6 = getelementptr inbounds i8, ptr %0, i64 18
  %7 = getelementptr inbounds i8, ptr %0, i64 32
  %8 = getelementptr inbounds i8, ptr %0, i64 19
  %9 = getelementptr inbounds i8, ptr %0, i64 40
  %10 = getelementptr inbounds i8, ptr %0, i64 41
  %11 = getelementptr inbounds i8, ptr %0, i64 16
  br label %12

12:                                               ; preds = %1
  %13 = getelementptr inbounds i8, ptr %0, i64 17
  %14 = load i2, ptr %13, align 1
  switch i2 %14, label %156 [
    i2 0, label %15
    i2 1, label %33
    i2 -2, label %71
    i2 -1, label %115
  ]

15:                                               ; preds = %12
  br label %16

16:                                               ; preds = %15
  br label %17

17:                                               ; preds = %16
  switch i8 1, label %141 [
    i8 0, label %21
    i8 1, label %18
  ]

18:                                               ; preds = %17
  br label %19

19:                                               ; preds = %18
  %20 = phi i32 [ 2, %18 ]
  br label %24

21:                                               ; preds = %17
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %6) #16
  br label %22

22:                                               ; preds = %21
  %23 = phi i32 [ 0, %21 ]
  br label %24

24:                                               ; preds = %22, %19
  %25 = phi i32 [ %23, %22 ], [ %20, %19 ]
  switch i32 %25, label %155 [
    i32 0, label %26
    i32 2, label %137
  ]

26:                                               ; preds = %24
  %27 = getelementptr inbounds nuw %struct.D, ptr %7, i32 0, i32 0
  store ptr @.str.25, ptr %27, align 8
  %28 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %8) #16
  br i1 %28, label %40, label %29

29:                                               ; preds = %26
  %30 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 1, ptr %30, align 1
  br label %31

31:                                               ; preds = %29
  call void @_ZL3genv.__await_suspend_wrapper__await(ptr %8, ptr %0) #16
  br label %32

32:                                               ; preds = %31
  br label %34

33:                                               ; preds = %12
  br label %34

34:                                               ; preds = %33, %32
  %35 = phi i8 [ -1, %32 ], [ 1, %33 ]
  br label %36

36:                                               ; preds = %34
  switch i8 %35, label %141 [
    i8 0, label %40
    i8 1, label %37
  ]

37:                                               ; preds = %36
  br label %38

38:                                               ; preds = %37
  %39 = phi i32 [ 2, %37 ]
  br label %43

40:                                               ; preds = %36, %26
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %8) #16
  br label %41

41:                                               ; preds = %40
  %42 = phi i32 [ 0, %40 ]
  br label %43

43:                                               ; preds = %41, %38
  %44 = phi i32 [ %42, %41 ], [ %39, %38 ]
  %45 = icmp eq i32 %44, 0
  br i1 %45, label %48, label %46

46:                                               ; preds = %43
  %47 = phi i32 [ %44, %43 ]
  br label %94

48:                                               ; preds = %43
  %49 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 8, ptr %49, align 16
  invoke void @__cxa_throw(ptr %49, ptr @_ZTIi, ptr null) #18
          to label %155 unwind label %50

50:                                               ; preds = %48
  %51 = landingpad { ptr, i32 }
          catch ptr @_ZTIi
          catch ptr null
  %52 = extractvalue { ptr, i32 } %51, 0
  store ptr %52, ptr %4, align 8
  %53 = extractvalue { ptr, i32 } %51, 1
  store i32 %53, ptr %5, align 4
  br label %54

54:                                               ; preds = %50
  %55 = load i32, ptr %5, align 4
  %56 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %57 = icmp eq i32 %55, %56
  br i1 %57, label %58, label %102

58:                                               ; preds = %54
  call void @llvm.lifetime.start.p0(ptr %2) #16
  %59 = load ptr, ptr %4, align 8
  %60 = call ptr @__cxa_begin_catch(ptr %59) #16
  %61 = load i32, ptr %60, align 4
  store i32 %61, ptr %2, align 4
  %62 = load i32, ptr %2, align 4
  %63 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.26, i32 noundef %62)
          to label %64 unwind label %78

64:                                               ; preds = %58
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %2) #16
  br label %65

65:                                               ; preds = %64
  %66 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %9) #16
  br i1 %66, label %82, label %67

67:                                               ; preds = %65
  %68 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -2, ptr %68, align 1
  br label %69

69:                                               ; preds = %67
  call void @_ZL3genv.__await_suspend_wrapper__await2(ptr %9, ptr %0) #16
  br label %70

70:                                               ; preds = %69
  br label %72

71:                                               ; preds = %12
  br label %72

72:                                               ; preds = %71, %70
  %73 = phi i8 [ -1, %70 ], [ 1, %71 ]
  br label %74

74:                                               ; preds = %72
  switch i8 %73, label %141 [
    i8 0, label %82
    i8 1, label %75
  ]

75:                                               ; preds = %74
  br label %76

76:                                               ; preds = %75
  %77 = phi i32 [ 2, %75 ]
  br label %85

78:                                               ; preds = %58
  %79 = landingpad { ptr, i32 }
          catch ptr null
  %80 = extractvalue { ptr, i32 } %79, 0
  store ptr %80, ptr %4, align 8
  %81 = extractvalue { ptr, i32 } %79, 1
  store i32 %81, ptr %5, align 4
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %2) #16
  br label %102

82:                                               ; preds = %74, %65
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %9) #16
  br label %83

83:                                               ; preds = %82
  %84 = phi i32 [ 0, %82 ]
  br label %85

85:                                               ; preds = %83, %76
  %86 = phi i32 [ %84, %83 ], [ %77, %76 ]
  %87 = icmp eq i32 %86, 0
  br i1 %87, label %90, label %88

88:                                               ; preds = %85
  %89 = phi i32 [ %86, %85 ]
  br label %94

90:                                               ; preds = %85
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %91 unwind label %98

91:                                               ; preds = %90
  br label %92

92:                                               ; preds = %91
  %93 = phi i32 [ 0, %91 ]
  br label %94

94:                                               ; preds = %92, %88, %46
  %95 = phi i32 [ %47, %46 ], [ %89, %88 ], [ %93, %92 ]
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %7) #16
  switch i32 %95, label %155 [
    i32 0, label %96
    i32 2, label %137
  ]

96:                                               ; preds = %94
  call void @_ZN2co12promise_type11return_voidEv(ptr noundef nonnull align 1 dereferenceable(1) %11)
  br label %97

97:                                               ; preds = %96
  br label %109

98:                                               ; preds = %90
  %99 = landingpad { ptr, i32 }
          catch ptr null
  %100 = extractvalue { ptr, i32 } %99, 0
  store ptr %100, ptr %4, align 8
  %101 = extractvalue { ptr, i32 } %99, 1
  store i32 %101, ptr %5, align 4
  br label %102

102:                                              ; preds = %98, %78, %54
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %7) #16
  br label %103

103:                                              ; preds = %102
  %104 = load ptr, ptr %4, align 8
  %105 = call ptr @__cxa_begin_catch(ptr %104) #16
  invoke void @_ZN2co12promise_type19unhandled_exceptionEv(ptr noundef nonnull align 1 dereferenceable(1) %11)
          to label %106 unwind label %122

106:                                              ; preds = %103
  invoke void @__cxa_end_catch()
          to label %107 unwind label %126

107:                                              ; preds = %106
  br label %108

108:                                              ; preds = %107
  br label %109

109:                                              ; preds = %108, %97
  call void @_ZN2co12promise_type13final_suspendEv(ptr noundef nonnull align 1 dereferenceable(1) %11) #16
  %110 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %10) #16
  br i1 %110, label %131, label %111

111:                                              ; preds = %109
  store ptr null, ptr %0, align 8
  %112 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -1, ptr %112, align 1
  br label %113

113:                                              ; preds = %111
  call void @_ZL3genv.__await_suspend_wrapper__final(ptr %10, ptr %0) #16
  br label %114

114:                                              ; preds = %113
  br label %116

115:                                              ; preds = %12
  br label %116

116:                                              ; preds = %115, %114
  %117 = phi i8 [ -1, %114 ], [ 1, %115 ]
  br label %118

118:                                              ; preds = %116
  switch i8 %117, label %141 [
    i8 0, label %131
    i8 1, label %119
  ]

119:                                              ; preds = %118
  br label %120

120:                                              ; preds = %119
  %121 = phi i32 [ 2, %119 ]
  br label %134

122:                                              ; preds = %103
  %123 = landingpad { ptr, i32 }
          cleanup
  %124 = extractvalue { ptr, i32 } %123, 0
  store ptr %124, ptr %4, align 8
  %125 = extractvalue { ptr, i32 } %123, 1
  store i32 %125, ptr %5, align 4
  invoke void @__cxa_end_catch()
          to label %130 unwind label %152

126:                                              ; preds = %106
  %127 = landingpad { ptr, i32 }
          cleanup
  %128 = extractvalue { ptr, i32 } %127, 0
  store ptr %128, ptr %4, align 8
  %129 = extractvalue { ptr, i32 } %127, 1
  store i32 %129, ptr %5, align 4
  br label %143

130:                                              ; preds = %122
  br label %143

131:                                              ; preds = %118, %109
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %10) #16
  br label %132

132:                                              ; preds = %131
  %133 = phi i32 [ 0, %131 ]
  br label %134

134:                                              ; preds = %132, %120
  %135 = phi i32 [ %133, %132 ], [ %121, %120 ]
  switch i32 %135, label %155 [
    i32 0, label %136
    i32 2, label %137
  ]

136:                                              ; preds = %134
  br label %137

137:                                              ; preds = %136, %134, %94, %24
  %138 = icmp ne ptr %0, null
  br i1 %138, label %139, label %140

139:                                              ; preds = %137
  call void @_ZdlPvm(ptr noundef %0, i64 noundef 48) #16
  br label %140

140:                                              ; preds = %139, %137
  br label %141

141:                                              ; preds = %140, %118, %74, %36, %17
  br label %142

142:                                              ; preds = %141
  ret void

143:                                              ; preds = %130, %126
  br label %144

144:                                              ; preds = %143
  store ptr null, ptr %0, align 8
  %145 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -1, ptr %145, align 1
  br label %146

146:                                              ; preds = %144
  br label %147

147:                                              ; preds = %146
  %148 = load ptr, ptr %4, align 8
  %149 = load i32, ptr %5, align 4
  %150 = insertvalue { ptr, i32 } poison, ptr %148, 0
  %151 = insertvalue { ptr, i32 } %150, i32 %149, 1
  resume { ptr, i32 } %151

152:                                              ; preds = %122
  %153 = landingpad { ptr, i32 }
          catch ptr null
  %154 = extractvalue { ptr, i32 } %153, 0
  call void @__clang_call_terminate(ptr %154) #19
  unreachable

155:                                              ; preds = %134, %94, %48, %24
  unreachable

156:                                              ; preds = %12
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL3genv.cleanup(ptr noundef nonnull align 8 dereferenceable(48) %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.co, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 24
  %5 = getelementptr inbounds i8, ptr %0, i64 20
  %6 = getelementptr inbounds i8, ptr %0, i64 18
  %7 = getelementptr inbounds i8, ptr %0, i64 32
  %8 = getelementptr inbounds i8, ptr %0, i64 19
  %9 = getelementptr inbounds i8, ptr %0, i64 40
  %10 = getelementptr inbounds i8, ptr %0, i64 41
  %11 = getelementptr inbounds i8, ptr %0, i64 16
  br label %12

12:                                               ; preds = %1
  %13 = getelementptr inbounds i8, ptr %0, i64 17
  %14 = load i2, ptr %13, align 1
  switch i2 %14, label %156 [
    i2 0, label %15
    i2 1, label %33
    i2 -2, label %71
    i2 -1, label %115
  ]

15:                                               ; preds = %12
  br label %16

16:                                               ; preds = %15
  br label %17

17:                                               ; preds = %16
  switch i8 1, label %141 [
    i8 0, label %21
    i8 1, label %18
  ]

18:                                               ; preds = %17
  br label %19

19:                                               ; preds = %18
  %20 = phi i32 [ 2, %18 ]
  br label %24

21:                                               ; preds = %17
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %6) #16
  br label %22

22:                                               ; preds = %21
  %23 = phi i32 [ 0, %21 ]
  br label %24

24:                                               ; preds = %22, %19
  %25 = phi i32 [ %23, %22 ], [ %20, %19 ]
  switch i32 %25, label %155 [
    i32 0, label %26
    i32 2, label %137
  ]

26:                                               ; preds = %24
  %27 = getelementptr inbounds nuw %struct.D, ptr %7, i32 0, i32 0
  store ptr @.str.25, ptr %27, align 8
  %28 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %8) #16
  br i1 %28, label %40, label %29

29:                                               ; preds = %26
  %30 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 1, ptr %30, align 1
  br label %31

31:                                               ; preds = %29
  call void @_ZL3genv.__await_suspend_wrapper__await(ptr %8, ptr %0) #16
  br label %32

32:                                               ; preds = %31
  br label %34

33:                                               ; preds = %12
  br label %34

34:                                               ; preds = %33, %32
  %35 = phi i8 [ -1, %32 ], [ 1, %33 ]
  br label %36

36:                                               ; preds = %34
  switch i8 %35, label %141 [
    i8 0, label %40
    i8 1, label %37
  ]

37:                                               ; preds = %36
  br label %38

38:                                               ; preds = %37
  %39 = phi i32 [ 2, %37 ]
  br label %43

40:                                               ; preds = %36, %26
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %8) #16
  br label %41

41:                                               ; preds = %40
  %42 = phi i32 [ 0, %40 ]
  br label %43

43:                                               ; preds = %41, %38
  %44 = phi i32 [ %42, %41 ], [ %39, %38 ]
  %45 = icmp eq i32 %44, 0
  br i1 %45, label %48, label %46

46:                                               ; preds = %43
  %47 = phi i32 [ %44, %43 ]
  br label %94

48:                                               ; preds = %43
  %49 = call ptr @__cxa_allocate_exception(i64 4) #16
  store i32 8, ptr %49, align 16
  invoke void @__cxa_throw(ptr %49, ptr @_ZTIi, ptr null) #18
          to label %155 unwind label %50

50:                                               ; preds = %48
  %51 = landingpad { ptr, i32 }
          catch ptr @_ZTIi
          catch ptr null
  %52 = extractvalue { ptr, i32 } %51, 0
  store ptr %52, ptr %4, align 8
  %53 = extractvalue { ptr, i32 } %51, 1
  store i32 %53, ptr %5, align 4
  br label %54

54:                                               ; preds = %50
  %55 = load i32, ptr %5, align 4
  %56 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #16
  %57 = icmp eq i32 %55, %56
  br i1 %57, label %58, label %102

58:                                               ; preds = %54
  call void @llvm.lifetime.start.p0(ptr %2) #16
  %59 = load ptr, ptr %4, align 8
  %60 = call ptr @__cxa_begin_catch(ptr %59) #16
  %61 = load i32, ptr %60, align 4
  store i32 %61, ptr %2, align 4
  %62 = load i32, ptr %2, align 4
  %63 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.26, i32 noundef %62)
          to label %64 unwind label %78

64:                                               ; preds = %58
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %2) #16
  br label %65

65:                                               ; preds = %64
  %66 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %9) #16
  br i1 %66, label %82, label %67

67:                                               ; preds = %65
  %68 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -2, ptr %68, align 1
  br label %69

69:                                               ; preds = %67
  call void @_ZL3genv.__await_suspend_wrapper__await2(ptr %9, ptr %0) #16
  br label %70

70:                                               ; preds = %69
  br label %72

71:                                               ; preds = %12
  br label %72

72:                                               ; preds = %71, %70
  %73 = phi i8 [ -1, %70 ], [ 1, %71 ]
  br label %74

74:                                               ; preds = %72
  switch i8 %73, label %141 [
    i8 0, label %82
    i8 1, label %75
  ]

75:                                               ; preds = %74
  br label %76

76:                                               ; preds = %75
  %77 = phi i32 [ 2, %75 ]
  br label %85

78:                                               ; preds = %58
  %79 = landingpad { ptr, i32 }
          catch ptr null
  %80 = extractvalue { ptr, i32 } %79, 0
  store ptr %80, ptr %4, align 8
  %81 = extractvalue { ptr, i32 } %79, 1
  store i32 %81, ptr %5, align 4
  call void @__cxa_end_catch() #16
  call void @llvm.lifetime.end.p0(ptr %2) #16
  br label %102

82:                                               ; preds = %74, %65
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %9) #16
  br label %83

83:                                               ; preds = %82
  %84 = phi i32 [ 0, %82 ]
  br label %85

85:                                               ; preds = %83, %76
  %86 = phi i32 [ %84, %83 ], [ %77, %76 ]
  %87 = icmp eq i32 %86, 0
  br i1 %87, label %90, label %88

88:                                               ; preds = %85
  %89 = phi i32 [ %86, %85 ]
  br label %94

90:                                               ; preds = %85
  invoke void @_ZL4leafi(i32 noundef 1)
          to label %91 unwind label %98

91:                                               ; preds = %90
  br label %92

92:                                               ; preds = %91
  %93 = phi i32 [ 0, %91 ]
  br label %94

94:                                               ; preds = %92, %88, %46
  %95 = phi i32 [ %47, %46 ], [ %89, %88 ], [ %93, %92 ]
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %7) #16
  switch i32 %95, label %155 [
    i32 0, label %96
    i32 2, label %137
  ]

96:                                               ; preds = %94
  call void @_ZN2co12promise_type11return_voidEv(ptr noundef nonnull align 1 dereferenceable(1) %11)
  br label %97

97:                                               ; preds = %96
  br label %109

98:                                               ; preds = %90
  %99 = landingpad { ptr, i32 }
          catch ptr null
  %100 = extractvalue { ptr, i32 } %99, 0
  store ptr %100, ptr %4, align 8
  %101 = extractvalue { ptr, i32 } %99, 1
  store i32 %101, ptr %5, align 4
  br label %102

102:                                              ; preds = %98, %78, %54
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %7) #16
  br label %103

103:                                              ; preds = %102
  %104 = load ptr, ptr %4, align 8
  %105 = call ptr @__cxa_begin_catch(ptr %104) #16
  invoke void @_ZN2co12promise_type19unhandled_exceptionEv(ptr noundef nonnull align 1 dereferenceable(1) %11)
          to label %106 unwind label %122

106:                                              ; preds = %103
  invoke void @__cxa_end_catch()
          to label %107 unwind label %126

107:                                              ; preds = %106
  br label %108

108:                                              ; preds = %107
  br label %109

109:                                              ; preds = %108, %97
  call void @_ZN2co12promise_type13final_suspendEv(ptr noundef nonnull align 1 dereferenceable(1) %11) #16
  %110 = call noundef zeroext i1 @_ZNKSt7__n486114suspend_always11await_readyEv(ptr noundef nonnull align 1 dereferenceable(1) %10) #16
  br i1 %110, label %131, label %111

111:                                              ; preds = %109
  store ptr null, ptr %0, align 8
  %112 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -1, ptr %112, align 1
  br label %113

113:                                              ; preds = %111
  call void @_ZL3genv.__await_suspend_wrapper__final(ptr %10, ptr %0) #16
  br label %114

114:                                              ; preds = %113
  br label %116

115:                                              ; preds = %12
  br label %116

116:                                              ; preds = %115, %114
  %117 = phi i8 [ -1, %114 ], [ 1, %115 ]
  br label %118

118:                                              ; preds = %116
  switch i8 %117, label %141 [
    i8 0, label %131
    i8 1, label %119
  ]

119:                                              ; preds = %118
  br label %120

120:                                              ; preds = %119
  %121 = phi i32 [ 2, %119 ]
  br label %134

122:                                              ; preds = %103
  %123 = landingpad { ptr, i32 }
          cleanup
  %124 = extractvalue { ptr, i32 } %123, 0
  store ptr %124, ptr %4, align 8
  %125 = extractvalue { ptr, i32 } %123, 1
  store i32 %125, ptr %5, align 4
  invoke void @__cxa_end_catch()
          to label %130 unwind label %152

126:                                              ; preds = %106
  %127 = landingpad { ptr, i32 }
          cleanup
  %128 = extractvalue { ptr, i32 } %127, 0
  store ptr %128, ptr %4, align 8
  %129 = extractvalue { ptr, i32 } %127, 1
  store i32 %129, ptr %5, align 4
  br label %143

130:                                              ; preds = %122
  br label %143

131:                                              ; preds = %118, %109
  call void @_ZNKSt7__n486114suspend_always12await_resumeEv(ptr noundef nonnull align 1 dereferenceable(1) %10) #16
  br label %132

132:                                              ; preds = %131
  %133 = phi i32 [ 0, %131 ]
  br label %134

134:                                              ; preds = %132, %120
  %135 = phi i32 [ %133, %132 ], [ %121, %120 ]
  switch i32 %135, label %155 [
    i32 0, label %136
    i32 2, label %137
  ]

136:                                              ; preds = %134
  br label %137

137:                                              ; preds = %136, %134, %94, %24
  %138 = icmp ne ptr null, null
  br i1 %138, label %139, label %140

139:                                              ; preds = %137
  call void @_ZdlPvm(ptr noundef null, i64 noundef 48) #16
  br label %140

140:                                              ; preds = %139, %137
  br label %141

141:                                              ; preds = %140, %118, %74, %36, %17
  br label %142

142:                                              ; preds = %141
  ret void

143:                                              ; preds = %130, %126
  br label %144

144:                                              ; preds = %143
  store ptr null, ptr %0, align 8
  %145 = getelementptr inbounds i8, ptr %0, i64 17
  store i2 -1, ptr %145, align 1
  br label %146

146:                                              ; preds = %144
  br label %147

147:                                              ; preds = %146
  %148 = load ptr, ptr %4, align 8
  %149 = load i32, ptr %5, align 4
  %150 = insertvalue { ptr, i32 } poison, ptr %148, 0
  %151 = insertvalue { ptr, i32 } %150, i32 %149, 1
  resume { ptr, i32 } %151

152:                                              ; preds = %122
  %153 = landingpad { ptr, i32 }
          catch ptr null
  %154 = extractvalue { ptr, i32 } %153, 0
  call void @__clang_call_terminate(ptr %154) #19
  unreachable

155:                                              ; preds = %134, %94, %48, %24
  unreachable

156:                                              ; preds = %12
  unreachable
}

attributes #0 = { mustprogress noinline norecurse optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nounwind "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { mustprogress noinline optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { returns_twice "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { mustprogress noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { noreturn "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { nounwind memory(none) }
attributes #8 = { noinline noreturn nounwind sspstrong uwtable "frame-pointer"="all" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #9 = { mustprogress noinline noreturn optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #10 = { nocallback nofree nosync nounwind willreturn memory(argmem: write) }
attributes #11 = { nobuiltin nounwind "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #12 = { nobuiltin allocsize(0) "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #13 = { nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #14 = { alwaysinline mustprogress sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "sample-profile-suffix-elision-policy"="selected" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #15 = { noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #16 = { nounwind }
attributes #17 = { returns_twice }
attributes #18 = { noreturn }
attributes #19 = { noreturn nounwind }
attributes #20 = { allocsize(0) }
attributes #21 = { builtin nounwind }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 4, !"probe-stack", !"inline-asm"}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"Alpine clang version 23.1.5"}
!6 = distinct !{!6, !7}
!7 = !{!"llvm.loop.mustprogress"}
!8 = !{}
!9 = !{i64 8}
!10 = distinct !{!10, !7}
