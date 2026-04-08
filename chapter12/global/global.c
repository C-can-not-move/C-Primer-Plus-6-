#pragma warning(disable : 4996)
/* global.c -- 使用外部变量 */
#include <stdio.h>
int x = 10;
int units = 0;
void critic(void);
int main(void)
{
	/* 外部变量 */
	extern int units; /* 可选的重复声明(可以不写直接用) */
	printf("How many pounds to a firkin of butter?\n");
	scanf("%d", &units);
	while (units  != 56)
		critic();
	printf("You must have looked it up!\n");
	return 0;
}
void critic(void)
{
	/* 删除了可选的重复声明 */
	printf("No luck, my friend. Try again.\n");
	scanf("%d", &units);
}