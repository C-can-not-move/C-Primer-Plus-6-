/* subst.c -- 在字符串中替换 */
#include <stdio.h>
/*例如，如果x是一个宏形参，那么#x就是转换为字符串"x"的形参名。这个过程称为字符串化*/
#define PSQR(x) printf("The square of " #x " is %d.\n",((x)*(x)))
int main(void)
{
	int y = 5;
	PSQR(y);
	PSQR(2 + 4);
	return 0;
}