#include <stdio.h>

struct Date {
    int year;
    int month;
    int day;
};

int main() {
    struct Date date;
    printf("请输入年份: ");
    scanf("%d", &date.year);
    printf("请输入月份: ");
    scanf("%d", &date.month);
    printf("请输入日期: ");
    scanf("%d", &date.day);
    bool isLeapYear = (date.year % 4 == 0 && date.year % 100 != 0) || (date.year % 400 == 0);
    if (date.month < 1 || date.month > 12) {
        printf("无效的月份\n");
        return 1;
    }
    int days = 0;
    for (int i = 1; i < date.month; i++) {
        if (i == 2) {
            days += isLeapYear ? 29 : 28;
        } else if (i == 4 || i == 6 || i == 9 || i == 11) {
            days += 30;
        } else {
            days += 31;
        }
    }
    if (date.month == 2) {
        if (isLeapYear) {
            if (date.day < 1 || date.day > 29) {
                printf("无效的日期\n");
                return 1;
            }
        } else {
            if (date.day < 1 || date.day > 28) {
                printf("无效的日期\n");
                return 1;
            }
        }
    } else if (date.month == 4 || date.month == 6 || date.month == 9 || date.month == 11) {
        if (date.day < 1 || date.day > 30) {
            printf("无效的日期\n");
            return 1;
        }
    } else {
        if (date.day < 1 || date.day > 31) {
            printf("无效的日期\n");
            return 1;
        }
    }
    days += date.day;
    printf("这是 %d 年的第 %d 天\n", date.year, days);
}