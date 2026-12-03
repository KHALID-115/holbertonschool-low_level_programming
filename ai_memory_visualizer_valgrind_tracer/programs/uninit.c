#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int *p = malloc(sizeof(int) * 4);

	if (p[0] == 5)
		printf("five\n");
	free(p);
	return (0);
}
