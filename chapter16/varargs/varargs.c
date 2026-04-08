//varargs.c -- use variable number of arguments
#include <stdio.h>
#include <stdarg.h>
double sum(int, ...);
int main(void)
{
	double s, t;
	s = sum(3, 1.1, 2.5, 13.3);
	t = sum(6, 1.1, 2.1, 13.1, 4.1, 5.1, 6.1);
	printf("return value for sum(3, 1.1, 2.5, 13.3):%g\n", s);// %g是以最短的方式输出浮点数
	printf("return value for sum(6, 1.1, 2.1, 13.1, 4.1, 5.1, 6.1): %g\n", t);
	return 0;
}
double sum(int lim, ...)
{
	va_list ap;
	double tot = 0;
	int i;
	va_start(ap, lim);// 将ap初始化为参数列表，lim是最后一个固定参数
	for (i = 0; i < lim; i++)
		// 声明一个对象储存参数
		// 把ap初始化为参数列表
		tot += va_arg(ap, double); // 访问参数列表中的下一个参数
	va_end(ap);
	return tot;
}