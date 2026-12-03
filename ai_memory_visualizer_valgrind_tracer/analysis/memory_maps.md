# Memory Maps

## Program 1: 3-alloc_grid.c (driver: grid_main.c)

Build: `gcc -g -O0 -Wall -Wextra -o grid 3-alloc_grid.c grid_main.c`
Platform: Ubuntu 22.04, x86-64, glibc 2.35. `int *` = 8 bytes, `int` = 4 bytes.
ASLR changes addresses on every run, so each table is tied to one run.

### Checkpoint A: entry to alloc_grid(3, 2) (gdb run 1)
| Region | Name | Address | Value | Lifetime |
|--------|------|---------|-------|----------|
| Stack (main) | g | 0x7ffd22eee500 | uninitialized | until main returns |
| Stack (main) | i | 0x7ffd22eee4fc | uninitialized | until main returns |
| Stack (alloc_grid) | saved return address | 0x7ffd22eee4e8 | 0x5620987ce349 | until alloc_grid returns |
| Stack (alloc_grid) | saved rbp | 0x7ffd22eee4e0 | caller's rbp | until alloc_grid returns |
| Stack (alloc_grid) | saved rbx | 0x7ffd22eee4d8 | caller's rbx | until alloc_grid returns |
| Stack (alloc_grid) | grid | 0x7ffd22eee4c8 | uninitialized | until alloc_grid returns |
| Stack (alloc_grid) | width | 0x7ffd22eee4bc | 3 | until alloc_grid returns |

rsp = 0x7ffd22eee4b0. The callee's frame is below main's: the stack grows toward lower addresses.

A separate gdb run (different ASLR layout) showed that alloc_grid's locals i, j and the parameter height all have real stack addresses: &height = 0x7fff30756718, &i = 0x7fff30756720, &j = 0x7fff30756724 (main's &g was 0x7fff30756760 in that run). So they live in memory, not only in registers. At the first line their values happened to be 0, but they are uninitialized and the value is not guaranteed.

### Checkpoint B: after grid = malloc(sizeof(int *) * height)
- Heap block H0, 16 bytes requested. `grid` holds its address.
- grid[0] and grid[1] are uninitialized.

### Checkpoint C: after the allocation loop
- H1 and H2, 12 bytes requested each, zeroed.
- grid[0] holds H1's address, grid[1] holds H2's address.
- Observed (normal run): g = 0x562da3de06b0, g[0] = 0x562da3de06d0, g[1] = 0x562da3de06f0.
- Observed: &g[0] == g, and &g[1] == &g[0] + 8.

### Checkpoint D: after return (grid), back in main
- alloc_grid's frame is dead. grid, width, height, i, j no longer exist.
- H0, H1, H2 are still alive (heap lifetime is independent of any frame).
- gdb `finish` returned 0x5620d879a6b0, a heap address: a copy of grid's value, stored in main's g.
- g and the dead grid were separate variables holding the same value.
- g (a stack variable at &g) is not H0. It holds H0's address.
- g[0] is a separate heap slot holding H1's address.

### Checkpoint E: after free(g[0]), free(g[1]), free(g)
- g, g[0], g[1] still contain their old numbers: dangling pointers.
- Reading or writing through them is undefined behavior.
- Calling free(g) first would lose the row addresses and leak H1 and H2.

### Validation
- Valgrind: 4 allocs, 4 frees, 0 errors, no leaks.
- 3 of the 4 allocs come from alloc_grid. The 4th comes from libc.

## AI Correction Log

### Correction 1: block sizes vs. real spacing
**Claim by AI:** H0 is 16 bytes, H1 and H2 are 12 bytes each, with addresses about that far apart.
**Why it was incomplete:** those are requested sizes. glibc rounds each request up to a chunk (minimum 32 bytes on 64-bit), so the real spacing is larger.
**Evidence:** g = ...06b0, g[0] = ...06d0, g[1] = ...06f0. The gaps are 0x20 = 32 bytes.
**Corrected version:** H0, H1, H2 start at ...06b0, ...06d0, ...06f0, 32 bytes apart.

### Correction 2: number of heap blocks
**Claim by AI:** the heap contains exactly 3 blocks.
**Evidence:** Valgrind reported 4 allocs and 4 frees.
**Corrected version:** 3 blocks come from alloc_grid. The 4th is allocated internally by libc.

### Correction 3: addresses under Valgrind
**Claim by AI:** (implicit) addresses would match the normal run.
**Evidence:** under Valgrind g = 0x4a8c480 and the spacing is 0x50, not 0x20.
**Corrected version:** Valgrind uses its own allocator and a simulated CPU. Use it for leaks and errors only.

### Correction 4: locals assumed to be "garbage in registers"
**Claim by AI:** alloc_grid's i and j might live in registers, not in memory.
**Evidence:** `p &i`, `p &j`, `p &height` returned real stack addresses at -O0.
**Corrected version:** at -O0 these variables have stack slots. Their initial value is indeterminate; seeing 0 in one run is luck, not a guarantee.
