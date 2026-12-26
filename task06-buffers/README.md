# Task 6 – Buffer Size and System-Call Cost (4 marks)

## Why system calls are costlier than ordinary function calls

- Mode switch (user → kernel → user).  
- Argument validation and capability checks.  
- Possible page-faults on user buffers.  
- Scheduler may run; TLB / cache effects.  
- Far more instructions than a simple `call`/`ret`.

## Effect of buffer size

- Larger buffer → fewer `read`/`write` system calls for the same data.  
- C library buffering (`fread`/`fwrite`) adds another layer.  
- Too large a buffer wastes memory; too small multiplies syscall cost.

## Big-O

Copying *n* bytes with buffer size *b*:

- Number of system calls = Θ(*n* / *b*)  
- Total time ≈ Θ(*n* / *b*) × (cost of one syscall) + Θ(*n*) (copying)

When *b* = 1 the syscall term dominates and the program is Θ(*n*) times slower.

## Measurement results (this package)

Source file of exactly 10 000 bytes. See `output.txt` and `time.txt`.

```text
buffer 1 bytes: 10001 read() calls,   407.79 ms
buffer 512 bytes: 21 read() calls,    1.04 ms
buffer 4096 bytes: 4 read() calls,    0.41 ms
buffer 65536 bytes: 2 read() calls,   0.27 ms   ← fastest measured
```

`strace -c` (see `strace.txt`) confirms the three different read counts for the first three sizes.

## Best buffer size found by measurement

On this system a **64 KiB** buffer produced the lowest elapsed time for the 10 KB file (and scales well to multi-megabyte files). A 1-byte buffer was more than 1000× slower.

## Alternative – mmap

- One `mmap` + possible page faults instead of many `read` calls.  
- No explicit copying if the file is processed in place.  
- For very large files the address-space cost and `SIGBUS` handling become considerations.  
- Still useful for the MRI image server when the whole volume fits in RAM.
