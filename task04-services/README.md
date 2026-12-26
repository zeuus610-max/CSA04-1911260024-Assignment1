# Task 4 – OS Services (4 marks)

## Full service list

| Service              | Description |
|----------------------|-------------|
| User interface       | CLI / GUI / touch |
| Program execution    | Load, run, terminate |
| I/O operations       | Device drivers, buffering |
| File-system          | Create, read, write, delete |
| Communications       | Pipes, sockets, RPC |
| Error detection      | Hardware & software faults |
| Resource allocation  | CPU, memory, devices |
| Accounting           | Usage tracking |
| Protection           | Access control, isolation |
| Security             | Authentication, encryption |

## What the monitor can drop

- Rich GUI / window system
- Full multi-user accounting
- Complex file system (simple flash storage sufficient)
- Network file sharing

Essential for monitors: program execution, I/O (sensors/actuators), error detection, protection (no untrusted code), real-time scheduling.

## Essential for the database server

All of the above, especially:

- File-system & I/O (reliable storage)
- Communications (client connections)
- Protection & security (patient records)
- Resource allocation & accounting
- Error detection & recovery

## Protecting patient records

- Access-control lists / capabilities
- Encryption at rest and in transit
- Audit logging
- Principle of least privilege
- Isolation of database processes

## Alternative – full desktop OS on tablets

| Aspect     | Impact of full desktop OS |
|------------|---------------------------|
| Memory     | Higher footprint → fewer apps or more RAM needed |
| Storage    | Larger system image |
| Start-up   | Longer boot times |
| Battery    | Worse – background services, less aggressive sleep |

A mobile OS is better matched to tablet constraints.
