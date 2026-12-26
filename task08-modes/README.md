# Task 8 – User / Kernel Mode (4 marks)

## Concepts

- **User mode**: limited privileges; cannot execute privileged instructions or access kernel memory.  
- **Kernel mode**: full privileges; runs the OS.  
- **Mode bit**: hardware flag (CPL on x86) that distinguishes the two.  
- **Privileged instructions**: cli/sti, hlt, lgdt, moving to control registers, etc.  
- **Interrupts**: asynchronous events from devices; CPU switches to kernel mode and runs the handler.  
- **Traps / exceptions**: synchronous (divide-by-zero, page fault, system call).  
- **Timer interrupt**: gives the OS control so it can schedule and prevent a process from monopolising the CPU.  
- **Memory protection**: page tables + privilege bits stop user processes from reading/writing each other or the kernel.

## What if any program could disable interrupts on the monitors?

A faulty or malicious program could execute `cli` and hang the processor. Alarms would never be delivered. This is catastrophic for patient safety. Hardware therefore refuses the instruction in user mode and raises a fault (SIGSEGV / SIGILL).

## Demonstration

```bash
gcc -o cli_test src/cli_test.c
./cli_test
```

Captured output (`output.txt` / `screenshot.txt`):

```text
About to execute cli (clear interrupt flag) in user mode...
Caught signal 11 – privileged instruction refused in user mode
```

(Signal 11 = SIGSEGV on this platform.)

## Alternative – polling instead of interrupts

| Aspect        | Polling                          | Interrupts                     |
|---------------|----------------------------------|--------------------------------|
| Latency       | Bounded by poll interval         | Near-immediate                 |
| CPU time      | Wastes cycles checking           | CPU free until event           |
| Power         | Higher (constant activity)       | Lower (can sleep)              |

For a battery-powered tablet or a monitor that must react in 10 ms, interrupts are essential.
