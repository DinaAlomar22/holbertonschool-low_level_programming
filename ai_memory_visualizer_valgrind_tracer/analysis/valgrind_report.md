# Valgrind Memory Tracer Report

## 1. `heap_example.c` Analysis
- **Allocations (`person_new`)**: Allocates a `Person` struct on the heap and a separate `char` buffer (`len + 1` bytes) for `p->name` (`"Alice\0"` and `"Bob\0"`).
- **Proper Deallocation (`bob`)**: Calling `free(bob->name)` followed by `free(bob)` releases both heap blocks cleanly.
- **Memory Leak (`alice`)**: `person_free_partial(alice)` calls `free(p)` on the `Person` struct only and never frees `p->name`. Once `alice` struct is freed, the pointer to `"Alice\0"` is lost, causing a **definitely lost** heap leak (6 bytes for `"Alice\0"`).

## 2. `aliasing_example.c` Analysis
- **Aliasing (`b = a`)**: `make_numbers(5)` allocates `5 * sizeof(int)` on the heap and returns its base address to `a`; `b = a` makes `b` point to the exact same heap block.
- **Dangling Pointers & Use-After-Free**: After `free(a)`, the heap block is freed while both `a` and `b` remain non-NULL local pointers holding the old heap address. Reading `b[2]` triggers an **Invalid read** (use-after-free), and writing `b[3] = 1234` triggers an **Invalid write** (use-after-free).
