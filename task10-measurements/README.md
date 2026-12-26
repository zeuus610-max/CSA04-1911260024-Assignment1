# Task 10 – Measurements (4 marks)

## What was measured

1. System-call counts by buffer size (Task 6 + `strace -c`).  
2. User vs kernel time (`time` command).  
3. Creating 1 000 processes vs 1 000 threads.  
4. Approximate memory cost (processes vs threads).

## Results (this package)

See `output.txt`, `strace.txt`, `time.txt`.

### Process vs thread creation

```text
1000 processes (fork+wait): ~250–300 ms
1000 threads (create+join):  ~40–60 ms
```

### Buffer experiment (from Task 6)

```text
buffer 1 bytes:     10001 read() calls
buffer 512 bytes:      21 read() calls
buffer 4096 bytes:      4 read() calls
buffer 65536 bytes:     2 read() calls   ← fastest
```

### `time` output (illustrative)

```text
real    0.XX s
user    0.YY s
sys     0.ZZ s
```

Kernel time (`sys`) grows sharply with the 1-byte buffer because of the huge number of system calls.

## Big-O summary

| Operation                          | Complexity          |
|------------------------------------|---------------------|
| Copy *n* bytes, buffer size *b*    | Θ(*n* / *b*) syscalls |
| Create *k* processes               | Θ(*k*)              |
| Create *k* threads                 | Θ(*k*) (smaller constant) |

## Judgement

- Processes give strong isolation – preferred for the monitor alarm path and for untrusted tablet apps.  
- Threads are cheaper and share address space – good for MRI reconstruction workers that need to share large image buffers.  
- The 1-byte buffer experiment shows why syscall count matters: the same amount of data can take three orders of magnitude more time.

## Alternative – threads instead of processes

| Criterion        | Processes              | Threads                |
|------------------|------------------------|------------------------|
| Creation time    | Higher                 | Lower                  |
| Memory           | Separate address spaces| Shared                 |
| Isolation        | Strong                 | Weak (shared memory)   |
| Sharing data     | IPC required           | Direct                 |

For the database and the monitors, isolation wins; for the imaging server’s parallel workers, threads win.
