#pragma warning(disable : 4996)
/* copy2.c -- 使用 strcpy() */
#include <stdio.h>
#include <string.h>  // 提供strcpy()的函数原型
#define WORDS  "beast"
#define SIZE 40
int main(void)
{
	const char* orig = WORDS;
	char copy[SIZE] = "Be the best that you can be.";
	char* ps;
	puts(orig);
	puts(copy);
	ps  = strcpy(copy + 7, orig);//返回的是第 1个参数的值，即一个字符的地址
	puts(copy);
	puts(ps);
	return 0;
}