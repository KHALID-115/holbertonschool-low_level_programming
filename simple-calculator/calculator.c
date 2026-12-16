#include <stdio.h>

/**
 * print_menu - Prints the calculator menu
 */
void print_menu(void)
{
	printf("Simple Calculator\n");
	printf("1) Add\n");
	printf("2) Subtract\n");
	printf("3) Multiply\n");
	printf("4) Divide\n");
	printf("0) Quit\n");
}

/**
 * main - Entry point, loops the menu until the user quits
 *
 * Return: Always 0 (Success)
 */
int main(void)
{
	int choice;
	double a, b;

	print_menu();

	while (1)
	{
		printf("Choice: ");

		if (scanf("%d", &choice) != 1)
			return (1);

		if (choice == 0)
		{
			printf("Bye!\n");
			break;
		}

		if (choice < 1 || choice > 4)
		{
			printf("Invalid choice\n");
			continue;
		}

		printf("A: ");
		if (scanf("%lf", &a) != 1)
			return (1);
		printf("B: ");
		if (scanf("%lf", &b) != 1)
			return (1);

		if (choice == 1)
			printf("Result: %.10g\n", a + b);
		else if (choice == 2)
			printf("Result: %.10g\n", a - b);
		else if (choice == 3)
			printf("Result: %.10g\n", a * b);
		else if (b == 0)
			printf("Error: division by zero\n");
		else
			printf("Result: %.10g\n", a / b);
	}

	return (0);
}
