# riscv-os

A bare-metal 64-bit RISC-V (`rv64`) operating system built from scratch to run on **QEMU** and **Orange Pi RV2**, designed to study CPU scheduling policies under different workloads.

## Goal

Build a minimal bare-metal RISC-V kernel and evaluate **FCFS**, **Round Robin**, and **Fixed Priority** scheduling using turnaround time, waiting time, response time, throughput, and context-switch overhead.

## Current Files

* `start.S` — Boot entry, stack initialization, and jump to S-mode C kernel
* `enter_umode.S` — S-mode to U-mode transition (`sret`)
* `main.c` — Kernel entry and initial test execution
* `proc.h` / `proc.c` — Process table (`8` slots, 4 KB stacks), `trapframe` definition, and `process_create`
* `uart.c` — Serial console I/O and hex debug output
* `link.ld` — Linker memory layout and stack symbols
* `Makefile` — Build and QEMU run targets
* `send_xmodem.py` — Serial XMODEM upload script for Orange Pi RV2

## Current Progress

* Boots in QEMU and on Orange Pi RV2 hardware
* Working UART serial output and hex debug helpers
* S-mode to U-mode transition via `enter_umode`
* Process table and per-process stack setup (`process_create` in progress)

## Next Steps

1. Complete `process_create` and launch multiple tasks
2. Trap handler (`stvec`) with full `trapframe` save/restore
3. Timer interrupts, preemption, and schedulers (FCFS, Round Robin, Fixed Priority)
4. Workload benchmarks on QEMU and Orange Pi RV2

## Build & Run

```bash
make
make run
```
