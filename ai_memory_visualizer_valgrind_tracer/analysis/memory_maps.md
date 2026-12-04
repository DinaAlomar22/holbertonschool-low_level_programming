# Memory Maps and Lifetime Analysis

## 1. Stack vs. Heap Lifetimes
- **Stack**: Automatic allocation on function call and automatic reclamation on return (`stack_example.c` frames, `marker`, `local_int`, `local_buf`, `p_local`, and local pointers `a`, `b`, `alice`, `bob`). Valid only while the owning stack frame is active.
- **Heap**: Explicit allocation via `malloc` and reclamation via `free` (`aliasing_example.c` array, `heap_example.c` `Person` structs and `name` buffers). Remains allocated until `free` is called with the base pointer.
- **Aliasing**: Copying a pointer (`b = a` or `p_local = &local_int`) creates a second reference to the same address, not a new copy of the data or a second independent ownership duty.

## 2. Step-by-Step Memory Maps

### 2.1 `stack_example.c`
- **Entry & recursion (`walk_stack(0, 3)` -> `3`)**: Each call pushes a `walk_stack` frame (`marker = depth * 10`) and calls `dump_frame("enter", depth)` (`local_int = 100 + depth`, `local_buf` 16 bytes starting with `'A' + depth`, `p_local = &local_int`).
- **Frame return & unwinding (`3` -> `0`)**: Returning from `dump_frame` invalidates `local_int`, `local_buf`, and `p_local` for that call. Returning from each `walk_stack` call invalidates its `marker` after `dump_frame("exit", depth)` finishes.

### 2.2 `aliasing_example.c`
- **Allocation & aliasing**: `make_numbers(5)` allocates `5 * sizeof(int)` on the heap (`0, 11, 22, 33, 44`), and `main` stores the address in `a`, then copies it into `b` (`b = a`). Both `a` and `b` point to the same heap block.
- **After `free(a)`**: The heap block is freed, while both `a` and `b` remain in `main` as dangling pointers. Reading `b[2]` or writing `b[3] = 1234` accesses freed heap memory (Undefined Behavior / use-after-free).

### 2.3 `heap_example.c`
- **Allocations**: `person_new` allocates a `Person` struct on the heap and a separate `char` buffer (`len + 1` bytes) on the heap for `p->name` (`"Alice\0"` for `alice`, `"Bob\0"` for `bob`).
- **Deallocation & leak**: For `bob`, `free(bob->name)` and `free(bob)` free both heap blocks. For `alice`, `person_free_partial(alice)` calls `free(p)` only and never frees `alice->name`, leaking the `name` buffer on the heap.

## 3. Critical Review of AI Output
- **Mistake 1 (`aliasing_example.c`)**: An initial AI explanation claimed `free(a)` resets `b` to `NULL` or makes reading `b[2]` safe. **Correction**: `free` cannot modify `b` in `main`; `b` keeps the stale heap address as a dangling pointer, making `b[2]` read and `b[3] = 1234` write use-after-free Undefined Behavior.
- **Mistake 2 (`heap_example.c`)**: An initial AI summary claimed `person_free_partial(alice)` frees both the `Person` struct and `alice->name`. **Correction**: `struct Person` only holds a pointer (`char *name`) to a separate heap allocation, so `free(p)` alone leaves the `name` string leaked on the heap.
