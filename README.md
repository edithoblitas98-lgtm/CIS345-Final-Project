# Page Access Tracking in xv6

Edith Oblitas
CIS 345 – Operating Systems  
Final Project – Fall 2026  
Lehman College

## Project Overview

The purpose of this project is to implement a new system call called pgaccess() in xv6. This system call identifies which memory pages have been accessed and clears their accessed bits after each successful scan.

## Project Objectives

- Implement the pgaccess() system call.
- Track memory page accesses.
- Validate system call arguments.
- Test concentrated and spread-out memory access patterns.
- Understand how operating systems manage memory.

## Main Project Files

| File | Description |
|---|---|
| vm.c | Main implementation of pgaccess(). |
| sysproc.c | Handles the system call arguments. |
| mmu.h | Defines the accessed bit. |
| pgaccesstest.c | Contains the tests and experiments. |
| Makefile | Includes the new test program. |

Additional system call files were also modified.

## Development Environment

- Ubuntu
- VirtualBox
- QEMU
- x86 xv6
- C programming language

## How to Run

Compile and start xv6 using:

```bash
make TOOLPREFIX=i686-linux-gnu- qemu-nox
```

Inside the xv6 shell, run:

```bash
pgaccesstest
```

## Test Results

All required tests produced the expected results.

| Test | Result |
|---|---|
| Access pages 0, 3 and 7 | 0x89 |
| Scan again | 0x0 |
| Access page 3 | 0x8 |
| Access page 31 | 0x80000000 |
| Unaligned base | -1 |
| Page count of 0 | -1 |
| Page count of 33 | -1 |
| Invalid pointer | -1 |
| Failed call | -1 |
| Retry | 0x8 |

## Experiment Results

Both experiments performed 16 writes per interval over 10 intervals.

- Concentrated access: 2 distinct pages per interval.
- Spread-out access: 16 distinct pages per interval.

## Conclusion

This project demonstrates how an operating system can track recently accessed memory pages. This information can help the operating system make decisions about memory management.

## Original Source

This project is based on MIT's xv6-public operating system.

https://github.com/mit-pdos/xv6-public

The original README and license are preserved in this repository.
