# Task 5 – System Calls (4 marks)

## Categories of system calls

1. **Process control** – fork, exec, exit, wait, kill  
2. **File management** – open, read, write, close, lseek, unlink  
3. **Device management** – ioctl, read/write on devices  
4. **Information maintenance** – getpid, time, sysinfo  
5. **Communication** – pipe, socket, shmget, msgget  
6. **Protection** – chmod, chown, setuid  

## read() step by step (Linux)

1. User program calls `read(fd, buf, count)`.  
2. glibc places arguments in registers (x86-64 ABI).  
3. Library executes the `syscall` instruction.  
4. CPU switches to kernel mode; syscall number selects the handler.  
5. Kernel validates the file descriptor and the user buffer.  
6. Kernel copies data from page cache / device into the user buffer.  
7. Kernel returns the byte count (or error) in a register.  
8. Library returns that value to the caller.

## Parameter passing (x86-64 Linux)

- Syscall number in RAX  
- Arguments in RDI, RSI, RDX, R10, R8, R9  

## Real strace capture

See `strace.txt` in this folder (produced by `strace -e openat,read,write,close ./sysdemo`).

Key lines from the actual run:

```
openat(AT_FDCWD, "demo.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644) = 3
write(3, "Hello from sysdemo – patient rec"..., 42) = 42
close(3) = 0
openat(AT_FDCWD, "demo.txt", O_RDONLY) = 3
read(3, "Hello from sysdemo – patient rec"..., 127) = 42
close(3) = 0
```

## Alternative – fopen/fread vs open/read

- `fopen`/`fread` use a user-space buffer (normally 4 KiB or 8 KiB).  
- Number of system calls ≈ n / buffer_size instead of n / requested_size.  
- Extra memory for the FILE structure and its buffer.  
- Raw system calls give precise control (needed for the buffer-size experiment in Task 6).

## Big-O note

A single `read` of *n* bytes is O(1) system calls (plus the cost of copying *n* bytes).  
Using 1-byte reads turns the same work into O(*n*) system calls.
