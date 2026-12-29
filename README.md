# Dynamic Memory Allocation Simulator

A C program that simulates allocating and freeing memory blocks using a linked list. The simulated memory begins at address 1000, matching the classroom exercise model.

## Run
```bash
gcc -std=c11 -Wall -Wextra src/memory_simulator.c -o memory_simulator
./memory_simulator
```

## Operations
- Allocate a block using first-fit free space.
- Free an allocated block by allocation ID.
- Display the memory map.
- Merge adjacent free blocks.

## Model assumptions
This is a simulation only; it does not allocate real RAM at the displayed addresses. The total simulated memory size is 5000 units and allocation metadata is maintained in a linked list.
