#include <stdio.h>
#include <stdlib.h>

int **make_grid(int rows)
{
	int **grid = malloc(sizeof(int *) * rows);
	int i;

	for (i = 0; i < rows; i++)
		grid[i] = NULL;
	return (grid);
}

int main(void)
{
	int **g = make_grid(2);

	printf("g    = %p\n", (void *)g);
	printf("g[0] = %p\n", (void *)g[0]);
	g[0][0] = 5;
	printf("unreachable\n");
	free(g);
	return (0);
}
