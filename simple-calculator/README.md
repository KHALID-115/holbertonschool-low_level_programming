# Simple Calculator

A menu-driven calculator written in C.

## Description

The program prints a welcome line, displays a menu of operations,
and lets the user quit by choosing option 0.

## Files

| File | Description |
|------|-------------|
| calculator.c | Skeleton program: welcome line, menu, and quit option |

## Compilation

gcc -Wall -Wextra -Werror -pedantic -std=gnu89 calculator.c -o calculator

## Usage

./calculator

## Author

Khalid

## Number type

The calculator uses decimal numbers (double) for every operation.
Results are printed with up to 10 significant digits, without trailing
zeros (for example 35, -15, 2.5). Division by zero prints
"Error: division by zero".
