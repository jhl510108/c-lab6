#include <stdio.h>
#include <stdlib.h>

#define MAX 40

struct Student {
    char id[10];
    char name[9];
    int score;
    char note[21];
    struct Student *next;
};

struct Student *input(void);
void printHeader(void);
void printOne(struct Student *p);
void output(struct Student *head);
void query(struct Student *head);
struct Student *sortScore(struct Student *head);
void freeList(struct Student *head);

int main() {
    struct Student *head = NULL;
    int choice = 0;
    do {
        printf("\n1.输入  2.输出  3.查询  4.排序  0.退出\n请选择：");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
            case 1:
                freeList(head);
                head = input();
                break;
            case 2: output(head); break;
            case 3: query(head); break;
            case 4:
                head = sortScore(head);
                break;
            case 0: break;
            default: printf("没有这个选项。\n");
        }
    } while (choice != 0);

    freeList(head);
    return 0;
}

struct Student *input(void) {
    struct Student *head = NULL, *tail = NULL;
    int n;
    printf("请输入班级人数：");
    scanf("%d", &n);
    if (n > MAX) {
        printf("每个班最多 %d 人，按 %d 人录。\n", MAX, MAX);
        n = MAX;
    }
    if (n < 0)
        n = 0;

    for (int i = 0; i < n; i++) {
        struct Student *p = (struct Student *)malloc(sizeof(struct Student));
        printf("请输入第%d个学生信息\n", i + 1);
        printf("学号：");
        scanf("%9s", p->id);
        printf("姓名：");
        scanf("%8s", p->name);
        printf("成绩：");
        scanf("%d", &p->score);
        printf("备注：");
        scanf("%20s", p->note);
        p->next = NULL;
        if (head == NULL)
            head = p;
        else
            tail->next = p;
        tail = p;
    }
    return head;
}

void printHeader(void) {
    printf("%-10s%-9s%-6s%s\n", "学号", "姓名", "成绩", "备注");
}

void printOne(struct Student *p) {
    printf("%-10s%-9s%-6d%s\n", p->id, p->name, p->score, p->note);
}

void output(struct Student *head) {
    if (head == NULL) {
        printf("还没有学生信息，请先选 1 输入。\n");
        return;
    }
    printHeader();
    for (struct Student *p = head; p != NULL; p = p->next)
        printOne(p);
}

void query(struct Student *head) {
    int x;
    if (head == NULL) {
        printf("还没有学生信息，请先选 1 输入。\n");
        return;
    }
    printf("请输入查询分数：");
    scanf("%d", &x);
    printf("成绩 %d 分及以上：\n", x);
    printHeader();
    for (struct Student *p = head; p != NULL; p = p->next)
        if (p->score >= x)
            printOne(p);
    printf("成绩 %d 分以下：\n", x);
    printHeader();
    for (struct Student *p = head; p != NULL; p = p->next)
        if (p->score < x)
            printOne(p);
}

struct Student *sortScore(struct Student *head) {
    struct Student *sorted = NULL;
    if (head == NULL) {
        printf("还没有学生信息，请先选 1 输入。\n");
        return NULL;
    }
    while (head != NULL) {
        struct Student *p = head;
        head = head->next;
        if (sorted == NULL || p->score > sorted->score) {
            p->next = sorted;
            sorted = p;
        } else {
            struct Student *q = sorted;
            while (q->next != NULL && q->next->score >= p->score)
                q = q->next;
            p->next = q->next;
            q->next = p;
        }
    }
    printf("已按成绩从高到低排序，选 2 查看。\n");
    return sorted;
}

void freeList(struct Student *head) {
    while (head != NULL) {
        struct Student *p = head->next;
        free(head);
        head = p;
    }
}