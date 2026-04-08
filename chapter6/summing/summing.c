#pragma warning(disable : 4996)
/* summing.c -- 根据用户键入的整数求和 */
#include <stdio.h>
int main(void)
{
	long num;
	long sum = 0L;
	int status;
	/* 把sum初始化为0 */
	printf("Please enter an integer to be summed ");
	printf("(q to quit): ");
	status  = scanf("%ld", &num);
	while (status == 1)
	{
		/* == 的意思是“等于” */
		sum  = sum  + num;
		printf("Please enter next integer (q to quit): ");
		status  = scanf("%ld", &num);//scanf()返回成功读取项的数量
	}
	printf("Those integers sum to %ld.\n", sum);
	return 0;
}