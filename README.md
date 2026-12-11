# MOS Phase 3: Demand Paging with LRU Replacement

A C simulator for a multiprogramming OS's memory manager. It reads jobs from a
text file and runs them with demand paging and LRU page replacement.

## Memory configuration
- Frame size: 5 bytes; main memory: 20 frames; secondary memory: 100 slots
- Virtual pages: 30; the page table lives in main memory frames 0-5
- Data frames: 6-19 (frames 0-5 are never evicted)

## Build and run
    make
    ./paging input/job_2.txt     # output goes to output/job_output.txt

## Job file format
    $AMJ<id><TTL><TLL>   start of job
    GD10PD10H            program, 4 characters per instruction
    $DTA
    Hello World          data lines, consumed by GD
    $END                 run the job

## Instructions
GD (get data), PD (print data), LR (load register), SR (store register),
CR (compare register, sets toggle), BT (branch if toggle), H (halt)

## Layout
    include/   headers (memory, address, lru, executor, stats)
    src/       main.c, memory.c, address.c, lru.c, executor.c, stats.c
    input/     sample job files
    output/    results; job_output.txt is overwritten on each run

## Statistics (printed per job)
Instructions executed, page faults, page hits, LRU evictions, TTL/TLL violations.