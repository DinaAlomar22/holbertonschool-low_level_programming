# Valgrind & AI Memory Tracer Analysis

## 1. Valgrind Execution & Flags
Compiled with -Wall -Wextra -Werror -pedantic -std=gnu89 -g and analyzed using:
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example

## 2. Reported Issues & Memory Reasoning
- heap_example.c — Memory Leak (definitely lost: 6 bytes):
  - Memory object: Heap char buffer ("Alice\0", 6 bytes) allocated in person_new for alice->name.
  - Cause: person_free_partial(alice) frees the Person struct (free(p)) without calling free(p->name) first, losing the only pointer to "Alice\0" (leak due to lost ownership).
- aliasing_example.c — Invalid Read & Invalid Write (Use-After-Free):
  - Memory object: Heap int array of 5 elements (20 bytes) allocated in make_numbers(5) and shared by a and b (b = a).
  - Cause: free(a) frees the 20-byte block, leaving b as a dangling pointer. Reading b[2] (Invalid read) and writing b[3] = 1234 (Invalid write) access freed heap memory (Undefined Behavior).

## 3. Critical Review of AI Explanations
- AI Error 1 (aliasing_example.c): An initial AI explanation claimed Invalid read / Invalid write happened because b was uninitialized or out of bounds (index 2 and 3).
  - Why it is wrong: b points to a valid 20-byte array (indices 0..4) via b = a; the error is use-after-free after free(a).
- AI Error 2 (heap_example.c): An initial AI summary claimed person_free_partial(alice) failed to free the Person struct itself, causing the 6-byte leak.
  - Why it is wrong: person_free_partial frees the Person struct (free(p)), while the leaked 6 bytes are specifically the separate heap string "Alice\0" pointed to by alice->name.
