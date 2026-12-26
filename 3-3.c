#include <stdio.h>

#define MAX 40

struct Student {
    char id[10];
    char name[9];
    int score;
    char note[21];
};

int input(struct Student students[]);
void printHeader(void);
void printOne(struct Student s);
void output(struct Student students[], int n);
void query(struct Student students[], int n);
void sortScore(struct Student students[], int n);

int main() {
    struct Student students[MAX];
    int n = 0;
    int choice = 0;
    do {
        printf("\n1.输入  2.输出  3.查询  4.排序  0.退出\n请选择：");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
            case 1: n = input(students); break;
            case 2: output(students, n); break;
            case 3: query(students, n); break;
            case 4: sortScore(students, n); break;
            case 0: break;
            default: printf("没有这个选项。\n");
        }
    } while (choice != 0);
    return 0;
}

int input(struct Student students[]) {
    int n;
    printf("请输入班级人数：");
    if (scanf("%d", &n) != 1) {
        printf("输入错误，请重新输入。\n");
        return 0;
    }
    if (n > MAX) {
        printf("每个班最多 %d 人，按 %d 人录。\n", MAX, MAX);
        n = MAX;
    }
    if (n < 0)
        n = 0;
    for (int i = 0; i < n; i++) {
        printf("请输入第%d个学生信息\n", i + 1);
        printf("学号：");
        scanf("%9s", students[i].id);
        printf("姓名：");
        scanf("%8s", students[i].name);
        printf("成绩：");
        scanf("%d", &students[i].score);
        printf("备注：");
        scanf("%20s", students[i].note);
    }
    return n;
}

void printHeader(void) {
    printf("%-10s%-9s%-6s%s\n", "学号", "姓名", "成绩", "备注");
}

void printOne(struct Student s) {
    printf("%-10s%-9s%-6d%s\n", s.id, s.name, s.score, s.note);
}

void output(struct Student students[], int n) {
    if (n <= 0) {
        printf("还没有学生信息，请先选 1 输入。\n");
        return;
    }
    printHeader();
    for (int i = 0; i < n; i++)
        printOne(students[i]);
}

void query(struct Student students[], int n) {
    int x;
    if (n <= 0) {
        printf("还没有学生信息，请先选 1 输入。\n");
        return;
    }
    printf("请输入查询分数：");
    scanf("%d", &x);
    printf("成绩 %d 分及以上：\n", x);
    printHeader();
    for (int i = 0; i < n; i++)
        if (students[i].score >= x)
            printOne(students[i]);
    printf("成绩 %d 分以下：\n", x);
    printHeader();
    for (int i = 0; i < n; i++)
        if (students[i].score < x)
            printOne(students[i]);
}
void sortScore(struct Student students[], int n) {
    if (n <= 0) {
        printf("还没有学生信息，请先选 1 输入。\n");
        return;
    }
    for (int i = 0; i < n - 1; i++) {
        int pos = i;
        for (int j = i + 1; j < n; j++)
            if (students[j].score > students[pos].score)
                pos = j;
        if (pos != i) {
            struct Student tmp = students[i];
            students[i] = students[pos];
            students[pos] = tmp;
        }
    }
    printf("已按成绩从高到低排序，选 2 查看。\n");
}