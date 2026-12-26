#include <stdio.h>

struct Student {
    int id;
    char name[50];
    int class[3];
};

float average(struct Student students[], int s) {
    int sum = 0;
    for (int i = 0; i < 10; i++) {
            sum += students[i].class[s-1];
        }
    return (float)sum / 10.0;
}

int max(struct Student students[], int n, int result[])
{
    int max_score = students[0].class[0] + students[0].class[1] + students[0].class[2];
    for (int i = 1; i < n; i++) {
        int score = students[i].class[0] + students[i].class[1] + students[i].class[2];
        if (score > max_score) {
            max_score = score;
        }
    }
    int count = 0;
    for (int i = 0; i < n; i++) {
        int score = students[i].class[0] + students[i].class[1] + students[i].class[2];
        if (score == max_score) {
            result[count] = i;
            count++;
        }
    }
    return count;
}


int main() {
    struct Student students[10];
    for (int i = 0; i < 10; i++) {
        printf("请输入第%d个学生的信息\n", i + 1);
        printf("学号：");
        scanf("%d", &students[i].id);
        printf("名字：");
        scanf("%s", students[i].name);
        printf("课程1成绩：");
        scanf("%d", &students[i].class[0]);
        printf("课程2成绩：");
        scanf("%d", &students[i].class[1]);
        printf("课程3成绩：");
        scanf("%d", &students[i].class[2]);
    }
    int max_result[10];
    int max_count = max(students, 10, max_result);
    printf("总分最高的学生信息如下：\n");
    for (int i = 0; i < max_count; i++) {
        int index = max_result[i];
        printf("学号：%d\n", students[index].id);
        printf("名字：%s\n", students[index].name);
        printf("课程1成绩：%d\n", students[index].class[0]);
        printf("课程2成绩：%d\n", students[index].class[1]);
        printf("课程3成绩：%d\n", students[index].class[2]);
    }
    printf("各科平均分如下：\n");
    for (int i = 1; i <= 3; i++) {
        printf("课程%d平均分：%.2f\n", i, average(students, i));
    }
    return 0;
}