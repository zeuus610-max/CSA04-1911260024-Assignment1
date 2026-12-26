# Task 3 – Kernel Structures (4 marks)

## Evaluation of structures

| Structure     | Reliability                  | Performance                  | Updating / Maintenance      |
|---------------|------------------------------|------------------------------|-----------------------------|
| Monolithic    | Lower (one bug can crash all)| Highest (direct calls)       | Hard (rebuild whole kernel) |
| Layered       | Better isolation by layer    | Good (but layer crossings)   | Moderate                    |
| Microkernel   | Highest (servers in user space) | Lower (IPC overhead)       | Excellent (restart servers) |
| Modular       | Good (loadable modules)      | High (near monolithic)       | Good (load/unload modules)  |
| Hybrid        | Balanced                     | High                         | Good                        |

## Suitability

- **Bedside monitors**: Microkernel or small modular real-time kernel (QNX, FreeRTOS). A faulty driver must not take down the alarm path.
- **Patient database**: Modular or hybrid (Linux). Needs high performance and the ability to load drivers without reboot when possible.

## How common OS are structured

- **Linux**: Modular monolithic (loadable kernel modules).
- **Windows**: Hybrid (microkernel-like executive + monolithic subsystems).
- **Android**: Linux kernel (modular) + user-space runtime.
- **FreeRTOS**: Small monolithic / cooperative or preemptive real-time kernel.
- **QNX**: True microkernel (message-passing).

## Alternative – monolithic instead of microkernel on monitors

- Request time: lower (no IPC).
- Kernel memory: smaller image possible.
- Faulty driver: can crash the entire system, including the alarm path → unacceptable for patient safety.

Therefore microkernel (or carefully partitioned modular RTOS) is preferred for monitors.
