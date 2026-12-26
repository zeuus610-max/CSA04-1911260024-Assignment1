# Task 7 – Processes: fork, exec, wait (4 marks)

## Core calls

- **fork()** – creates a near-identical child; returns 0 in child, PID in parent.  
- **exec** family – replaces the current process image with a new program.  
- **wait / waitpid** – parent blocks until a child terminates and obtains its exit status.  
- **exit / _exit** – terminates the process; `_exit` skips stdio cleanup.

## How a shell obtains the exit status

```c
waitpid(pid, &status, 0);
if (WIFEXITED(status))
    code = WEXITSTATUS(status);
```

## Zombies and orphans

- **Zombie**: child has exited but parent has not yet waited → entry remains in the process table.  
- **Orphan**: parent exits first; child is re-parented to init (or a sub-reaper) which will wait for it.

## Why fork + exec

The combination lets the shell create a new address space (fork), load an arbitrary program (exec), and keep the shell itself running so it can collect the status (wait).

## Program output (normal version)

See `output.txt`:

```text
shell: running job 1
42
job 1 exit status 0
shell: running job 2
job 2 exit status 3
```

## The doubled-line experiment

Source: `src/minishell_double.c`  
Captured output (redirected to file): see `double_print.txt`

```text
shell: running job 1
42
job 1 exit status 0
shell: running job 2
shell: running job 2
job 2 exit status 3
```

### Why the line appears twice

1. `printf` without a following newline (or fflush) leaves data in the user-space stdio buffer.  
2. `fork` copies the whole address space, including that buffer.  
3. Both parent and child later flush the same buffered text.  
4. `exit` runs the stdio cleanup handlers; `_exit` does not. Using `exit` in the child therefore also flushes the inherited buffer.

## Process diagram

```
Parent (shell)
  |
  | fork
  +----> Child1  --execlp("echo")-->  prints 42, exits 0
  | waitpid
  |
  | fork
  +----> Child2  --_exit(3)-->  exits 3
  | waitpid
  v
```

## Big-O note

Creating *k* processes with `fork` + `wait` is Θ(*k*) process-creation cost.  
`posix_spawn` can reduce the constant factors on some systems; threads reduce both time and memory but lose isolation.

## Alternative – posix_spawn or threads

- `posix_spawn` can be faster (avoids full address-space copy on some systems).  
- Threads share the address space → cheaper creation, but no isolation; a crash in one thread can take the whole process down. For a shell that must survive a failing command, processes are safer.
