# CacheSim — LRU Cache Simulator (C)

## Overview

CacheSim is a lightweight cache simulator written in C that models a set-associative CPU data cache using the Least Recently Used (LRU) replacement policy. It reads Valgrind-style memory access traces, simulates cache behavior for each access, and reports totals for hits, misses, and evictions.

---

## Key Features

- Fully configurable cache at runtime using command-line flags:
  - `-b` : block offset bits (byte offset within a cache block)
  - `-s` : set index bits (number of sets = `2^s`)
  - `-E` : lines per set (associativity)
- LRU eviction policy: when a set is full and a miss occurs, the least recently used line is replaced.
- Efficient trace processing: reads the trace file line-by-line, so it scales without loading the full trace into memory.
- Trace operations:
  - `L` = Load
  - `S` = Store
  - `M` = Modify (treated as two accesses: load + store)
  - `I` = Instruction fetch (typically ignored for data-cache statistics)

---

## Repository Layout

```text
.
├── cache.c
├── cache.h
├── cachesim
├── cachesim.c
├── cachesim.h
├── cachesim.dSYM/            # macOS debug symbols (safe to ignore)
├── Makefile
├── README.md
└── traces/
    ├── trace01.dat
    ├── trace02.dat
    ├── trace03.dat
    ├── trace04.dat
    └── output/
        ├── trace01out.txt
        └── trace02out.txt
````

---

## Build Instructions

Make sure you are in the Cache folder (the directory containing the `Makefile`), then run:

```bash
make
```

To clean and rebuild:

```bash
make clean && make
```

---

## Running CacheSim

### Show usage / available arguments

```bash
./cachesim -h
```

### Quick start example

```bash
./cachesim -s 1 -E 1 -b 1 -t traces/trace01.dat
```

### Verbose mode (prints per-access outcomes)

```bash
./cachesim -v -s 4 -E 2 -b 4 -t traces/trace02.dat
```

---

## Command-Line Options

* `-s <num>` : number of set index bits
* `-E <num>` : lines per set (associativity)
* `-b <num>` : number of block offset bits
* `-t <file>`: path to the trace file
* `-v`       : verbose output (optional)
* `-h`       : help / usage

---

## Output

CacheSim prints final totals for hits, misses, and evictions.

With `-v` enabled, CacheSim prints each trace access and whether it produced a hit, miss, or eviction. For `M` operations, you will see two outcomes because modify represents two cache accesses.

---

## How the Simulation Works

### Address Breakdown

Each memory address is split into block offset (b bits), set index (s bits), and tag (remaining high bits). The simulator uses the set index to select a set and the tag to check whether the requested data is already cached.

### Access Rules

1. Hit if a valid line in the target set has a matching tag (LRU metadata is updated).
2. Otherwise miss:

   * If an empty line exists, it is filled.
   * Otherwise an eviction occurs and the LRU line is replaced.

---

## Source Code Guide

* `cachesim.c`: main entry point and simulation loop (parses flags, reads trace lines, updates stats, prints summary)
* `cachesim.h`: cache structures and simulator interfaces
* `cache.c`: trace parsing and CLI/help utilities
* `cache.h`: shared types (operations, memory access structures, prototypes)
* `Makefile`: build automation and clean target

---

## Traces and Reference Outputs

* `traces/` contains sample trace inputs (`trace01.dat` through `trace04.dat`)
* `traces/output/` contains example outputs (`trace01out.txt`, `trace02out.txt`) for quick validation and regression checks

---

## What This Demonstrates

* Systems-level programming in C
* Bit manipulation and address decoding (tag/index/offset)
* Data structure design (sets, lines, metadata)
* Implementing and validating an LRU replacement strategy
* CLI tooling and trace-driven simulation
* Reproducible builds using Make

---
