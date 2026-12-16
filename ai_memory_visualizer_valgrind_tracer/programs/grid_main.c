#include <stdio.h>
#include <stdlib.h>
#include "main.h"

int main(void)
{
	int **g;
	int i;

	printf("&g (stack)  = %p\n", (void *)&g);
	printf("&i (stack)  = %p\n", (void *)&i);
	g = alloc_grid(3, 2);
	if (g == NULL)
		return (1);
	printf("g           = %p\n", (void *)g);
	for (i = 0; i < 2; i++)
		printf("&g[%d]=%p  g[%d]=%p\n", i, (void *)&g[i], i, (void *)g[i]);
	for (i = 0; i < 2; i++)
		free(g[i]);
	free(g);
	return (0);
}
