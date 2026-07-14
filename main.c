/**
 * @file main.c
 * @brief 学生成绩管理系统入口程序
 * 
 * 提供菜单式交互界面，调用 student.c 中实现的各项功能，
 * 实现学生成绩的录入、查询、排序、删除、保存和读取。
 */

#include <stdio.h>
#include <stdlib.h>
#include "student.h"

/* Windows 控制台默认代码页可能与 UTF-8 中文不匹配，
 * 运行时自动切换为 UTF-8 以避免乱码。 */
#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief 显示主菜单
 */
static void showMenu(void)
{
    printf("\n");
    printf("========== 学生成绩管理系统 ==========\n");
    printf("    1. 录入学生成绩\n");
    printf("    2. 查询学生成绩\n");
    printf("    3. 显示所有学生成绩\n");
    printf("    4. 按总分排序\n");
    printf("    5. 删除学生信息\n");
    printf("    6. 保存到文件\n");
    printf("    7. 从文件读取\n");
    printf("    0. 退出系统\n");
    printf("======================================\n");
    printf("请输入选项: ");
}

/**
 * @brief 清空输入缓冲区，处理非法输入
 */
static void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(void)
{
    /* 学生数组，用于存储所有学生记录 */
    Student students[MAX_STUDENTS];
    /* 当前系统中实际的学生人数 */
    int count = 0;
    int choice;
    
    /* Windows 平台下将控制台代码页设置为 UTF-8，确保中文正常显示 */
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    printf("欢迎使用学生成绩管理系统！\n");
    
    /* 主循环：持续显示菜单直到用户选择退出 */
    do {
        showMenu();
        
        /* 读取用户选择，若输入非法则提示重新输入 */
        while (scanf("%d", &choice) != 1) {
            printf("输入无效，请输入数字选项: ");
            clearInputBuffer();
        }
        clearInputBuffer();
        
        /* 根据选项调用对应功能函数 */
        switch (choice) {
            case 1:
                inputStudent(students, &count);
                break;
            case 2:
                queryStudent(students, count);
                break;
            case 3:
                displayAllStudents(students, count);
                break;
            case 4:
                sortStudents(students, count);
                break;
            case 5:
                deleteStudent(students, &count);
                break;
            case 6:
                saveToFile(students, count, DATA_FILE);
                break;
            case 7:
                readFromFile(students, &count, DATA_FILE);
                break;
            case 0:
                printf("感谢使用，再见！\n");
                break;
            default:
                printf("无效选项，请重新选择！\n");
                break;
        }
    } while (choice != 0);
    
    return 0;
}
