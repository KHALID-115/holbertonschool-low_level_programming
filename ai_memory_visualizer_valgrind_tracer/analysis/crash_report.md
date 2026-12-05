# Crash Report: crash.c

Platform: Ubuntu 22.04, x86-64, glibc 2.35, Valgrind 3.18.1. Build: `gcc -g -O0 -Wall -Wextra -o crash crash.c`.

## 1. Description of the crash

`crash` stops at `crash.c:20` (`g[0][0] = 5;`) with SIGSEGV. gdb shows the faulting instruction `movl $0x5,(%rax)`, a 4-byte store through the address in `rax`. Valgrind reports `Invalid write of size 4`, `Address 0x0 is not stack'd, malloc'd or (recently) free'd`, and `Access not within mapped region at address 0x0`.

Output before the fault: `g = 0x5600f39ac2a0` (heap address, valid) and `g[0] = (nil)`. `unreachable` is never printed.

## 2. Root cause

`make_grid(2)` allocates only the array of row pointers (16 bytes, 2 x `int *`) and then sets both slots to `NULL`. It never allocates the rows themselves. Back in `main`, `g[0]` is therefore `NULL`, and `g[0][0] = 5` dereferences it.

Causal chain:
1. `malloc(sizeof(int *) * 2)` returns a valid heap block H0 (16 bytes). `g` (stack, `&g = 0x7ffed5e55528`) holds H0's address.
2. The loop in `make_grid` writes `NULL` into `H0[0]` and `H0[1]`.
3. `main` evaluates `g[0]`: it reads `H0[0]` (valid read, heap) and gets `0x0`.
4. The expression `g[0][0]` computes the address `0x0 + 0 * sizeof(int) = 0x0` and the compiler emits `movl $0x5,(%rax)` with `rax` = 0.
5. Address 0x0 belongs to no mapping in the process's address space (the page is not mapped on purpose, so null dereferences fault). The CPU raises a page fault and the kernel delivers SIGSEGV.

The segfault is therefore deterministic: the value in `g[0]` is fixed by the program's own code, not by chance.

## 3. Why the access is invalid

- Category of undefined behavior: **null pointer dereference** (write through a null pointer). The C standard gives no meaning to dereferencing `NULL`.
- Memory regions: the pointer slot `g[0]` lives on the **heap** (inside H0) and was read correctly. The variable `g` lives on the **stack**. The **accessed** address 0x0 is in neither region: it is unmapped.
- Not stack overflow, not use-after-free, not heap overflow: H0 was never freed and every access to H0 was within its 16 bytes.
- Valgrind's "still reachable: 1,040 bytes in 2 blocks" (H0 = 16 bytes, stdout buffer = 1,024 bytes) is a side effect: the crash skipped `free(g)`. The blocks are still reachable because `g` was still on the stack, so they are not leaks due to lost ownership.

## 4. Suggested fix (clearly a suggestion, not applied)

Allocate each row inside `make_grid`, check every `malloc`, and free already-allocated rows if one fails (the same pattern as `alloc_grid` in `malloc_free/3-alloc_grid.c`). Also check `grid == NULL` before the loop.

## 5. Critique of AI-provided explanations

| AI suggestion | Evaluation |
|---|---|
| "malloc returned NULL" | Wrong. `g = 0x5600f39ac2a0` is non-null. The NULL is `g[0]`, written by our own loop. |
| "Stack overflow" | Wrong. No recursion or large arrays, and the faulting address is 0x0, not near the stack limit. |
| "g[0] was never allocated" | Correct: this is the root cause. |
| Fix: allocate rows in `make_grid` | Correct, but it also needs NULL checks on each malloc. |
| Fix: allocate `g[0]` in `main` with `calloc` | Works, but breaks encapsulation: the caller must know how the grid is built. |
| AI predicted the fault at `crash.c:21` | Wrong by one line. The real line is 20 (confirmed by gdb and Valgrind). |
| AI predicted the leak summary would show a lost block | Wrong. Valgrind shows `still reachable`, not `definitely lost`, because `g` was still live on the stack. |
| AI assumed the stdout buffer is 4,096 bytes (from the uaf.c run) | Wrong for this run: 1,040 - 16 = 1,024. Buffer size depends on whether stdout is a terminal or a pipe. |
