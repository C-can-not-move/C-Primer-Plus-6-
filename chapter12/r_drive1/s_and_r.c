/* s_and_r.c -- contains rand1() and srand1() */
/* Use ANSI C portable algorithm */
#include <stdio.h>
static unsigned long int next = 1; /* seed */
int rand1(void)
{
	/* magic formula to generate pseudo-random numbers */
	next = next * 1103515245 + 12345;
	return (unsigned int)(next/65536) % 32768;
}
void srand1(unsigned int seed)
{
	next = seed;
}