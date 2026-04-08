#pragma warning(disable : 4996)
// boolean.c -- 使用_Bool类型的变量 variable
#include <stdio.h>
int main(void)
{
	long num;
	long sum = 0L;
	_Bool input_is_good;
	printf("Please enter an integer to be summed ");
	printf("(q to quit): ");
	input_is_good = (scanf("%ld", &num) == 1);
	while (input_is_good)
	{
		sum = sum + num;
		printf("Please enter next integer (q to quit): ");
		input_is_good = (scanf("%ld", &num) == 1);
	}
	printf("Those integers sum to %ld.\n", sum);
	return 0;
}
/* C99提供了stdbool.h头文件，该头文件让bool成为_Bool的别名，而且还
把true和false分别定义为1和0的符号常量。包含该头文件后，写出的代码可
以与C++兼容，因为C++把bool、true和false定义为关键字 */