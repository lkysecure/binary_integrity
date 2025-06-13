; ModuleID = 'dummy.c'
source_filename = "dummy.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

@hash_table_0 = dso_local constant [3 x i32] [i32 -559038737, i32 -559038737, i32 -559038737], section ".rodata", align 4
@hash_table_1 = dso_local constant [3 x i32] [i32 -559038737, i32 -559038737, i32 -559038737], section ".rodata", align 4
@hash_table_2 = dso_local constant [3 x i32] [i32 -559038737, i32 -559038737, i32 -559038737], section ".rodata", align 4

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @binary_integrity_0() #0 {
  %1 = alloca i32*, align 8
  %2 = alloca i64, align 8
  %3 = alloca i32*, align 8
  %4 = alloca i32*, align 8
  %5 = alloca i32, align 4
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_0, i64 0, i64 0), i32** %1, align 8
  %6 = load i32*, i32** %1, align 8
  %7 = load i32, i32* %6, align 4
  %8 = zext i32 %7 to i64
  store i64 %8, i64* %2, align 8
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_0, i64 0, i64 1), i32** %3, align 8
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_0, i64 0, i64 2), i32** %4, align 8
  store i32 5381, i32* %5, align 4
  br label %9

9:                                                ; preds = %15, %0
  %10 = load i64, i64* %2, align 8
  %11 = load i32*, i32** %3, align 8
  %12 = load i32, i32* %11, align 4
  %13 = zext i32 %12 to i64
  %14 = icmp ult i64 %10, %13
  br i1 %14, label %15, label %27

15:                                               ; preds = %9
  %16 = load i32, i32* %5, align 4
  %17 = shl i32 %16, 5
  %18 = load i32, i32* %5, align 4
  %19 = add i32 %18, %17
  store i32 %19, i32* %5, align 4
  %20 = load i64, i64* %2, align 8
  %21 = add i64 %20, 1
  store i64 %21, i64* %2, align 8
  %22 = inttoptr i64 %20 to i8*
  %23 = load i8, i8* %22, align 1
  %24 = zext i8 %23 to i32
  %25 = load i32, i32* %5, align 4
  %26 = xor i32 %25, %24
  store i32 %26, i32* %5, align 4
  br label %9, !llvm.loop !4

27:                                               ; preds = %9
  %28 = load i32, i32* %5, align 4
  %29 = load i32*, i32** %4, align 8
  %30 = load i32, i32* %29, align 4
  %31 = icmp ne i32 %28, %30
  br i1 %31, label %32, label %33

32:                                               ; preds = %27
  call void @llvm.trap()
  br label %33

33:                                               ; preds = %32, %27
  ret void
}

; Function Attrs: cold noreturn nounwind
declare void @llvm.trap() #1

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @binary_integrity_1() #0 {
  %1 = alloca i32*, align 8
  %2 = alloca i64, align 8
  %3 = alloca i32*, align 8
  %4 = alloca i32*, align 8
  %5 = alloca i32, align 4
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_1, i64 0, i64 0), i32** %1, align 8
  %6 = load i32*, i32** %1, align 8
  %7 = load i32, i32* %6, align 4
  %8 = zext i32 %7 to i64
  store i64 %8, i64* %2, align 8
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_1, i64 0, i64 1), i32** %3, align 8
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_1, i64 0, i64 2), i32** %4, align 8
  store i32 5381, i32* %5, align 4
  br label %9

9:                                                ; preds = %15, %0
  %10 = load i64, i64* %2, align 8
  %11 = load i32*, i32** %3, align 8
  %12 = load i32, i32* %11, align 4
  %13 = zext i32 %12 to i64
  %14 = icmp ult i64 %10, %13
  br i1 %14, label %15, label %27

15:                                               ; preds = %9
  %16 = load i32, i32* %5, align 4
  %17 = shl i32 %16, 5
  %18 = load i32, i32* %5, align 4
  %19 = add i32 %18, %17
  store i32 %19, i32* %5, align 4
  %20 = load i64, i64* %2, align 8
  %21 = add i64 %20, 1
  store i64 %21, i64* %2, align 8
  %22 = inttoptr i64 %20 to i8*
  %23 = load i8, i8* %22, align 1
  %24 = zext i8 %23 to i32
  %25 = load i32, i32* %5, align 4
  %26 = xor i32 %25, %24
  store i32 %26, i32* %5, align 4
  br label %9, !llvm.loop !6

27:                                               ; preds = %9
  %28 = load i32, i32* %5, align 4
  %29 = load i32*, i32** %4, align 8
  %30 = load i32, i32* %29, align 4
  %31 = icmp ne i32 %28, %30
  br i1 %31, label %32, label %33

32:                                               ; preds = %27
  call void @llvm.trap()
  br label %33

33:                                               ; preds = %32, %27
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @binary_integrity_2() #0 {
  %1 = alloca i32*, align 8
  %2 = alloca i64, align 8
  %3 = alloca i32*, align 8
  %4 = alloca i32*, align 8
  %5 = alloca i32, align 4
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_2, i64 0, i64 0), i32** %1, align 8
  %6 = load i32*, i32** %1, align 8
  %7 = load i32, i32* %6, align 4
  %8 = zext i32 %7 to i64
  store i64 %8, i64* %2, align 8
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_2, i64 0, i64 1), i32** %3, align 8
  store i32* getelementptr inbounds ([3 x i32], [3 x i32]* @hash_table_2, i64 0, i64 2), i32** %4, align 8
  store i32 5381, i32* %5, align 4
  br label %9

9:                                                ; preds = %15, %0
  %10 = load i64, i64* %2, align 8
  %11 = load i32*, i32** %3, align 8
  %12 = load i32, i32* %11, align 4
  %13 = zext i32 %12 to i64
  %14 = icmp ult i64 %10, %13
  br i1 %14, label %15, label %27

15:                                               ; preds = %9
  %16 = load i32, i32* %5, align 4
  %17 = shl i32 %16, 5
  %18 = load i32, i32* %5, align 4
  %19 = add i32 %18, %17
  store i32 %19, i32* %5, align 4
  %20 = load i64, i64* %2, align 8
  %21 = add i64 %20, 1
  store i64 %21, i64* %2, align 8
  %22 = inttoptr i64 %20 to i8*
  %23 = load i8, i8* %22, align 1
  %24 = zext i8 %23 to i32
  %25 = load i32, i32* %5, align 4
  %26 = xor i32 %25, %24
  store i32 %26, i32* %5, align 4
  br label %9, !llvm.loop !7

27:                                               ; preds = %9
  %28 = load i32, i32* %5, align 4
  %29 = load i32*, i32** %4, align 8
  %30 = load i32, i32* %29, align 4
  %31 = icmp ne i32 %28, %30
  br i1 %31, label %32, label %33

32:                                               ; preds = %27
  call void @llvm.trap()
  br label %33

33:                                               ; preds = %32, %27
  ret void
}

attributes #0 = { noinline nounwind optnone uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { cold noreturn nounwind }

!llvm.module.flags = !{!0, !1, !2}
!llvm.ident = !{!3}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 7, !"uwtable", i32 1}
!2 = !{i32 7, !"frame-pointer", i32 2}
!3 = !{!"Ubuntu clang version 13.0.1-++20220120110924+75e33f71c2da-1~exp1~20220120231001.58"}
!4 = distinct !{!4, !5}
!5 = !{!"llvm.loop.mustprogress"}
!6 = distinct !{!6, !5}
!7 = distinct !{!7, !5}
