# Analysis of AI Memory Analysis

Both Claude Sonnet and Qwen 3.5 were quite decent at analysing the code and given output. I could only find very small issues with the output from Qwen, which is a much smaller model that was run locally. 

I ended up running memory analysis for all four of the programs, however in my own analysis we'll just look specifically at `stack_example` and `heap_example`.

## Stack frames vs heap allocations 

It is clear from the analysis that stack and heap addresses live at different parts of memory - usually stack addresses live closer to `0x7fffffffffff` and heap addresses live closer to `0x555555555555`; and these seem to be virtually allocated by program space, as these are 48-bit addresses in a 64-bit memory space.

Both stack and heap memory are assigned sequentially, with the stack growing down from the highest value and the heap growing up from the lowest. In the case of `stack_example`, we see that each successively-called stack frame creates new local variables which live only for the lifetime of that frame (or rather, the function call which creates them). In order for memory to persist outside of a function call, `malloc()` **must** be used to allocate memory on the heap, which persists once the corresponding stack frame has been destroyed.

## Who owns memory, and when does it become invalid?

At the highest level, the OS owns all of the memory that a program is assigned; which is why memory leaks on program exit can still be cleaned up. Within a program, memory becomes invalid when pointers to that memory are freed, or when the stack frame referring to the memory is destroyed.

In terms of heap memory, this is owned by the program itself, and the program should free it when the heap is finished being used; no later and no earlier. 

## Pointers and Aliasing

Pointers refer to the same memory when one pointer is aliased to another. Using a line of code such as `int *a = ptr;` creates an alternate pointer to the same value pointed to by `ptr`. This can be dangerous if used incorrectly, as now freeing one pointer and the memory it indicates does not guarantee there are no further references to the memory and can cause use-after-free errors.

Dangling pointers can also occur when structures that contain pointers are freed from the "outside in", so freeing the memory which contains a pointer does not free the memory that pointer points to.

It is important to free pointers while they are still accessible, and set those pointers to `NULL` afterward to prevent use-after-free issues.


## Valgrind interpretation

Again, it was surprising how comprehensively Claude was able to interpret Valgrind output; whether there were no memory issues or many. It made assumptions about what memory was being used for things like automatically generated buffers (such as `stdio`'s output buffer being assigned 1024 bytes), which were generally fairly sound and evidenced by the code.

It also made note that memory addresses shared by Valgrind are also virtualised to its own synthetic CPU.

When analysing errors, it made distinctions between `definitely lost` (all pointers to memory being removed), `indirectly lost` (pointers to pointers being removed), and `still reachable` (memory that was never freed). 

Valgrind shows output of a program, which is why we can tell that when `valgrind ./heap_example` is run, pointers to things like `alice` (at `0x...480`) and `"Alice"` (at `0x...4d0`) are known. Otherwise Valgrind would only be able to tell that a block was used or written to after a particular sized block. 

## Crash analysis

The AI has correctly identified the issue; the program crashes because of a null pointer dereference. It's possible the prompt was a little underdeveloped -- even though address 0 does not live on the stack or the heap, it is still being accessed from the stack (Claude was correct in that there is no memory being allocated on the heap for the pointer). 

Claude is also correct as to where the issue lies in the code; as `nums[0]` is a pointer to 0, accessing it to try and put data into that address results in the null pointer being dereferenced.

Please see the relevant other markdown files for the AI analysis.


