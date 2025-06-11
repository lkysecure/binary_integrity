; ModuleID = 'test_opt.bc'
source_filename = "llvm-link"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

%struct._Student = type { i32, [20 x i8], [3 x i32] }
%struct._IO_FILE = type { i32, i8*, i8*, i8*, i8*, i8*, i8*, i8*, i8*, i8*, i8*, i8*, %struct._IO_marker*, %struct._IO_FILE*, i32, i32, i64, i16, i8, [1 x i8], i8*, i64, %struct._IO_codecvt*, %struct._IO_wide_data*, %struct._IO_FILE*, i8*, i64, i32, [20 x i8] }
%struct._IO_marker = type opaque
%struct._IO_codecvt = type opaque
%struct._IO_wide_data = type opaque

@.str = private unnamed_addr constant [7 x i8] c"\EA\B5\AD\EC\96\B4\00", align 1
@.str.1 = private unnamed_addr constant [7 x i8] c"\EC\98\81\EC\96\B4\00", align 1
@.str.2 = private unnamed_addr constant [7 x i8] c"\EC\88\98\ED\95\99\00", align 1
@stitle = dso_local global [3 x i8*] [i8* getelementptr inbounds ([7 x i8], [7 x i8]* @.str, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @.str.1, i32 0, i32 0), i8* getelementptr inbounds ([7 x i8], [7 x i8]* @.str.2, i32 0, i32 0)], align 16
@.str.3 = private unnamed_addr constant [9 x i8] c"data.bin\00", align 1
@.str.4 = private unnamed_addr constant [2 x i8] c"r\00", align 1
@max_student = dso_local global i32 0, align 4
@stues = dso_local global %struct._Student* null, align 8
@.str.5 = private unnamed_addr constant [22 x i8] c"\EA\B4\80\EB\A6\AC\ED\95\A0 \ED\95\99\EC\83\9D \EC\88\98:\00", align 1
@.str.6 = private unnamed_addr constant [31 x i8] c"\EC\9E\98\EB\AA\BB \EC\84\A0\ED\83\9D\ED\95\98\EC\98\80\EC\8A\B5\EB\8B\88\EB\8B\A4.\0A\00", align 1
@.str.7 = private unnamed_addr constant [44 x i8] c"\ED\95\99\EC\83\9D \EC\84\B1\EC\A0\81 \EA\B4\80\EB\A6\AC \ED\94\84\EB\A1\9C\EA\B7\B8\EB\9E\A8 0:\EC\A2\85\EB\A3\8C\0A\00", align 1
@.str.8 = private unnamed_addr constant [70 x i8] c"1:\ED\95\99\EC\83\9D \EC\B6\94\EA\B0\80 2:\EC\84\B1\EC\A0\81 \EC\9E\85\EB\A0\A5 3: \EC\82\AD\EC\A0\9C 4: \EA\B2\80\EC\83\89 5: \EC\A0\84\EC\B2\B4 \EB\B3\B4\EA\B8\B0\0A\00", align 1
@.str.9 = private unnamed_addr constant [3 x i8] c"%d\00", align 1
@.str.10 = private unnamed_addr constant [31 x i8] c"\EC\B6\94\EA\B0\80\ED\95\A0 \ED\95\99\EC\83\9D \EB\B2\88\ED\98\B8(1~%d):\00", align 1
@.str.11 = private unnamed_addr constant [31 x i8] c"\EB\B2\94\EC\9C\84\EB\A5\BC \EB\B2\97\EC\96\B4\EB\82\AC\EC\8A\B5\EB\8B\88\EB\8B\A4.\0A\00", align 1
@.str.12 = private unnamed_addr constant [32 x i8] c"\EC\9D\B4\EB\AF\B8 \EC\9E\90\EB\A3\8C\EA\B0\80 \EC\9E\88\EC\8A\B5\EB\8B\88\EB\8B\A4.\0A\00", align 1
@.str.13 = private unnamed_addr constant [8 x i8] c"\EC\9D\B4\EB\A6\84:\00", align 1
@.str.14 = private unnamed_addr constant [3 x i8] c"%s\00", align 1
@.str.15 = private unnamed_addr constant [38 x i8] c"\EC\84\B1\EC\A0\81 \EC\9E\85\EB\A0\A5\ED\95\A0 \ED\95\99\EC\83\9D \EB\B2\88\ED\98\B8(1~%d):\00", align 1
@.str.16 = private unnamed_addr constant [86 x i8] c"\EC\B6\94\EA\B0\80\ED\95\98\EC\A7\80 \EC\95\8A\EC\9D\80 \ED\95\99\EC\83\9D \EC\9E\90\EB\A3\8C\EC\9E\85\EB\8B\88\EB\8B\A4. \EB\A8\BC\EC\A0\80 \ED\95\99\EC\83\9D \EC\9E\90\EB\A3\8C\EB\A5\BC \EC\B6\94\EA\B0\80\ED\95\98\EC\84\B8\EC\9A\94.\0A\00", align 1
@.str.17 = private unnamed_addr constant [5 x i8] c"%s :\00", align 1
@.str.18 = private unnamed_addr constant [31 x i8] c"\EC\82\AD\EC\A0\9C\ED\95\A0 \ED\95\99\EC\83\9D \EB\B2\88\ED\98\B8(1~%d):\00", align 1
@.str.19 = private unnamed_addr constant [31 x i8] c"\EA\B2\80\EC\83\89\ED\95\A0 \ED\95\99\EC\83\9D \EB\B2\88\ED\98\B8(1~%d):\00", align 1
@.str.20 = private unnamed_addr constant [25 x i8] c"=== \EB\B2\88\ED\98\B8:%d \EC\9D\B4\EB\A6\84:%s\0A\00", align 1
@.str.21 = private unnamed_addr constant [16 x i8] c"%s : \EB\AF\B8\EC\9E\85\EB\A0\A5\0A\00", align 1
@.str.22 = private unnamed_addr constant [8 x i8] c"%s :%d\0A\00", align 1
@.str.23 = private unnamed_addr constant [2 x i8] c"w\00", align 1
@integrity_data = dso_local constant [9 x i32] [i32 67108865, i32 67108866, i32 286331153, i32 67108867, i32 67108868, i32 572662306, i32 67108869, i32 67108870, i32 858993459], section ".rodata", align 16

; Function Attrs: noinline nounwind optnone uwtable
define dso_local i32 @main() #0 {
  %1 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 0), align 4
  %2 = zext i32 %1 to i64
  br label %3

3:                                                ; preds = %7, %0
  %.01 = phi i64 [ %2, %0 ], [ %10, %7 ]
  %.0 = phi i32 [ 5381, %0 ], [ %14, %7 ]
  %4 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 1), align 4
  %5 = zext i32 %4 to i64
  %6 = icmp ult i64 %.01, %5
  br i1 %6, label %7, label %15

7:                                                ; preds = %3
  %8 = shl i32 %.0, 5
  %9 = add i32 %.0, %8
  %10 = add i64 %.01, 1
  %11 = inttoptr i64 %.01 to i8*
  %12 = load i8, i8* %11, align 1
  %13 = zext i8 %12 to i32
  %14 = xor i32 %9, %13
  br label %3, !llvm.loop !4

15:                                               ; preds = %3
  %16 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 2), align 4
  %17 = icmp ne i32 %.0, %16
  br i1 %17, label %18, label %binary_integrity_1.exit

18:                                               ; preds = %15
  call void @llvm.trap() #6
  br label %binary_integrity_1.exit

binary_integrity_1.exit:                          ; preds = %15, %18
  %19 = alloca i32, align 4
  store i32 0, i32* %19, align 4
  call void @Init()
  call void @Run()
  call void @Exit()
  ret i32 0
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @Init() #0 {
  %1 = alloca %struct._IO_FILE*, align 8
  %2 = call noalias %struct._IO_FILE* @fopen(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @.str.3, i64 0, i64 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @.str.4, i64 0, i64 0))
  store %struct._IO_FILE* %2, %struct._IO_FILE** %1, align 8
  %3 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %4 = icmp ne %struct._IO_FILE* %3, null
  br i1 %4, label %5, label %21

5:                                                ; preds = %0
  %6 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %7 = call i64 @fread(i8* bitcast (i32* @max_student to i8*), i64 4, i64 1, %struct._IO_FILE* %6)
  %8 = load i32, i32* @max_student, align 4
  %9 = sext i32 %8 to i64
  %10 = mul i64 36, %9
  %11 = call noalias align 16 i8* @malloc(i64 %10) #6
  %12 = bitcast i8* %11 to %struct._Student*
  store %struct._Student* %12, %struct._Student** @stues, align 8
  %13 = load %struct._Student*, %struct._Student** @stues, align 8
  %14 = bitcast %struct._Student* %13 to i8*
  %15 = load i32, i32* @max_student, align 4
  %16 = sext i32 %15 to i64
  %17 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %18 = call i64 @fread(i8* %14, i64 36, i64 %16, %struct._IO_FILE* %17)
  %19 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %20 = call i32 @fclose(%struct._IO_FILE* %19)
  br label %34

21:                                               ; preds = %0
  %22 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([22 x i8], [22 x i8]* @.str.5, i64 0, i64 0))
  %23 = call i32 @getnum()
  store i32 %23, i32* @max_student, align 4
  %24 = load i32, i32* @max_student, align 4
  %25 = sext i32 %24 to i64
  %26 = mul i64 36, %25
  %27 = call noalias align 16 i8* @malloc(i64 %26) #6
  %28 = bitcast i8* %27 to %struct._Student*
  store %struct._Student* %28, %struct._Student** @stues, align 8
  %29 = load %struct._Student*, %struct._Student** @stues, align 8
  %30 = bitcast %struct._Student* %29 to i8*
  %31 = load i32, i32* @max_student, align 4
  %32 = sext i32 %31 to i64
  %33 = mul i64 36, %32
  call void @llvm.memset.p0i8.i64(i8* align 4 %30, i8 0, i64 %33, i1 false)
  br label %34

34:                                               ; preds = %21, %5
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @Run() #0 {
  %1 = alloca i32, align 4
  store i32 0, i32* %1, align 4
  br label %2

2:                                                ; preds = %14, %0
  %3 = call i32 @SelectMenu()
  store i32 %3, i32* %1, align 4
  %4 = icmp ne i32 %3, 0
  br i1 %4, label %5, label %15

5:                                                ; preds = %2
  %6 = load i32, i32* %1, align 4
  switch i32 %6, label %12 [
    i32 1, label %7
    i32 2, label %8
    i32 3, label %9
    i32 4, label %10
    i32 5, label %11
  ]

7:                                                ; preds = %5
  call void @AddStudent()
  br label %14

8:                                                ; preds = %5
  call void @AddScore()
  br label %14

9:                                                ; preds = %5
  call void @RemoveStudent()
  br label %14

10:                                               ; preds = %5
  call void @FindStudent()
  br label %14

11:                                               ; preds = %5
  call void @ViewAll()
  br label %14

12:                                               ; preds = %5
  %13 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.6, i64 0, i64 0))
  br label %14

14:                                               ; preds = %12, %11, %10, %9, %8, %7
  br label %2, !llvm.loop !6

15:                                               ; preds = %2
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @Exit() #0 {
  %1 = alloca %struct._IO_FILE*, align 8
  %2 = call noalias %struct._IO_FILE* @fopen(i8* getelementptr inbounds ([9 x i8], [9 x i8]* @.str.3, i64 0, i64 0), i8* getelementptr inbounds ([2 x i8], [2 x i8]* @.str.23, i64 0, i64 0))
  store %struct._IO_FILE* %2, %struct._IO_FILE** %1, align 8
  %3 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %4 = icmp ne %struct._IO_FILE* %3, null
  br i1 %4, label %5, label %16

5:                                                ; preds = %0
  %6 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %7 = call i64 @fwrite(i8* bitcast (i32* @max_student to i8*), i64 4, i64 1, %struct._IO_FILE* %6)
  %8 = load %struct._Student*, %struct._Student** @stues, align 8
  %9 = bitcast %struct._Student* %8 to i8*
  %10 = load i32, i32* @max_student, align 4
  %11 = sext i32 %10 to i64
  %12 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %13 = call i64 @fwrite(i8* %9, i64 36, i64 %11, %struct._IO_FILE* %12)
  %14 = load %struct._IO_FILE*, %struct._IO_FILE** %1, align 8
  %15 = call i32 @fclose(%struct._IO_FILE* %14)
  br label %16

16:                                               ; preds = %5, %0
  %17 = load %struct._Student*, %struct._Student** @stues, align 8
  %18 = bitcast %struct._Student* %17 to i8*
  call void @free(i8* %18) #6
  ret void
}

declare dso_local noalias %struct._IO_FILE* @fopen(i8*, i8*) #1

declare dso_local i64 @fwrite(i8*, i64, i64, %struct._IO_FILE*) #1

declare dso_local i32 @fclose(%struct._IO_FILE*) #1

; Function Attrs: nounwind
declare dso_local void @free(i8*) #2

; Function Attrs: noinline nounwind optnone uwtable
define dso_local i32 @SelectMenu() #0 {
  %1 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([44 x i8], [44 x i8]* @.str.7, i64 0, i64 0))
  %2 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([70 x i8], [70 x i8]* @.str.8, i64 0, i64 0))
  %3 = call i32 @getnum()
  ret i32 %3
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @AddStudent() #0 {
  %1 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 6), align 4
  %2 = zext i32 %1 to i64
  br label %3

3:                                                ; preds = %7, %0
  %.01 = phi i64 [ %2, %0 ], [ %10, %7 ]
  %.0 = phi i32 [ 5381, %0 ], [ %14, %7 ]
  %4 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 7), align 4
  %5 = zext i32 %4 to i64
  %6 = icmp ult i64 %.01, %5
  br i1 %6, label %7, label %15

7:                                                ; preds = %3
  %8 = shl i32 %.0, 5
  %9 = add i32 %.0, %8
  %10 = add i64 %.01, 1
  %11 = inttoptr i64 %.01 to i8*
  %12 = load i8, i8* %11, align 1
  %13 = zext i8 %12 to i32
  %14 = xor i32 %9, %13
  br label %3, !llvm.loop !7

15:                                               ; preds = %3
  %16 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 8), align 4
  %17 = icmp ne i32 %.0, %16
  br i1 %17, label %18, label %binary_integrity_3.exit

18:                                               ; preds = %15
  call void @llvm.trap() #6
  br label %binary_integrity_3.exit

binary_integrity_3.exit:                          ; preds = %15, %18
  %19 = alloca i32, align 4
  %20 = alloca %struct._Student*, align 8
  store i32 0, i32* %19, align 4
  store %struct._Student* null, %struct._Student** %20, align 8
  %21 = load i32, i32* @max_student, align 4
  %22 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.10, i64 0, i64 0), i32 %21)
  %23 = call i32 @getnum()
  store i32 %23, i32* %19, align 4
  %24 = load i32, i32* %19, align 4
  %25 = icmp slt i32 %24, 1
  br i1 %25, label %30, label %26

26:                                               ; preds = %binary_integrity_3.exit
  %27 = load i32, i32* %19, align 4
  %28 = load i32, i32* @max_student, align 4
  %29 = icmp sgt i32 %27, %28
  br i1 %29, label %30, label %32

30:                                               ; preds = %26, %binary_integrity_3.exit
  %31 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.11, i64 0, i64 0))
  br label %54

32:                                               ; preds = %26
  %33 = load %struct._Student*, %struct._Student** @stues, align 8
  %34 = load i32, i32* %19, align 4
  %35 = sub nsw i32 %34, 1
  %36 = sext i32 %35 to i64
  %37 = getelementptr inbounds %struct._Student, %struct._Student* %33, i64 %36
  store %struct._Student* %37, %struct._Student** %20, align 8
  %38 = load %struct._Student*, %struct._Student** %20, align 8
  %39 = getelementptr inbounds %struct._Student, %struct._Student* %38, i32 0, i32 0
  %40 = load i32, i32* %39, align 4
  %41 = icmp ne i32 %40, 0
  br i1 %41, label %42, label %44

42:                                               ; preds = %32
  %43 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([32 x i8], [32 x i8]* @.str.12, i64 0, i64 0))
  br label %54

44:                                               ; preds = %32
  %45 = load i32, i32* %19, align 4
  %46 = load %struct._Student*, %struct._Student** %20, align 8
  %47 = getelementptr inbounds %struct._Student, %struct._Student* %46, i32 0, i32 0
  store i32 %45, i32* %47, align 4
  %48 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @.str.13, i64 0, i64 0))
  %49 = load %struct._Student*, %struct._Student** %20, align 8
  %50 = getelementptr inbounds %struct._Student, %struct._Student* %49, i32 0, i32 1
  %51 = getelementptr inbounds [20 x i8], [20 x i8]* %50, i64 0, i64 0
  %52 = call i32 (i8*, ...) @__isoc99_scanf(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @.str.14, i64 0, i64 0), i8* %51)
  %53 = load %struct._Student*, %struct._Student** %20, align 8
  call void @InitScore(%struct._Student* %53)
  br label %54

54:                                               ; preds = %44, %42, %30
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @AddScore() #0 {
  %1 = alloca i32, align 4
  %2 = alloca %struct._Student*, align 8
  store i32 0, i32* %1, align 4
  store %struct._Student* null, %struct._Student** %2, align 8
  %3 = load i32, i32* @max_student, align 4
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([38 x i8], [38 x i8]* @.str.15, i64 0, i64 0), i32 %3)
  %5 = call i32 @getnum()
  store i32 %5, i32* %1, align 4
  %6 = load i32, i32* %1, align 4
  %7 = icmp slt i32 %6, 1
  br i1 %7, label %12, label %8

8:                                                ; preds = %0
  %9 = load i32, i32* %1, align 4
  %10 = load i32, i32* @max_student, align 4
  %11 = icmp sgt i32 %9, %10
  br i1 %11, label %12, label %14

12:                                               ; preds = %8, %0
  %13 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.11, i64 0, i64 0))
  br label %28

14:                                               ; preds = %8
  %15 = load %struct._Student*, %struct._Student** @stues, align 8
  %16 = load i32, i32* %1, align 4
  %17 = sub nsw i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = getelementptr inbounds %struct._Student, %struct._Student* %15, i64 %18
  store %struct._Student* %19, %struct._Student** %2, align 8
  %20 = load %struct._Student*, %struct._Student** %2, align 8
  %21 = getelementptr inbounds %struct._Student, %struct._Student* %20, i32 0, i32 0
  %22 = load i32, i32* %21, align 4
  %23 = icmp eq i32 %22, 0
  br i1 %23, label %24, label %26

24:                                               ; preds = %14
  %25 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([86 x i8], [86 x i8]* @.str.16, i64 0, i64 0))
  br label %28

26:                                               ; preds = %14
  %27 = load %struct._Student*, %struct._Student** %2, align 8
  call void @InputScore(%struct._Student* %27)
  br label %28

28:                                               ; preds = %26, %24, %12
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @RemoveStudent() #0 {
  %1 = alloca i32, align 4
  %2 = alloca %struct._Student*, align 8
  store i32 0, i32* %1, align 4
  store %struct._Student* null, %struct._Student** %2, align 8
  %3 = load i32, i32* @max_student, align 4
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.18, i64 0, i64 0), i32 %3)
  %5 = call i32 @getnum()
  store i32 %5, i32* %1, align 4
  %6 = load i32, i32* %1, align 4
  %7 = icmp slt i32 %6, 1
  br i1 %7, label %12, label %8

8:                                                ; preds = %0
  %9 = load i32, i32* %1, align 4
  %10 = load i32, i32* @max_student, align 4
  %11 = icmp sgt i32 %9, %10
  br i1 %11, label %12, label %14

12:                                               ; preds = %8, %0
  %13 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.11, i64 0, i64 0))
  br label %29

14:                                               ; preds = %8
  %15 = load %struct._Student*, %struct._Student** @stues, align 8
  %16 = load i32, i32* %1, align 4
  %17 = sub nsw i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = getelementptr inbounds %struct._Student, %struct._Student* %15, i64 %18
  store %struct._Student* %19, %struct._Student** %2, align 8
  %20 = load %struct._Student*, %struct._Student** %2, align 8
  %21 = getelementptr inbounds %struct._Student, %struct._Student* %20, i32 0, i32 0
  %22 = load i32, i32* %21, align 4
  %23 = icmp eq i32 %22, 0
  br i1 %23, label %24, label %26

24:                                               ; preds = %14
  %25 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([86 x i8], [86 x i8]* @.str.16, i64 0, i64 0))
  br label %29

26:                                               ; preds = %14
  %27 = load %struct._Student*, %struct._Student** %2, align 8
  %28 = bitcast %struct._Student* %27 to i8*
  call void @llvm.memset.p0i8.i64(i8* align 4 %28, i8 0, i64 36, i1 false)
  br label %29

29:                                               ; preds = %26, %24, %12
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @FindStudent() #0 {
  %1 = alloca i32, align 4
  %2 = alloca %struct._Student*, align 8
  store i32 0, i32* %1, align 4
  store %struct._Student* null, %struct._Student** %2, align 8
  %3 = load i32, i32* @max_student, align 4
  %4 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.19, i64 0, i64 0), i32 %3)
  %5 = call i32 @getnum()
  store i32 %5, i32* %1, align 4
  %6 = load i32, i32* %1, align 4
  %7 = icmp slt i32 %6, 1
  br i1 %7, label %12, label %8

8:                                                ; preds = %0
  %9 = load i32, i32* %1, align 4
  %10 = load i32, i32* @max_student, align 4
  %11 = icmp sgt i32 %9, %10
  br i1 %11, label %12, label %14

12:                                               ; preds = %8, %0
  %13 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([31 x i8], [31 x i8]* @.str.11, i64 0, i64 0))
  br label %28

14:                                               ; preds = %8
  %15 = load %struct._Student*, %struct._Student** @stues, align 8
  %16 = load i32, i32* %1, align 4
  %17 = sub nsw i32 %16, 1
  %18 = sext i32 %17 to i64
  %19 = getelementptr inbounds %struct._Student, %struct._Student* %15, i64 %18
  store %struct._Student* %19, %struct._Student** %2, align 8
  %20 = load %struct._Student*, %struct._Student** %2, align 8
  %21 = getelementptr inbounds %struct._Student, %struct._Student* %20, i32 0, i32 0
  %22 = load i32, i32* %21, align 4
  %23 = icmp eq i32 %22, 0
  br i1 %23, label %24, label %26

24:                                               ; preds = %14
  %25 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([86 x i8], [86 x i8]* @.str.16, i64 0, i64 0))
  br label %28

26:                                               ; preds = %14
  %27 = load %struct._Student*, %struct._Student** %2, align 8
  call void @ViewStudent(%struct._Student* %27)
  br label %28

28:                                               ; preds = %26, %24, %12
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @ViewAll() #0 {
  %1 = alloca i32, align 4
  store i32 0, i32* %1, align 4
  store i32 0, i32* %1, align 4
  br label %2

2:                                                ; preds = %20, %0
  %3 = load i32, i32* %1, align 4
  %4 = load i32, i32* @max_student, align 4
  %5 = icmp slt i32 %3, %4
  br i1 %5, label %6, label %23

6:                                                ; preds = %2
  %7 = load %struct._Student*, %struct._Student** @stues, align 8
  %8 = load i32, i32* %1, align 4
  %9 = sext i32 %8 to i64
  %10 = getelementptr inbounds %struct._Student, %struct._Student* %7, i64 %9
  %11 = getelementptr inbounds %struct._Student, %struct._Student* %10, i32 0, i32 0
  %12 = load i32, i32* %11, align 4
  %13 = icmp ne i32 %12, 0
  br i1 %13, label %14, label %19

14:                                               ; preds = %6
  %15 = load %struct._Student*, %struct._Student** @stues, align 8
  %16 = load i32, i32* %1, align 4
  %17 = sext i32 %16 to i64
  %18 = getelementptr inbounds %struct._Student, %struct._Student* %15, i64 %17
  call void @ViewStudent(%struct._Student* %18)
  br label %19

19:                                               ; preds = %14, %6
  br label %20

20:                                               ; preds = %19
  %21 = load i32, i32* %1, align 4
  %22 = add nsw i32 %21, 1
  store i32 %22, i32* %1, align 4
  br label %2, !llvm.loop !8

23:                                               ; preds = %2
  ret void
}

declare dso_local i32 @printf(i8*, ...) #1

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @ViewStudent(%struct._Student* %0) #0 {
  %2 = alloca %struct._Student*, align 8
  store %struct._Student* %0, %struct._Student** %2, align 8
  %3 = load %struct._Student*, %struct._Student** %2, align 8
  %4 = getelementptr inbounds %struct._Student, %struct._Student* %3, i32 0, i32 0
  %5 = load i32, i32* %4, align 4
  %6 = load %struct._Student*, %struct._Student** %2, align 8
  %7 = getelementptr inbounds %struct._Student, %struct._Student* %6, i32 0, i32 1
  %8 = getelementptr inbounds [20 x i8], [20 x i8]* %7, i64 0, i64 0
  %9 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([25 x i8], [25 x i8]* @.str.20, i64 0, i64 0), i32 %5, i8* %8)
  %10 = load %struct._Student*, %struct._Student** %2, align 8
  call void @ViewScore(%struct._Student* %10)
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @ViewScore(%struct._Student* %0) #0 {
  %2 = alloca %struct._Student*, align 8
  %3 = alloca i32, align 4
  store %struct._Student* %0, %struct._Student** %2, align 8
  store i32 0, i32* %3, align 4
  store i32 0, i32* %3, align 4
  br label %4

4:                                                ; preds = %34, %1
  %5 = load i32, i32* %3, align 4
  %6 = icmp slt i32 %5, 3
  br i1 %6, label %7, label %37

7:                                                ; preds = %4
  %8 = load %struct._Student*, %struct._Student** %2, align 8
  %9 = getelementptr inbounds %struct._Student, %struct._Student* %8, i32 0, i32 2
  %10 = load i32, i32* %3, align 4
  %11 = sext i32 %10 to i64
  %12 = getelementptr inbounds [3 x i32], [3 x i32]* %9, i64 0, i64 %11
  %13 = load i32, i32* %12, align 4
  %14 = icmp eq i32 %13, -1
  br i1 %14, label %15, label %21

15:                                               ; preds = %7
  %16 = load i32, i32* %3, align 4
  %17 = sext i32 %16 to i64
  %18 = getelementptr inbounds [3 x i8*], [3 x i8*]* @stitle, i64 0, i64 %17
  %19 = load i8*, i8** %18, align 8
  %20 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([16 x i8], [16 x i8]* @.str.21, i64 0, i64 0), i8* %19)
  br label %33

21:                                               ; preds = %7
  %22 = load i32, i32* %3, align 4
  %23 = sext i32 %22 to i64
  %24 = getelementptr inbounds [3 x i8*], [3 x i8*]* @stitle, i64 0, i64 %23
  %25 = load i8*, i8** %24, align 8
  %26 = load %struct._Student*, %struct._Student** %2, align 8
  %27 = getelementptr inbounds %struct._Student, %struct._Student* %26, i32 0, i32 2
  %28 = load i32, i32* %3, align 4
  %29 = sext i32 %28 to i64
  %30 = getelementptr inbounds [3 x i32], [3 x i32]* %27, i64 0, i64 %29
  %31 = load i32, i32* %30, align 4
  %32 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([8 x i8], [8 x i8]* @.str.22, i64 0, i64 0), i8* %25, i32 %31)
  br label %33

33:                                               ; preds = %21, %15
  br label %34

34:                                               ; preds = %33
  %35 = load i32, i32* %3, align 4
  %36 = add nsw i32 %35, 1
  store i32 %36, i32* %3, align 4
  br label %4, !llvm.loop !9

37:                                               ; preds = %4
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local i32 @getnum() #0 {
  %1 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 3), align 4
  %2 = zext i32 %1 to i64
  br label %3

3:                                                ; preds = %7, %0
  %.01 = phi i64 [ %2, %0 ], [ %10, %7 ]
  %.0 = phi i32 [ 5381, %0 ], [ %14, %7 ]
  %4 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 4), align 4
  %5 = zext i32 %4 to i64
  %6 = icmp ult i64 %.01, %5
  br i1 %6, label %7, label %15

7:                                                ; preds = %3
  %8 = shl i32 %.0, 5
  %9 = add i32 %.0, %8
  %10 = add i64 %.01, 1
  %11 = inttoptr i64 %.01 to i8*
  %12 = load i8, i8* %11, align 1
  %13 = zext i8 %12 to i32
  %14 = xor i32 %9, %13
  br label %3, !llvm.loop !10

15:                                               ; preds = %3
  %16 = load i32, i32* getelementptr inbounds ([9 x i32], [9 x i32]* @integrity_data, i64 0, i64 5), align 4
  %17 = icmp ne i32 %.0, %16
  br i1 %17, label %18, label %binary_integrity_2.exit

18:                                               ; preds = %15
  call void @llvm.trap() #6
  br label %binary_integrity_2.exit

binary_integrity_2.exit:                          ; preds = %15, %18
  %19 = alloca i32, align 4
  %20 = alloca [256 x i8], align 16
  store i32 0, i32* %19, align 4
  %21 = call i32 (i8*, ...) @__isoc99_scanf(i8* getelementptr inbounds ([3 x i8], [3 x i8]* @.str.9, i64 0, i64 0), i32* %19)
  %22 = icmp eq i32 %21, 0
  br i1 %22, label %23, label %26

23:                                               ; preds = %binary_integrity_2.exit
  %24 = getelementptr inbounds [256 x i8], [256 x i8]* %20, i64 0, i64 0
  %25 = call i32 (i8*, ...) bitcast (i32 (...)* @gets to i32 (i8*, ...)*)(i8* %24)
  br label %26

26:                                               ; preds = %23, %binary_integrity_2.exit
  %27 = load i32, i32* %19, align 4
  ret i32 %27
}

declare dso_local i32 @__isoc99_scanf(i8*, ...) #1

declare dso_local i32 @gets(...) #1

; Function Attrs: argmemonly nofree nounwind willreturn writeonly
declare void @llvm.memset.p0i8.i64(i8* nocapture writeonly, i8, i64, i1 immarg) #3

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @InputScore(%struct._Student* %0) #0 {
  %2 = alloca %struct._Student*, align 8
  %3 = alloca i32, align 4
  %4 = alloca i32, align 4
  store %struct._Student* %0, %struct._Student** %2, align 8
  store i32 0, i32* %3, align 4
  store i32 0, i32* %4, align 4
  store i32 0, i32* %3, align 4
  br label %5

5:                                                ; preds = %28, %1
  %6 = load i32, i32* %3, align 4
  %7 = icmp slt i32 %6, 3
  br i1 %7, label %8, label %31

8:                                                ; preds = %5
  %9 = load i32, i32* %3, align 4
  %10 = sext i32 %9 to i64
  %11 = getelementptr inbounds [3 x i8*], [3 x i8*]* @stitle, i64 0, i64 %10
  %12 = load i8*, i8** %11, align 8
  %13 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([5 x i8], [5 x i8]* @.str.17, i64 0, i64 0), i8* %12)
  %14 = call i32 @getnum()
  store i32 %14, i32* %4, align 4
  %15 = load i32, i32* %4, align 4
  %16 = icmp slt i32 %15, 0
  br i1 %16, label %20, label %17

17:                                               ; preds = %8
  %18 = load i32, i32* %4, align 4
  %19 = icmp sgt i32 %18, 100
  br i1 %19, label %20, label %21

20:                                               ; preds = %17, %8
  store i32 -1, i32* %4, align 4
  br label %21

21:                                               ; preds = %20, %17
  %22 = load i32, i32* %4, align 4
  %23 = load %struct._Student*, %struct._Student** %2, align 8
  %24 = getelementptr inbounds %struct._Student, %struct._Student* %23, i32 0, i32 2
  %25 = load i32, i32* %3, align 4
  %26 = sext i32 %25 to i64
  %27 = getelementptr inbounds [3 x i32], [3 x i32]* %24, i64 0, i64 %26
  store i32 %22, i32* %27, align 4
  br label %28

28:                                               ; preds = %21
  %29 = load i32, i32* %3, align 4
  %30 = add nsw i32 %29, 1
  store i32 %30, i32* %3, align 4
  br label %5, !llvm.loop !11

31:                                               ; preds = %5
  ret void
}

; Function Attrs: noinline nounwind optnone uwtable
define dso_local void @InitScore(%struct._Student* %0) #0 {
  %2 = alloca %struct._Student*, align 8
  %3 = alloca i32, align 4
  store %struct._Student* %0, %struct._Student** %2, align 8
  store i32 0, i32* %3, align 4
  store i32 0, i32* %3, align 4
  br label %4

4:                                                ; preds = %13, %1
  %5 = load i32, i32* %3, align 4
  %6 = icmp slt i32 %5, 3
  br i1 %6, label %7, label %16

7:                                                ; preds = %4
  %8 = load %struct._Student*, %struct._Student** %2, align 8
  %9 = getelementptr inbounds %struct._Student, %struct._Student* %8, i32 0, i32 2
  %10 = load i32, i32* %3, align 4
  %11 = sext i32 %10 to i64
  %12 = getelementptr inbounds [3 x i32], [3 x i32]* %9, i64 0, i64 %11
  store i32 -1, i32* %12, align 4
  br label %13

13:                                               ; preds = %7
  %14 = load i32, i32* %3, align 4
  %15 = add nsw i32 %14, 1
  store i32 %15, i32* %3, align 4
  br label %4, !llvm.loop !12

16:                                               ; preds = %4
  ret void
}

declare dso_local i64 @fread(i8*, i64, i64, %struct._IO_FILE*) #1

; Function Attrs: nounwind
declare dso_local noalias align 16 i8* @malloc(i64) #2

; Function Attrs: cold noreturn nounwind
declare void @llvm.trap() #4

; Function Attrs: argmemonly nofree nosync nounwind willreturn
declare void @llvm.lifetime.start.p0i8(i64 immarg, i8* nocapture) #5

; Function Attrs: argmemonly nofree nosync nounwind willreturn
declare void @llvm.lifetime.end.p0i8(i64 immarg, i8* nocapture) #5

attributes #0 = { noinline nounwind optnone uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { nounwind "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { argmemonly nofree nounwind willreturn writeonly }
attributes #4 = { cold noreturn nounwind }
attributes #5 = { argmemonly nofree nosync nounwind willreturn }
attributes #6 = { nounwind }

!llvm.ident = !{!0, !0}
!llvm.module.flags = !{!1, !2, !3}

!0 = !{!"Ubuntu clang version 13.0.1-++20220217091255+75e33f71c2da-1~exp1~20220217091338.8"}
!1 = !{i32 1, !"wchar_size", i32 4}
!2 = !{i32 7, !"uwtable", i32 1}
!3 = !{i32 7, !"frame-pointer", i32 2}
!4 = distinct !{!4, !5}
!5 = !{!"llvm.loop.mustprogress"}
!6 = distinct !{!6, !5}
!7 = distinct !{!7, !5}
!8 = distinct !{!8, !5}
!9 = distinct !{!9, !5}
!10 = distinct !{!10, !5}
!11 = distinct !{!11, !5}
!12 = distinct !{!12, !5}
