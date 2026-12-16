# Valgrind Analysis

Platform: Ubuntu 22.04, x86-64, Valgrind 3.18.1, glibc 2.35.
Build: `gcc -g -O0 -Wall -Wextra`. Run: `valgrind --leak-check=full --track-origins=yes`.
Each program deliberately contains one memory misuse. All Valgrind output below is from real runs.

## 1. leak.c: leak due to lost ownership

Code:
    int *p = malloc(sizeof(int) * 4);   /* line 5 */
    p[0] = 1;
    p = NULL;                           /* last pointer overwritten */

Valgrind: `16 bytes in 1 blocks are definitely lost`, allocated at leak.c:5.
- Error type: memory leak (definitely lost).
- Memory object: one 16-byte heap block (4 ints).
- Misuse: `p` was the only pointer holding the block's address. `p = NULL` destroyed it before any `free`, so the block stays allocated until exit with no way to reach or free it. The lifetime never ended; ownership was lost.
- Memory-map view: heap block H alive, stack variable `p` no longer points to it, no other alias exists.

## 2. uaf.c: use-after-free (invalid read)

Code:
    int *p = malloc(sizeof(int) * 4);   /* line 6 */
    int *q = p;                         /* alias of p */
    p[0] = 42;
    free(p);                            /* line 10: lifetime ends */
    printf("%d\n", q[0]);               /* line 11: read through dangling q */

Valgrind: `Invalid read of size 4`, `Address ... is 0 bytes inside a block of size 16 free'd`.
- Error type: invalid read, use-after-free.
- Memory object: the 16-byte block allocated at line 6 and freed at line 10.
- Misuse: `p` and `q` held the same address (aliases). `free(p)` ended the block's lifetime, but `q` kept the old address and became a dangling pointer. Line 11 reads the freed block.
- Important: the program printed `42` and did not crash. The freed memory had not been overwritten, so the bug is silent. A correct output does not prove correct code.
- Link to memory_maps.md: this is the dangling-pointer situation of Checkpoint E, but here the pointer is actually dereferenced.

## 3. overflow.c: heap buffer overflow (invalid write)

Code:
    int *p = malloc(sizeof(int) * 4);   /* line 5: valid indices 0..3 */
    p[4] = 7;                           /* line 7 */

Valgrind: `Invalid write of size 4`, `Address ... is 0 bytes after a block of size 16 alloc'd`.
- Error type: invalid write, heap overflow by one element.
- Memory object: the 16-byte block from line 5.
- Misuse: `p[4]` is at `p + 16`, the first byte past the block's end. It is outside the object's bounds, so the write corrupts memory that does not belong to this allocation (allocator metadata or the next chunk).
- The block was freed correctly afterwards, so there is no leak: the bug is a bounds error, not a lifetime error.

## 4. uninit.c: use of uninitialized memory

Code:
    int *p = malloc(sizeof(int) * 4);   /* line 6 */
    if (p[0] == 5)                      /* line 8 */

Valgrind: `Conditional jump or move depends on uninitialised value(s)`, `Uninitialised value was created by a heap allocation` (uninit.c:6).
- Error type: use of uninitialized value.
- Memory object: the 16-byte block from line 6.
- Misuse: `malloc` does not zero memory. `p[0]` was read in a branch condition before any write, so the program's control flow depends on indeterminate data. `calloc` or an explicit write would avoid it.

## AI Correction Log

### Correction 1: unexpected 4096-byte allocation in uaf.c
**Claim by AI:** (implicit) uaf.c performs one allocation, the 16-byte block.
**Evidence:** Valgrind reports `2 allocs, 2 frees, 4,112 bytes allocated`.
**Why it was incomplete:** 4,096 of those bytes are the stdout buffer that libc allocates on the first `printf`, and frees at exit. It is not our code's allocation.
**Corrected version:** 1 allocation from our code (16 bytes) + 1 internal libc allocation (4,096 bytes). The same effect appeared as the "4th alloc" in the alloc_grid run.

### Correction 2: misleading expectation of a crash
**Claim by AI:** the use-after-free would show up as an obvious failure.
**Evidence:** the program printed `42` and exited normally; only Valgrind reports the error.
**Corrected version:** use-after-free is undefined behavior and often silent. The freed memory still held the old value. Absence of a crash proves nothing.

### Correction 3 (from Task 1): Valgrind addresses
**Claim by AI:** addresses under Valgrind match a normal run.
**Evidence:** under Valgrind the heap addresses and spacing differed from normal runs.
**Corrected version:** Valgrind uses its own allocator, so use it for errors and leaks only.
