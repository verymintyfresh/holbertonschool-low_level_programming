# Valgrind Analysis

## `stack_example` AI analysis

### Verdict: clean run

Valgrind found no memory errors and no leaks. The 1 alloc / 1 free (1,024 bytes) is balanced, and the error summary reports 0 errors from 0 contexts. The single heap allocation is probably the stdio output buffer, which glibc allocates on first use of printf. That would explain why you see exactly one allocation in a program that appears to use only the stack.

### Things worth knowing

Valgrind's stack addresses are not representative of a native run. Valgrind runs your program on a synthetic CPU with its own stack setup, so the absolute addresses and possibly the frame sizes can differ from a normal execution. The pattern (downward growth, constant stride) carries over, but run it without Valgrind if you want real-world numbers.

Memcheck's scope is limited for stack bugs. It catches uninitialised reads and invalid accesses well, but it cannot detect all stack buffer overflows within a frame. Memcheck doesn't know the bounds of individual stack variables, so an overflow of local_buf into local_int would go unnoticed. For that, compile with -fsanitize=address (AddressSanitizer) or use Valgrind's experimental exp-sgcheck in older versions.

Optimisation level affects the layout. At -O2, the compiler may eliminate or reorder locals, and tail-call optimisation could even remove the recursion's stack growth.

## `heap_example`

### Verdict: one definite memory leak, no memory errors

The leak is 6 bytes in 1 block, and it is classed as definitely lost, meaning nothing in the program still holds a pointer to it at exit, so it is a real leak. Memcheck found no invalid reads or writes, no use-after-free and no uninitialised-value use.

### The numbers
| Metric | Value | Meaning |
|--------|-------|---------|
| allocs / frees | 5 / 4 | One allocation was never freed, matching the 1 block in use at exit |
| in use at exit | 6 bytes in 1 block | The leaked block |
| total allocated | 1,066 bytes | Probably ~1,024 for the stdio buffer, as in your previous run, plus ~42 for the program's own data* |
| definitely lost | 6 bytes, 1 block | Real leak |
| indirectly lost / possibly lost / still reachable	| 0	| No other leak categories |

## What the output suggests

- Allocation order. The addresses show four program allocations in sequence: alice (0x…480), its name (0x…4d0), bob (0x…520), its name (0x…570). So each person is a struct plus a separately allocated name string. The 0x50 spacing is mostly Valgrind's allocator padding (redzones and bookkeeping), so it says little about the real block sizes.

- Which block leaked. I'm inferring here, since I don't have the source, but the numbers fit neatly. A 6-byte block is exactly a 5-character string plus a NUL, such as "Alice". If each struct is 16 bytes (a char * plus an int, with padding) and "Bob" takes 4 bytes, the program's total is 16 + 16 + 6 + 4 = 42 bytes, which matches the 1,066 − 1,024 remainder.

- Why it is "definitely lost", not "indirectly lost". If the leaked block were a struct that owned a name pointer, the name would show up as indirectly lost. Since indirectly lost is 0, the leaked block is a leaf, probably a name string, and the struct that pointed to it was freed (or the pointer was overwritten). The classic bug is:

```
free(alice);            // struct freed, but alice->name is now unreachable
```

The fix is to free the members first: 

```
free(alice->name);
free(alice);
```

Your program's title says the leak is deliberate, so this may be exactly what it demonstrates.

### Things worth knowing
"0 errors" doesn't mean clean here. By default (--leak-check=summary), leaks are reported but not counted as errors. With --leak-check=full, definite and possible leaks are counted, so a CI job using --error-exitcode would only fail on leaks if you enable that option.

## `aliasing_example`

### Verdict: 3 memory errors, all use-after-free, and no leaks

The program allocates a 20-byte block, frees it through one pointer (a), and then keeps using it through an alias (b). Memcheck reports a read, a write and another read of freed memory, which is textbook use-after-free via aliasing. Nothing leaked, and there is no double free.

### Reading a single error report

Each report has three parts, which together tell the whole story of the bug:

1. The bad access: at 0x40012AA: main. This is where the invalid read happened.
2. Where it was freed: Address 0x4abe488 is 8 bytes inside a block of size 20 free'd, with a stack showing free called from main at 0x4001286.
3. Where it was allocated: Block was alloc'd at, showing malloc called from make_numbers (0x40011A0), called from main (0x400122A).

The block is 20 bytes, which is 5 ints. Offsets 8 and 12 are a[2] and a[3], which are in bounds for the original allocation. So this is a purely temporal bug (wrong time), not a spatial one (wrong place). Memcheck's phrasing "inside a block ... free'd" is how it distinguishes this from a heap overflow.

### Why the program "worked"

The program printed 22 and 1234 with no crash. That is the dangerous part of use-after-free, because the behaviour is undefined and it often appears to work:

- free normally just returns memory to the allocator and doesn't unmap it, so the address remains readable.
- Under Valgrind, free is replaced by Valgrind's own version, which leaves the contents untouched and holds the block in a quarantine so it isn't reused. That's why b[2] still shows 22.
- In a normal run with glibc, the allocator usually writes its own bookkeeping into the first bytes of a freed chunk, so you would likely see garbage instead of 22. On recent glibc versions, small freed blocks go to a per-thread cache (tcache), which overwrites the first 16 bytes. The write to b[3] could also silently corrupt allocator metadata or a later allocation.

### Heap summary

2 allocs, 2 frees, 1,044 bytes is consistent with the 1,024-byte stdio buffer plus the 20-byte block. Every allocation was freed, so there are no leaks. Because there was only one free(a) and b was never freed, there is no double free.
