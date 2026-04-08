/* put_out.c -- 使用 puts() */
//每个字符串独占一行，因为puts()在显示字符串时会自动在其末尾添加一个换行符
#include <stdio.h>
#define DEF "I am a #defined string."
int main(void)
{
	char str1[80] = "An array was initialized to me.";
	const char* str2 = "A pointer was initialized to me.";
	puts("I'm an argument to puts().");
	puts(DEF);
	puts(str1);
	puts(str2);
	puts(&str1[5]);
	puts(str1+5);
	puts(&str2[5]);
	puts(str2+5);
	return 0;
}