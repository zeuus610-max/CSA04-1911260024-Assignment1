# Smart Hospital Operating-System Design

**Evaluate and Justify the Operating-System Design of a Smart Hospital (50 marks)**

| Field              | Value                          |
|--------------------|--------------------------------|
| Student Name       | Tharun                         |
| Register Number    | 1911260024                     |
| Course / Subject   | Operating Systems              |
| Linux Distribution | Ubuntu 24.04 LTS (kernel 6.12) |
| Compiler           | gcc 13.3.0                     |
| Compile command    | `gcc -o <prog> <file>.c` (add `-lpthread` for Task 10) |
| Date               | December 2026                  |

## How to rebuild

```bash
chmod +x run_all.sh
./run_all.sh
```

On a normal Linux lab machine the script compiles every C program, runs it, and captures fresh output + strace.

## Package layout

One folder per task. Each folder contains:

- `README.md` – full written answer
- `src/` – C source (where required)
- `output.txt` – program output
- `screenshot.txt` – terminal capture of the key result
- Extra evidence files (`strace.txt`, `time.txt`, `double_print.txt`, etc.)

## Quick verification of coding tasks

```text
# Task 6
buffer 1 bytes: 10001 read() calls
buffer 512 bytes: 21 read() calls
buffer 4096 bytes: 4 read() calls

# Task 7
shell: running job 1
42
job 1 exit status 0
shell: running job 2
job 2 exit status 3
```

## Design summary (Task 11)

Do **not** put one general-purpose OS on every machine.

- Monitors → hard real-time (QNX / FreeRTOS)
- Tablets → mobile OS
- Database → two-node Linux cluster
- MRI → SMP Linux with DMA
- Three hospitals → distributed copies of the above
