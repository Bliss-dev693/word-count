#include <stdio.h>
#include <string.h>
#include <ctype.h>

// 统计字符数
int countChar(FILE *fp) {
    int count = 0;
    char ch;
    while ((ch = fgetc(fp)) != EOF) {
        count++; // 所有字符均计数
    }
    rewind(fp); // 文件指针回到开头
    return count;
}

// 统计单词数
int countWord(FILE *fp) {
    int count = 0;
    char ch;
    int inWord = 0; // 标记是否在单词中，0为否，1为是
    while ((ch = fgetc(fp)) != EOF) {
        // 非空格、非逗号则为单词内容
        if (ch != ' ' && ch != ',') {
            if (!inWord) {
                inWord = 1;
                count++;
            }
        } else {
            inWord = 0;
        }
    }
    rewind(fp);
    return count;
}

int main(int argc, char *argv[]) {
    // 校验参数个数
    if (argc != 3) {
        printf("输入格式错误！正确格式：wordCount.exe -c/-w 文件名.txt\n");
        return 1;
    }
    // 打开文件
    FILE *fp = fopen(argv[2], "r");
    if (fp == NULL) {
        printf("文件打开失败，请检查文件名是否正确！\n");
        return 1;
    }
    // 解析参数并统计
    if (strcmp(argv[1], "-c") == 0) {
        int cNum = countChar(fp);
        printf("字符数：%d\n", cNum);
    } else if (strcmp(argv[1], "-w") == 0) {
        int wNum = countWord(fp);
        printf("单词数：%d\n", wNum);
    } else {
        printf("参数错误！仅支持-c（统计字符）和-w（统计单词）\n");
        fclose(fp);
        return 1;
    }
    // 关闭文件
    fclose(fp);
    return 0;
}
