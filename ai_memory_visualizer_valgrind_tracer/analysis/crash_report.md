# Crash Report: `crash_example.c`

## 1. Fault Summary
- **Symptom**: Segmentation fault (`SIGSEGV`) when executing `nums[0] = 42` in `main`.
- **Root Cause**: `allocate_numbers(n)` checks `if (n <= 0) return NULL;`. Since `n` is `0` in `main`, `nums` receives `NULL`. Dereferencing `nums[0]` attempts to write to address `0x0` (invalid/unmapped memory), causing a deterministic segmentation fault.

## 2. Causal Chain
1. `main` sets `int *nums = NULL;` and `int n = 0;`.
2. `nums = allocate_numbers(n);` returns `NULL` without allocating heap memory.
3. `main` does not check `if (!nums)` and executes `nums[0] = 42;`.
4. Writing through a `NULL` pointer triggers an invalid memory access -> OS raises `SIGSEGV` (segmentation fault).

## 3. Fix / Prevention
- Check `if (!nums)` after calling `allocate_numbers(n)` before accessing `nums[0]` or calling `free(nums)`.
