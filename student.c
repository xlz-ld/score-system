/**
 * @file student.c
 * @brief 学生成绩管理系统功能实现
 * 
 * 实现了 student.h 中声明的所有功能函数，包括录入、查询、排序、删除、
 * 文件读写等。每个函数均包含详细注释说明其作用和实现逻辑。
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

/* 科目名称，用于界面显示 */
const char *subjectNames[SUBJECT_COUNT] = {"语文", "数学", "英语"};

/**
 * @brief 计算学生的总分和平均分
 * @param s 指向 Student 结构体的指针
 * 
 * 遍历 scores 数组求和，并计算平均值存入结构体对应字段。
 */
static void calculateScores(Student *s)
{
    float sum = 0.0f;
    int i;
    
    /* 累加三门课程成绩 */
    for (i = 0; i < SUBJECT_COUNT; i++) {
        sum += s->scores[i];
    }
    
    s->total = sum;
    /* 平均分保留一位小数即可，计算时先得到浮点结果 */
    s->average = sum / SUBJECT_COUNT;
}

/**
 * @brief 根据学号查找学生在数组中的下标
 * @param students 学生数组
 * @param count 当前学生人数
 * @param id 要查找的学号
 * @return 找到返回下标，未找到返回 -1
 */
static int findById(Student students[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (students[i].id == id) {
            return i;  /* 找到目标学生 */
        }
    }
    return -1;  /* 未找到 */
}

/**
 * @brief 打印单个学生的完整信息
 * @param s 要打印的学生结构体
 */
static void printStudent(const Student *s)
{
    int i;
    
    /* 表格式输出各项信息，字段宽度固定便于对齐 */
    printf("%-10d %-12s", s->id, s->name);
    for (i = 0; i < SUBJECT_COUNT; i++) {
        printf("%-10.1f", s->scores[i]);
    }
    printf("%-10.1f %-10.1f\n", s->total, s->average);
}

/**
 * @brief 打印表头
 */
static void printHeader(void)
{
    int i;
    printf("%-10s %-12s", "学号", "姓名");
    for (i = 0; i < SUBJECT_COUNT; i++) {
        printf("%-10s", subjectNames[i]);
    }
    printf("%-10s %-10s\n", "总分", "平均分");
    
    /* 分隔线 */
    printf("-------------------------------------------------------------\n");
}

/**
 * @brief 清空输入缓冲区，防止非法输入导致死循环
 */
static void clearInputBuffer(void)
{
    int c;
    /* 持续读取缓冲区字符直到遇到换行符或文件结束 */
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ===================== 接口函数实现 ===================== */

void initSystem(int *count)
{
    /* 将当前学生人数清零，表示系统初始为空 */
    *count = 0;
    printf("[系统初始化完成]\n");
}

void inputStudent(Student students[], int *count)
{
    int i;
    Student temp;
    
    /* 检查是否已达到系统容量上限 */
    if (*count >= MAX_STUDENTS) {
        printf("系统人数已满，无法继续录入！\n");
        return;
    }
    
    printf("\n===== 录入学生成绩 =====\n");
    
    /* 输入学号并校验唯一性 */
    printf("请输入学号: ");
    while (scanf("%d", &temp.id) != 1) {
        printf("输入无效，请重新输入学号: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    /* 检查学号是否已存在 */
    if (findById(students, *count, temp.id) != -1) {
        printf("学号 %d 已存在，录入失败！\n", temp.id);
        return;
    }
    
    /* 输入姓名 */
    printf("请输入姓名: ");
    fgets(temp.name, NAME_LEN, stdin);
    /* 去掉 fgets 读入的末尾换行符 */
    temp.name[strcspn(temp.name, "\n")] = '\0';
    
    /* 循环输入三门课程成绩 */
    for (i = 0; i < SUBJECT_COUNT; i++) {
        printf("请输入%s成绩: ", subjectNames[i]);
        while (scanf("%f", &temp.scores[i]) != 1) {
            printf("输入无效，请重新输入%s成绩: ", subjectNames[i]);
            clearInputBuffer();
        }
        clearInputBuffer();
    }
    
    /* 计算总分和平均分 */
    calculateScores(&temp);
    
    /* 将临时变量存入数组，并增加学生人数 */
    students[*count] = temp;
    (*count)++;
    
    printf("学生 %s（学号 %d）录入成功！\n", temp.name, temp.id);
}

void queryStudent(Student students[], int count)
{
    int choice;
    int id;
    int index;
    char name[NAME_LEN];
    int found = 0;
    int i;
    
    /* 无数据时直接返回 */
    if (count == 0) {
        printf("当前没有学生记录，无法查询！\n");
        return;
    }
    
    printf("\n===== 查询学生成绩 =====\n");
    printf("1. 按学号查询\n");
    printf("2. 按姓名查询\n");
    printf("请选择查询方式: ");
    while (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("输入无效，请重新选择（1 或 2）: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    printHeader();
    
    if (choice == 1) {
        /* 按学号精确查询 */
        printf("请输入学号: ");
        scanf("%d", &id);
        clearInputBuffer();
        
        index = findById(students, count, id);
        if (index != -1) {
            printStudent(&students[index]);
        } else {
            printf("未找到学号为 %d 的学生！\n", id);
        }
    } else {
        /* 按姓名查询，支持同名学生全部列出 */
        printf("请输入姓名: ");
        fgets(name, NAME_LEN, stdin);
        name[strcspn(name, "\n")] = '\0';
        
        for (i = 0; i < count; i++) {
            if (strcmp(students[i].name, name) == 0) {
                printStudent(&students[i]);
                found = 1;
            }
        }
        
        if (!found) {
            printf("未找到姓名为 %s 的学生！\n", name);
        }
    }
}

void displayAllStudents(Student students[], int count)
{
    int i;
    
    printf("\n===== 所有学生成绩 =====\n");
    
    if (count == 0) {
        printf("当前没有学生记录！\n");
        return;
    }
    
    printHeader();
    
    /* 遍历数组，逐行打印每个学生信息 */
    for (i = 0; i < count; i++) {
        printStudent(&students[i]);
    }
    
    printf("共计 %d 名学生\n", count);
}

void sortStudents(Student students[], int count)
{
    int i, j;
    Student temp;
    
    if (count == 0) {
        printf("当前没有学生记录，无法排序！\n");
        return;
    }
    
    printf("\n===== 按总分降序排序 =====\n");
    
    /* 使用冒泡排序，按 total 从大到小排列 */
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (students[j].total < students[j + 1].total) {
                /* 交换相邻元素 */
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    
    printf("排序完成！\n");
    /* 排序后顺便展示结果 */
    displayAllStudents(students, count);
}

void deleteStudent(Student students[], int *count)
{
    int id;
    int index;
    int i;
    char confirm;
    
    if (*count == 0) {
        printf("当前没有学生记录，无法删除！\n");
        return;
    }
    
    printf("\n===== 删除学生信息 =====\n");
    printf("请输入要删除的学生学号: ");
    while (scanf("%d", &id) != 1) {
        printf("输入无效，请重新输入学号: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    index = findById(students, *count, id);
    if (index == -1) {
        printf("未找到学号为 %d 的学生，删除失败！\n", id);
        return;
    }
    
    /* 二次确认，避免误删 */
    printf("确认删除学号 %d、姓名 %s 的学生吗？(y/n): ", 
           students[index].id, students[index].name);
    scanf("%c", &confirm);
    clearInputBuffer();
    
    if (confirm != 'y' && confirm != 'Y') {
        printf("已取消删除。\n");
        return;
    }
    
    /* 将目标位置之后的所有元素前移一位，覆盖被删除记录 */
    for (i = index; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }
    
    /* 学生总数减一 */
    (*count)--;
    printf("学号 %d 的学生已删除！\n", id);
}

void saveToFile(Student students[], int count, const char *filename)
{
    int i, j;
    FILE *fp;
    
    /* 以写入模式打开文件，若不存在则创建，存在则覆盖 */
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法打开文件 %s，保存失败！\n", filename);
        return;
    }
    
    /* 第一行写入学生数量，便于读取时确定记录条数 */
    fprintf(fp, "%d\n", count);
    
    /* 逐行写入每个学生的完整信息 */
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s", students[i].id, students[i].name);
        for (j = 0; j < SUBJECT_COUNT; j++) {
            fprintf(fp, " %.1f", students[i].scores[j]);
        }
        fprintf(fp, " %.1f %.1f\n", students[i].total, students[i].average);
    }
    
    fclose(fp);
    printf("成功将 %d 名学生数据保存到 %s\n", count, filename);
}

void readFromFile(Student students[], int *count, const char *filename)
{
    int i, j;
    int n;
    FILE *fp;
    
    /* 打开文件读取 */
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("无法打开文件 %s，读取失败！\n", filename);
        return;
    }
    
    /* 先读取记录总数 */
    if (fscanf(fp, "%d", &n) != 1) {
        printf("文件格式错误或为空！\n");
        fclose(fp);
        return;
    }
    
    /* 校验读取数量是否合法 */
    if (n < 0 || n > MAX_STUDENTS) {
        printf("文件中学生数量异常（%d），读取失败！\n", n);
        fclose(fp);
        return;
    }
    
    /* 清空当前内存中的数据，用文件内容覆盖 */
    *count = 0;
    
    /* 逐条读取学生记录 */
    for (i = 0; i < n; i++) {
        Student temp;
        if (fscanf(fp, "%d %s", &temp.id, temp.name) != 2) {
            break;  /* 文件提前结束则停止读取 */
        }
        
        for (j = 0; j < SUBJECT_COUNT; j++) {
            fscanf(fp, "%f", &temp.scores[j]);
        }
        fscanf(fp, "%f %f", &temp.total, &temp.average);
        
        students[*count] = temp;
        (*count)++;
    }
    
    fclose(fp);
    printf("成功从 %s 读取 %d 名学生数据\n", filename, *count);
}
