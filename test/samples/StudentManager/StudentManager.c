#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define STR_LEN 40
#define MAX_STUDENTS 100
#define FILENAME "/home/kiyoung/bitbucket/cat_integration/integrationTest/StudentManager/build/llvm-ir/StudentManager_exe/studentdata"


// 학생 구조체
typedef struct student {
    char name[STR_LEN];
    int gender;
    int age;
} student;

student students[MAX_STUDENTS];
int studentCount = 0;

// ───────────────────── 메뉴 표시
void showline() {
    for (int i = 0; i < 50; i++) printf("*-");
    printf("*\n");
}

// ───────────────────── 학생 정보 입력
void add_student() {
    if (studentCount >= MAX_STUDENTS) {
        printf("더 이상 추가할 수 없습니다.\n");
        return;
    }

    printf("Student Name: ");
    scanf("%s", students[studentCount].name);

    printf("Student Gender (1-Male, 2-Female): ");
    scanf("%d", &students[studentCount].gender);

    printf("Student Age: ");
    scanf("%d", &students[studentCount].age);

    studentCount++;

    showline();
    printf("\033[0;32m학생이 추가되었습니다. 총 %d명\n\033[0m", studentCount);
    showline();
}

// ───────────────────── 학생 목록 출력
void print_students() {
    if (studentCount == 0) {
        printf("학생 정보가 없습니다.\n");
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        printf("Name: %s\n", students[i].name);
        printf("Gender: %s\n", students[i].gender == 1 ? "Male" :
                               students[i].gender == 2 ? "Female" : "Unknown");
        printf("Age: %d\n", students[i].age);
        showline();
    }
}

// ───────────────────── 파일 저장
void save_to_file() {
    FILE *fp = fopen(FILENAME, "w");
    if (!fp) {
        perror("파일 열기 실패");
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        fprintf(fp, "%s,%d,%d\n", students[i].name, students[i].gender, students[i].age);
    }

    fclose(fp);
    printf("\033[0;32m저장 완료!\033[0m\n");
}

// ───────────────────── 파일에서 불러오기
void load_from_file() {
    FILE *fp = fopen(FILENAME, "r");
    if (!fp) {
        perror("파일 열기 실패");
        return;
    }

    char line[256];
    studentCount = 0;

    while (fgets(line, sizeof(line), fp) != NULL && studentCount < MAX_STUDENTS) {
        line[strcspn(line, "\n")] = 0;
        sscanf(line, "%[^,],%d,%d", students[studentCount].name,
               &students[studentCount].gender, &students[studentCount].age);
        studentCount++;
    }

    fclose(fp);
    printf("\033[0;34m%d명의 데이터를 불러왔습니다.\033[0m\n", studentCount);
}

// ───────────────────── 메인 메뉴
void menu() {
    while (1) {
        printf("==== Student Manager ====\n");
        printf("1. 학생 추가\n");
        printf("2. 학생 목록 보기\n");
        printf("3. 저장하기\n");
        printf("4. 불러오기\n");
        printf("5. 종료\n");
        printf("선택: ");

        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1: add_student(); break;
            case 2: print_students(); break;
            case 3: save_to_file(); break;
            case 4: load_from_file(); break;
            case 5: return;
            default: printf("잘못된 선택입니다.\n");
        }
    }
}

int main() {
    menu();
    return 0;
}
