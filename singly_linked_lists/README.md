# Singly Linked Lists

This directory contains C programs that implement and manipulate singly linked lists (`list_t`).

## Data structure

```c
typedef struct list_s
{
	char *str;
	unsigned int len;
	struct list_s *next;
} list_t;
```

## Files

| File | Description |
|------|-------------|
| `lists.h` | Header file with the `list_t` structure and function prototypes |
| `0-print_list.c` | `print_list`: prints all elements of a `list_t` list and returns the number of nodes |
| `1-list_len.c` | `list_len`: returns the number of elements in a `list_t` list |
| `2-add_node.c` | `add_node`: adds a new node at the beginning of a `list_t` list |
| `3-add_node_end.c` | `add_node_end`: adds a new node at the end of a `list_t` list |
| `4-free_list.c` | `free_list`: frees a `list_t` list |

## Function: print_list

Prototype: `size_t print_list(const list_t *h);`

- Prints each node as `[len] str`.
- If `str` is `NULL`, prints `[0] (nil)`.
- Returns the number of nodes.

## Compilation

```bash
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-print_list.c -o a
```

## Author

KHALID-115
