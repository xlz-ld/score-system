/**
 * @file student.h
 * @brief 学生成绩管理系统头文件
 * 
 * 本文件定义了学生结构体、系统常量以及所有功能函数的声明。
 * 包含：录入、查询、排序、删除、保存文件、读取文件等接口。
 */

#ifndef STUDENT_H
#define STUDENT_H

/* ===================== 宏定义 / 常量 ===================== */

/** 系统最多支持的学生人数 */
#define MAX_STUDENTS 100

/** 学生姓名最大长度（包含结束符 '\0'） */
#define NAME_LEN 50

/** 科目数量（语文、数学、英语） */
#define SUBJECT_COUNT 3

/** 数据文件名，用于保存和读取学生成绩 */
#define DATA_FILE "data.txt"

/* ===================== 数据结构 ===================== */

/**
 * @struct Student
 * @brief 学生信息结构体
 * 
 * 存储一个学生的学号、姓名、三门课程成绩，以及自动计算的总分和平均分。
 */
typedef struct {
    int id;                         /**< 学号，作为学生的唯一标识 */
    char name[NAME_LEN];            /**< 学生姓名 */
    float scores[SUBJECT_COUNT];    /**< 三门课程成绩：0-语文、1-数学、2-英语 */
    float total;                    /**< 三门课程总分 */
    float average;                  /**< 三门课程平均分 */
} Student;

/* ===================== 功能函数声明 ===================== */

/**
 * @brief 初始化学生成绩管理系统
 * @param count 指向当前学生人数的指针，初始化为 0
 */
void initSystem(int *count);

/**
 * @brief 录入一名学生成绩
 * @param students 学生数组
 * @param count 指向当前学生人数的指针，录入成功后自增
 * 
 * 检查人数是否已满、学号是否重复，输入三门成绩后自动计算总分和平均分。
 */
void inputStudent(Student students[], int *count);

/**
 * @brief 查询学生成绩
 * @param students 学生数组
 * @param count 当前学生人数
 * 
 * 支持按学号或姓名查询，找到后打印该学生完整信息。
 */
void queryStudent(Student students[], int count);

/**
 * @brief 显示所有学生成绩
 * @param students 学生数组
 * @param count 当前学生人数
 */
void displayAllStudents(Student students[], int count);

/**
 * @brief 按总分对学生成绩进行降序排序
 * @param students 学生数组
 * @param count 当前学生人数
 * 
 * 使用冒泡排序算法，按 total 字段从大到小排列。
 */
void sortStudents(Student students[], int count);

/**
 * @brief 删除学生信息
 * @param students 学生数组
 * @param count 指向当前学生人数的指针，删除成功后自减
 * 
 * 根据学号查找并删除对应学生记录，后续记录依次前移。
 */
void deleteStudent(Student students[], int *count);

/**
 * @brief 将学生数据保存到文本文件
 * @param students 学生数组
 * @param count 当前学生人数
 * @param filename 目标文件名
 * 
 * 文件格式：每行一条记录，字段以空格分隔，顺序为 学号 姓名 语文 数学 英语 总分 平均分。
 */
void saveToFile(Student students[], int count, const char *filename);

/**
 * @brief 从文本文件读取学生数据
 * @param students 学生数组
 * @param count 指向当前学生人数的指针，读取后更新为实际人数
 * @param filename 源文件名
 * 
 * 读取前会清空当前内存中的数据，文件不存在或为空时给出提示。
 */
void readFromFile(Student students[], int *count, const char *filename);

#endif /* STUDENT_H */
