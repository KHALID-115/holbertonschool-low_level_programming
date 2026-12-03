#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int *p = malloc(sizeof(int) * 4);
	int *q = p;

	p[0] = 42;
	free(p);
	printf("%d\n", q[0]);
	return (0);
}
