; eh-search-1224: test/core/kernel/llvm-rt-search-spec.cpp (the search phase at exception specifications) by clang 23.1.5 (-std=c++14 -O0), its path and
; target lines cut; linked with C++'s lowered runtime (bin/core-kernel llvm-native --runtime). The lines are clang's own program's, and g++ 15.2's.
;   0: ~leaf ~none ~leaf ~ints end ~one
;   1: handler 1
;   2: ~leaf ~ints int end ~one
;   3: ~leaf ~none unexpected handler 1
;   4: ~leaf ~ints unexpected handler 1
;   5: ~leaf ~ints unexpected int end ~one
;   6: ~leaf ~ints unexpected handler 1
;   7: ~leaf ~ints unexpected handler 1
;   8: ~leaf ~bad unexpected bad end ~one
;   9: ~leaf ~bad unexpected handler 1
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"

%struct.__jmp_buf_tag = type { [8 x i64], i64, [16 x i64] }
%"class.std::__exception_ptr::exception_ptr" = type { ptr }
%struct.D = type { ptr }

$_ZNSt15__exception_ptrneERKNS_13exception_ptrES2_ = comdat any

$_ZNSt15__exception_ptr13exception_ptrC2EDn = comdat any

$_ZNSt15__exception_ptr13exception_ptrD2Ev = comdat any

$_ZN1CC2Ev = comdat any

$_ZN1CD2Ev = comdat any

$_ZN1BC2Ev = comdat any

$_ZN1CD0Ev = comdat any

$_ZN1BD2Ev = comdat any

$_ZN1BD0Ev = comdat any

$__clang_call_terminate = comdat any

$_ZN1DD2Ev = comdat any

$_ZTI1C = comdat any

$_ZTS1C = comdat any

$_ZTI1B = comdat any

$_ZTS1B = comdat any

$_ZTV1C = comdat any

$_ZTV1B = comdat any

@_ZL3top = internal global [1 x %struct.__jmp_buf_tag] zeroinitializer, align 16
@.str = private unnamed_addr constant [4 x i8] c"%d:\00", align 1
@.str.1 = private unnamed_addr constant [2 x i8] c"\0A\00", align 1
@.str.2 = private unnamed_addr constant [12 x i8] c" handler %d\00", align 1
@.str.3 = private unnamed_addr constant [12 x i8] c" unexpected\00", align 1
@_ZL1u = internal global i32 0, align 4
@_ZTIi = external constant ptr
@_ZTI1C = linkonce_odr dso_local constant { ptr, ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv120__si_class_type_infoE, i64 2), ptr @_ZTS1C, ptr @_ZTI1B }, comdat, align 8
@_ZTVN10__cxxabiv120__si_class_type_infoE = external global [0 x ptr]
@_ZTS1C = linkonce_odr dso_local constant [3 x i8] c"1C\00", comdat, align 1
@_ZTI1B = linkonce_odr dso_local constant { ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv117__class_type_infoE, i64 2), ptr @_ZTS1B }, comdat, align 8
@_ZTVN10__cxxabiv117__class_type_infoE = external global [0 x ptr]
@_ZTS1B = linkonce_odr dso_local constant [3 x i8] c"1B\00", comdat, align 1
@_ZTV1C = linkonce_odr dso_local constant { [4 x ptr] } { [4 x ptr] [ptr null, ptr @_ZTI1C, ptr @_ZN1CD2Ev, ptr @_ZN1CD0Ev] }, comdat, align 8
@_ZTV1B = linkonce_odr dso_local constant { [4 x ptr] } { [4 x ptr] [ptr null, ptr @_ZTI1B, ptr @_ZN1BD2Ev, ptr @_ZN1BD0Ev] }, comdat, align 8
@.str.4 = private unnamed_addr constant [4 x i8] c"one\00", align 1
@.str.5 = private unnamed_addr constant [5 x i8] c" int\00", align 1
@.str.6 = private unnamed_addr constant [4 x i8] c" no\00", align 1
@_ZTISt13bad_exception = external constant ptr
@.str.7 = private unnamed_addr constant [5 x i8] c" bad\00", align 1
@.str.8 = private unnamed_addr constant [5 x i8] c" end\00", align 1
@.str.9 = private unnamed_addr constant [5 x i8] c"none\00", align 1
@.str.10 = private unnamed_addr constant [5 x i8] c"leaf\00", align 1
@.str.11 = private unnamed_addr constant [5 x i8] c"ints\00", align 1
@.str.12 = private unnamed_addr constant [4 x i8] c"bad\00", align 1
@.str.13 = private unnamed_addr constant [5 x i8] c" ~%s\00", align 1

; Function Attrs: mustprogress noinline norecurse optnone sspstrong uwtable
define dso_local noundef i32 @main() #0 {
  %1 = alloca i32, align 4
  %2 = alloca i32, align 4
  store i32 0, ptr %1, align 4
  %3 = call noundef ptr @_ZSt13set_terminatePFvvE(ptr noundef @_ZL1hv) #12
  %4 = call noundef ptr @_ZSt14set_unexpectedPFvvE(ptr noundef @_ZL2unv) #12
  store volatile i32 0, ptr %2, align 4
  br label %5

5:                                                ; preds = %17, %0
  %6 = load volatile i32, ptr %2, align 4
  %7 = icmp slt i32 %6, 10
  br i1 %7, label %8, label %20

8:                                                ; preds = %5
  %9 = call i32 @setjmp(ptr noundef @_ZL3top) #13
  %10 = icmp ne i32 %9, 0
  br i1 %10, label %15, label %11

11:                                               ; preds = %8
  %12 = load volatile i32, ptr %2, align 4
  %13 = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %12)
  %14 = load volatile i32, ptr %2, align 4
  call void @_ZL3onei(i32 noundef %14)
  br label %15

15:                                               ; preds = %11, %8
  %16 = call i32 (ptr, ...) @printf(ptr noundef @.str.1)
  br label %17

17:                                               ; preds = %15
  %18 = load volatile i32, ptr %2, align 4
  %19 = add nsw i32 %18, 1
  store volatile i32 %19, ptr %2, align 4
  br label %5, !llvm.loop !6

20:                                               ; preds = %5
  %21 = load i32, ptr %1, align 4
  ret i32 %21
}

; Function Attrs: nounwind
declare noundef ptr @_ZSt13set_terminatePFvvE(ptr noundef) #1

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL1hv() #2 personality ptr @__gxx_personality_v0 {
  %1 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %2 = alloca %"class.std::__exception_ptr::exception_ptr", align 8
  %3 = alloca ptr, align 8
  %4 = alloca i32, align 4
  call void @_ZSt17current_exceptionv(ptr dead_on_unwind writable sret(%"class.std::__exception_ptr::exception_ptr") align 8 %1) #12
  call void @_ZNSt15__exception_ptr13exception_ptrC2EDn(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr null) #12
  %5 = call noundef zeroext i1 @_ZNSt15__exception_ptrneERKNS_13exception_ptrES2_(ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 8 dereferenceable(8) %2) #12
  %6 = zext i1 %5 to i32
  %7 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.2, i32 noundef %6)
          to label %8 unwind label %9

8:                                                ; preds = %0
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %2) #12
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %1) #12
  call void @longjmp(ptr noundef @_ZL3top, i32 noundef 1) #14
  unreachable

9:                                                ; preds = %0
  %10 = landingpad { ptr, i32 }
          cleanup
  %11 = extractvalue { ptr, i32 } %10, 0
  store ptr %11, ptr %3, align 8
  %12 = extractvalue { ptr, i32 } %10, 1
  store i32 %12, ptr %4, align 4
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %2) #12
  call void @_ZNSt15__exception_ptr13exception_ptrD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %1) #12
  br label %13

13:                                               ; preds = %9
  %14 = load ptr, ptr %3, align 8
  %15 = load i32, ptr %4, align 4
  %16 = insertvalue { ptr, i32 } poison, ptr %14, 0
  %17 = insertvalue { ptr, i32 } %16, i32 %15, 1
  resume { ptr, i32 } %17
}

; Function Attrs: nounwind
declare noundef ptr @_ZSt14set_unexpectedPFvvE(ptr noundef) #1

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL2unv() #2 {
  %1 = call i32 (ptr, ...) @printf(ptr noundef @.str.3)
  %2 = load i32, ptr @_ZL1u, align 4
  %3 = icmp eq i32 %2, 1
  br i1 %3, label %4, label %6

4:                                                ; preds = %0
  %5 = call ptr @__cxa_allocate_exception(i64 4) #12
  store i32 1, ptr %5, align 16
  call void @__cxa_throw(ptr %5, ptr @_ZTIi, ptr null) #14
  unreachable

6:                                                ; preds = %0
  %7 = load i32, ptr @_ZL1u, align 4
  %8 = icmp eq i32 %7, 2
  br i1 %8, label %9, label %11

9:                                                ; preds = %6
  %10 = call ptr @__cxa_allocate_exception(i64 8) #12
  call void @llvm.memset.p0.i64(ptr align 16 %10, i8 0, i64 8, i1 false)
  call void @_ZN1CC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %10) #12
  call void @__cxa_throw(ptr %10, ptr @_ZTI1C, ptr @_ZN1CD2Ev) #14
  unreachable

11:                                               ; preds = %6
  %12 = load i32, ptr @_ZL1u, align 4
  %13 = icmp eq i32 %12, 3
  br i1 %13, label %14, label %15

14:                                               ; preds = %11
  call void @_ZSt9terminatev() #15
  unreachable

15:                                               ; preds = %11
  ret void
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
  %8 = alloca ptr, align 8
  %9 = alloca ptr, align 8
  store i32 %0, ptr %2, align 4
  %10 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.4, ptr %10, align 8
  %11 = load i32, ptr %2, align 4
  switch i32 %11, label %113 [
    i32 0, label %12
    i32 1, label %18
    i32 2, label %20
    i32 3, label %41
    i32 4, label %42
    i32 5, label %44
    i32 6, label %65
    i32 7, label %67
    i32 8, label %89
    i32 9, label %111
  ]

12:                                               ; preds = %1
  call void @_ZL4nonei(i32 noundef 0) #12
  invoke void @_ZL4intsi(i32 noundef 0)
          to label %13 unwind label %14

13:                                               ; preds = %12
  br label %113

14:                                               ; preds = %113, %111, %103, %81, %65, %42, %18, %12
  %15 = landingpad { ptr, i32 }
          cleanup
  %16 = extractvalue { ptr, i32 } %15, 0
  store ptr %16, ptr %4, align 8
  %17 = extractvalue { ptr, i32 } %15, 1
  store i32 %17, ptr %5, align 4
  br label %116

18:                                               ; preds = %1
  invoke void @_ZL4intsi(i32 noundef 1)
          to label %19 unwind label %14

19:                                               ; preds = %18
  br label %113

20:                                               ; preds = %1
  invoke void @_ZL4intsi(i32 noundef 1)
          to label %21 unwind label %22

21:                                               ; preds = %20
  br label %36

22:                                               ; preds = %20
  %23 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %24 = extractvalue { ptr, i32 } %23, 0
  store ptr %24, ptr %4, align 8
  %25 = extractvalue { ptr, i32 } %23, 1
  store i32 %25, ptr %5, align 4
  br label %26

26:                                               ; preds = %22
  %27 = load i32, ptr %5, align 4
  %28 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #12
  %29 = icmp eq i32 %27, %28
  br i1 %29, label %30, label %116

30:                                               ; preds = %26
  %31 = load ptr, ptr %4, align 8
  %32 = call ptr @__cxa_begin_catch(ptr %31) #12
  %33 = load i32, ptr %32, align 4
  store i32 %33, ptr %6, align 4
  %34 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.5)
          to label %35 unwind label %37

35:                                               ; preds = %30
  call void @__cxa_end_catch() #12
  br label %36

36:                                               ; preds = %35, %21
  br label %113

37:                                               ; preds = %30
  %38 = landingpad { ptr, i32 }
          cleanup
  %39 = extractvalue { ptr, i32 } %38, 0
  store ptr %39, ptr %4, align 8
  %40 = extractvalue { ptr, i32 } %38, 1
  store i32 %40, ptr %5, align 4
  call void @__cxa_end_catch() #12
  br label %116

41:                                               ; preds = %1
  store i32 0, ptr @_ZL1u, align 4
  call void @_ZL4nonei(i32 noundef 1) #12
  br label %113

42:                                               ; preds = %1
  store i32 3, ptr @_ZL1u, align 4
  invoke void @_ZL4intsi(i32 noundef 2)
          to label %43 unwind label %14

43:                                               ; preds = %42
  br label %113

44:                                               ; preds = %1
  store i32 1, ptr @_ZL1u, align 4
  invoke void @_ZL4intsi(i32 noundef 2)
          to label %45 unwind label %46

45:                                               ; preds = %44
  br label %60

46:                                               ; preds = %44
  %47 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTIi
  %48 = extractvalue { ptr, i32 } %47, 0
  store ptr %48, ptr %4, align 8
  %49 = extractvalue { ptr, i32 } %47, 1
  store i32 %49, ptr %5, align 4
  br label %50

50:                                               ; preds = %46
  %51 = load i32, ptr %5, align 4
  %52 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi) #12
  %53 = icmp eq i32 %51, %52
  br i1 %53, label %54, label %116

54:                                               ; preds = %50
  %55 = load ptr, ptr %4, align 8
  %56 = call ptr @__cxa_begin_catch(ptr %55) #12
  %57 = load i32, ptr %56, align 4
  store i32 %57, ptr %7, align 4
  %58 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.5)
          to label %59 unwind label %61

59:                                               ; preds = %54
  call void @__cxa_end_catch() #12
  br label %60

60:                                               ; preds = %59, %45
  br label %113

61:                                               ; preds = %54
  %62 = landingpad { ptr, i32 }
          cleanup
  %63 = extractvalue { ptr, i32 } %62, 0
  store ptr %63, ptr %4, align 8
  %64 = extractvalue { ptr, i32 } %62, 1
  store i32 %64, ptr %5, align 4
  call void @__cxa_end_catch() #12
  br label %116

65:                                               ; preds = %1
  store i32 1, ptr @_ZL1u, align 4
  invoke void @_ZL4intsi(i32 noundef 2)
          to label %66 unwind label %14

66:                                               ; preds = %65
  br label %113

67:                                               ; preds = %1
  store i32 2, ptr @_ZL1u, align 4
  invoke void @_ZL4intsi(i32 noundef 2)
          to label %68 unwind label %69

68:                                               ; preds = %67
  br label %83

69:                                               ; preds = %67
  %70 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTI1B
  %71 = extractvalue { ptr, i32 } %70, 0
  store ptr %71, ptr %4, align 8
  %72 = extractvalue { ptr, i32 } %70, 1
  store i32 %72, ptr %5, align 4
  br label %73

73:                                               ; preds = %69
  %74 = load i32, ptr %5, align 4
  %75 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1B) #12
  %76 = icmp eq i32 %74, %75
  br i1 %76, label %77, label %116

77:                                               ; preds = %73
  %78 = load ptr, ptr %4, align 8
  %79 = call ptr @__cxa_begin_catch(ptr %78) #12
  store ptr %79, ptr %8, align 8
  %80 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.6)
          to label %81 unwind label %84

81:                                               ; preds = %77
  invoke void @__cxa_end_catch()
          to label %82 unwind label %14

82:                                               ; preds = %81
  br label %83

83:                                               ; preds = %82, %68
  br label %113

84:                                               ; preds = %77
  %85 = landingpad { ptr, i32 }
          cleanup
  %86 = extractvalue { ptr, i32 } %85, 0
  store ptr %86, ptr %4, align 8
  %87 = extractvalue { ptr, i32 } %85, 1
  store i32 %87, ptr %5, align 4
  invoke void @__cxa_end_catch()
          to label %88 unwind label %122

88:                                               ; preds = %84
  br label %116

89:                                               ; preds = %1
  store i32 2, ptr @_ZL1u, align 4
  invoke void @_ZL3badi(i32 noundef 1)
          to label %90 unwind label %91

90:                                               ; preds = %89
  br label %105

91:                                               ; preds = %89
  %92 = landingpad { ptr, i32 }
          cleanup
          catch ptr @_ZTISt13bad_exception
  %93 = extractvalue { ptr, i32 } %92, 0
  store ptr %93, ptr %4, align 8
  %94 = extractvalue { ptr, i32 } %92, 1
  store i32 %94, ptr %5, align 4
  br label %95

95:                                               ; preds = %91
  %96 = load i32, ptr %5, align 4
  %97 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTISt13bad_exception) #12
  %98 = icmp eq i32 %96, %97
  br i1 %98, label %99, label %116

99:                                               ; preds = %95
  %100 = load ptr, ptr %4, align 8
  %101 = call ptr @__cxa_begin_catch(ptr %100) #12
  store ptr %101, ptr %9, align 8
  %102 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.7)
          to label %103 unwind label %106

103:                                              ; preds = %99
  invoke void @__cxa_end_catch()
          to label %104 unwind label %14

104:                                              ; preds = %103
  br label %105

105:                                              ; preds = %104, %90
  br label %113

106:                                              ; preds = %99
  %107 = landingpad { ptr, i32 }
          cleanup
  %108 = extractvalue { ptr, i32 } %107, 0
  store ptr %108, ptr %4, align 8
  %109 = extractvalue { ptr, i32 } %107, 1
  store i32 %109, ptr %5, align 4
  invoke void @__cxa_end_catch()
          to label %110 unwind label %122

110:                                              ; preds = %106
  br label %116

111:                                              ; preds = %1
  store i32 2, ptr @_ZL1u, align 4
  invoke void @_ZL3badi(i32 noundef 1)
          to label %112 unwind label %14

112:                                              ; preds = %111
  br label %113

113:                                              ; preds = %1, %112, %105, %83, %66, %60, %43, %41, %36, %19, %13
  %114 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.8)
          to label %115 unwind label %14

115:                                              ; preds = %113
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  ret void

116:                                              ; preds = %110, %95, %88, %73, %61, %50, %37, %26, %14
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  br label %117

117:                                              ; preds = %116
  %118 = load ptr, ptr %4, align 8
  %119 = load i32, ptr %5, align 4
  %120 = insertvalue { ptr, i32 } poison, ptr %118, 0
  %121 = insertvalue { ptr, i32 } %120, i32 %119, 1
  resume { ptr, i32 } %121

122:                                              ; preds = %106, %84
  %123 = landingpad { ptr, i32 }
          catch ptr null
  %124 = extractvalue { ptr, i32 } %123, 0
  call void @__clang_call_terminate(ptr %124) #16
  unreachable
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local noundef zeroext i1 @_ZNSt15__exception_ptrneERKNS_13exception_ptrES2_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #5 comdat {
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
  %11 = icmp ne ptr %7, %10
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
  call void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8) %3) #12
  br label %8

8:                                                ; preds = %7, %1
  ret void
}

; Function Attrs: noreturn
declare void @longjmp(ptr noundef, i32 noundef) #6

; Function Attrs: nounwind
declare void @_ZNSt15__exception_ptr13exception_ptr10_M_releaseEv(ptr noundef nonnull align 8 dereferenceable(8)) #1

declare ptr @__cxa_allocate_exception(i64)

declare void @__cxa_throw(ptr, ptr, ptr)

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: write)
declare void @llvm.memset.p0.i64(ptr writeonly captures(none), i8, i64, i1 immarg) #7

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1CC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  call void @_ZN1BC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #12
  store ptr getelementptr inbounds inrange(-16, 16) ({ [4 x ptr] }, ptr @_ZTV1C, i32 0, i32 0, i32 2), ptr %3, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1CD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #5 comdat align 2 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  call void @_ZN1BD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  ret void
}

; Function Attrs: cold noreturn nounwind
declare void @_ZSt9terminatev() #8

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
  call void @_ZN1CD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  call void @_ZdlPvm(ptr noundef %3, i64 noundef 8) #17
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
  call void @_ZN1BD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  call void @_ZdlPvm(ptr noundef %3, i64 noundef 8) #17
  ret void
}

; Function Attrs: nobuiltin nounwind
declare void @_ZdlPvm(ptr noundef, i64 noundef) #9

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define internal void @_ZL4nonei(i32 noundef %0) #5 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  %6 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.9, ptr %6, align 8
  %7 = load i32, ptr %2, align 4
  invoke void @_ZL4leafi(i32 noundef %7)
          to label %8 unwind label %9

8:                                                ; preds = %1
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  ret void

9:                                                ; preds = %1
  %10 = landingpad { ptr, i32 }
          cleanup
          filter [0 x ptr] zeroinitializer
  %11 = extractvalue { ptr, i32 } %10, 0
  store ptr %11, ptr %4, align 8
  %12 = extractvalue { ptr, i32 } %10, 1
  store i32 %12, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  br label %13

13:                                               ; preds = %9
  %14 = load ptr, ptr %4, align 8
  call void @__cxa_call_unexpected(ptr %14) #14
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL4intsi(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  %6 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.11, ptr %6, align 8
  %7 = load i32, ptr %2, align 4
  invoke void @_ZL4leafi(i32 noundef %7)
          to label %8 unwind label %9

8:                                                ; preds = %1
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  ret void

9:                                                ; preds = %1
  %10 = landingpad { ptr, i32 }
          cleanup
          filter [1 x ptr] [ptr @_ZTIi]
  %11 = extractvalue { ptr, i32 } %10, 0
  store ptr %11, ptr %4, align 8
  %12 = extractvalue { ptr, i32 } %10, 1
  store i32 %12, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  br label %13

13:                                               ; preds = %9
  %14 = load i32, ptr %5, align 4
  %15 = icmp slt i32 %14, 0
  br i1 %15, label %16, label %18

16:                                               ; preds = %13
  %17 = load ptr, ptr %4, align 8
  call void @__cxa_call_unexpected(ptr %17) #14
  unreachable

18:                                               ; preds = %13
  %19 = load ptr, ptr %4, align 8
  %20 = load i32, ptr %5, align 4
  %21 = insertvalue { ptr, i32 } poison, ptr %19, 0
  %22 = insertvalue { ptr, i32 } %21, i32 %20, 1
  resume { ptr, i32 } %22
}

; Function Attrs: nounwind memory(none)
declare i32 @llvm.eh.typeid.for.p0(ptr) #10

declare ptr @__cxa_begin_catch(ptr)

declare void @__cxa_end_catch()

; Function Attrs: noinline noreturn nounwind sspstrong uwtable
define linkonce_odr hidden void @__clang_call_terminate(ptr noundef %0) #11 comdat {
  %2 = call ptr @__cxa_begin_catch(ptr %0) #12
  call void @_ZSt9terminatev() #16
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL3badi(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  %6 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.12, ptr %6, align 8
  %7 = load i32, ptr %2, align 4
  invoke void @_ZL4leafi(i32 noundef %7)
          to label %8 unwind label %9

8:                                                ; preds = %1
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  ret void

9:                                                ; preds = %1
  %10 = landingpad { ptr, i32 }
          cleanup
          filter [1 x ptr] [ptr @_ZTISt13bad_exception]
  %11 = extractvalue { ptr, i32 } %10, 0
  store ptr %11, ptr %4, align 8
  %12 = extractvalue { ptr, i32 } %10, 1
  store i32 %12, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  br label %13

13:                                               ; preds = %9
  %14 = load i32, ptr %5, align 4
  %15 = icmp slt i32 %14, 0
  br i1 %15, label %16, label %18

16:                                               ; preds = %13
  %17 = load ptr, ptr %4, align 8
  call void @__cxa_call_unexpected(ptr %17) #14
  unreachable

18:                                               ; preds = %13
  %19 = load ptr, ptr %4, align 8
  %20 = load i32, ptr %5, align 4
  %21 = insertvalue { ptr, i32 } poison, ptr %19, 0
  %22 = insertvalue { ptr, i32 } %21, i32 %20, 1
  resume { ptr, i32 } %22
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define linkonce_odr dso_local void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %0) unnamed_addr #5 comdat align 2 personality ptr @__gxx_personality_v0 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = invoke i32 (ptr, ...) @printf(ptr noundef @.str.13, ptr noundef %5)
          to label %7 unwind label %8

7:                                                ; preds = %1
  ret void

8:                                                ; preds = %1
  %9 = landingpad { ptr, i32 }
          catch ptr null
  %10 = extractvalue { ptr, i32 } %9, 0
  call void @__clang_call_terminate(ptr %10) #16
  unreachable
}

; Function Attrs: mustprogress noinline optnone sspstrong uwtable
define internal void @_ZL4leafi(i32 noundef %0) #2 personality ptr @__gxx_personality_v0 {
  %2 = alloca i32, align 4
  %3 = alloca %struct.D, align 8
  %4 = alloca ptr, align 8
  %5 = alloca i32, align 4
  store i32 %0, ptr %2, align 4
  %6 = getelementptr inbounds nuw %struct.D, ptr %3, i32 0, i32 0
  store ptr @.str.10, ptr %6, align 8
  %7 = load i32, ptr %2, align 4
  %8 = icmp eq i32 %7, 1
  br i1 %8, label %9, label %15

9:                                                ; preds = %1
  %10 = call ptr @__cxa_allocate_exception(i64 4) #12
  store i32 1, ptr %10, align 16
  invoke void @__cxa_throw(ptr %10, ptr @_ZTIi, ptr null) #14
          to label %26 unwind label %11

11:                                               ; preds = %18, %9
  %12 = landingpad { ptr, i32 }
          cleanup
  %13 = extractvalue { ptr, i32 } %12, 0
  store ptr %13, ptr %4, align 8
  %14 = extractvalue { ptr, i32 } %12, 1
  store i32 %14, ptr %5, align 4
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  br label %21

15:                                               ; preds = %1
  %16 = load i32, ptr %2, align 4
  %17 = icmp eq i32 %16, 2
  br i1 %17, label %18, label %20

18:                                               ; preds = %15
  %19 = call ptr @__cxa_allocate_exception(i64 8) #12
  call void @llvm.memset.p0.i64(ptr align 16 %19, i8 0, i64 8, i1 false)
  call void @_ZN1CC2Ev(ptr noundef nonnull align 8 dereferenceable(8) %19) #12
  invoke void @__cxa_throw(ptr %19, ptr @_ZTI1C, ptr @_ZN1CD2Ev) #14
          to label %26 unwind label %11

20:                                               ; preds = %15
  call void @_ZN1DD2Ev(ptr noundef nonnull align 8 dead_on_return(8) dereferenceable(8) %3) #12
  ret void

21:                                               ; preds = %11
  %22 = load ptr, ptr %4, align 8
  %23 = load i32, ptr %5, align 4
  %24 = insertvalue { ptr, i32 } poison, ptr %22, 0
  %25 = insertvalue { ptr, i32 } %24, i32 %23, 1
  resume { ptr, i32 } %25

26:                                               ; preds = %18, %9
  unreachable
}

declare void @__cxa_call_unexpected(ptr)

attributes #0 = { mustprogress noinline norecurse optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nounwind "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { mustprogress noinline optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { returns_twice "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { mustprogress noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { noreturn "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { nocallback nofree nosync nounwind willreturn memory(argmem: write) }
attributes #8 = { cold noreturn nounwind "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #9 = { nobuiltin nounwind "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #10 = { nounwind memory(none) }
attributes #11 = { noinline noreturn nounwind sspstrong uwtable "frame-pointer"="all" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #12 = { nounwind }
attributes #13 = { returns_twice }
attributes #14 = { noreturn }
attributes #15 = { cold noreturn nounwind }
attributes #16 = { noreturn nounwind }
attributes #17 = { builtin nounwind }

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
