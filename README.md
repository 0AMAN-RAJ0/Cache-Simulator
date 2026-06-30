# Cache Simulator (C++17)

A from-scratch, command-line **cache memory simulator** written in modern C++17.
It models how a CPU cache behaves when given a trace of memory addresses, supporting
two common cache organizations (Direct Mapped, Set Associative) and two common
replacement policies (LRU, FIFO).

This project was built to demonstrate practical understanding of **computer
architecture / memory hierarchy concepts** through working, testable code —
not just theory.

---

## Features

- **Cache types**
  - Direct Mapped Cache
  - N-way Set Associative Cache
- **Replacement policies**
  - LRU (Least Recently Used)
  - FIFO (First In, First Out)
- **Fully configurable** via command-line arguments:
  - Cache size (bytes)
  - Block size (bytes)
  - Associativity (ways per set)
  - Replacement policy
- **Input**: a plain-text memory trace file of hexadecimal addresses
- **Output**: total accesses, hits, misses, hit rate, miss rate
- Clean, modular, object-oriented design (no external libraries)
- Defensive error handling for bad configs, bad trace files, and bad input lines

---

## Project Structure

```
CacheSimulator/
│
├── src/                    # Implementation (.cpp) files
│   ├── CacheBlock.cpp
│   ├── CacheSet.cpp
│   ├── Cache.cpp
│   ├── Simulator.cpp
│   └── main.cpp
│
├── include/                 # Header (.h) files
│   ├── CacheBlock.h
│   ├── CacheSet.h
│   ├── Cache.h
│   └── Simulator.h
│
├── input/                   # Sample memory trace files
│   └── trace1.txt
│
├── output/                  # (Optional) place to save redirected run output
├── screenshots/             # Sample terminal screenshots
├── Makefile
└── README.md
```

---

## Cache Concepts

### Why caches exist
A CPU cache is small, fast memory that sits between the processor and main
memory (RAM). Because RAM is slow relative to the CPU, the cache keeps
**recently/frequently used data** close to the processor to avoid expensive
round trips to RAM. The simulator measures how well a given cache
configuration exploits *temporal* and *spatial* locality in a program's
memory accesses.

### Address breakdown
Every memory address is split into three fields:

```
| ............ Tag ............ | ... Index ... | .. Block Offset .. |
```

- **Block Offset** — selects a byte within a block. Width = `log2(blockSize)`.
- **Index** — selects which *set* the block maps to. Width = `log2(numSets)`.
- **Tag** — the remaining upper bits, used to confirm *which* memory block is
  actually sitting in that set (since many blocks share the same index).

Where:
```
numSets = cacheSize / (blockSize * associativity)
```

### Direct Mapping
`associativity = 1`. Each memory block maps to **exactly one** possible
cache location (one set, one way). Lookup is simple and fast, but two
blocks that map to the same set will constantly evict each other even if
the rest of the cache is empty — this is called a **conflict miss**.

### Set Associative Mapping
`associativity = N` (N > 1). Each memory block can map to **any of N ways**
within its set. This reduces conflict misses compared to direct mapping,
at the cost of needing a replacement policy to decide which way to evict
when all N ways in a set are full. A cache where `numSets == 1` is
"fully associative."

### LRU (Least Recently Used)
On a miss, when a set is full, LRU evicts the block that was **accessed
least recently**. The simulator tracks a `lastUsedTime` timestamp on every
block, updated on both hits and loads, and evicts the block with the
smallest timestamp. LRU generally performs well because real programs
exhibit temporal locality (recently used data tends to be used again soon).

### FIFO (First In, First Out)
On a miss, when a set is full, FIFO evicts the block that was **loaded
into the cache earliest**, regardless of how recently it was actually used.
The simulator tracks a `loadTime` timestamp, set only when a block is first
loaded (not updated on hits), and evicts the block with the smallest
`loadTime`. FIFO is simpler to implement in real hardware but can perform
worse than LRU because it ignores usage recency.

### Worked example — LRU vs. FIFO disagreeing
Consider a 2-way set associative cache with a single set, and this sequence
of block accesses: `0, 1, 0, 2, 1`

| Step | Access | LRU result            | FIFO result            |
|------|--------|------------------------|--------------------------|
| 1    | 0      | miss (load 0)          | miss (load 0)            |
| 2    | 1      | miss (load 1)          | miss (load 1)            |
| 3    | 0      | **hit**                | **hit**                  |
| 4    | 2      | miss, evict 1 (LRU)    | miss, evict 0 (oldest load) |
| 5    | 1      | miss, evict 0          | **hit**                  |

Result: **LRU → 1 hit / 4 misses**, **FIFO → 2 hits / 3 misses**, for the
exact same sequence and cache size. This is reproducible with the included
binary:
```bash
printf "0x00\n0x20\n0x00\n0x40\n0x20\n" > /tmp/demo.txt
./cachesim 64 32 2 LRU  /tmp/demo.txt
./cachesim 64 32 2 FIFO /tmp/demo.txt
```

---

## Design / Classes

| Class         | Responsibility                                                         |
|---------------|--------------------------------------------------------------------------|
| `CacheBlock`  | A single cache line: valid bit, tag, load timestamp, last-used timestamp |
| `CacheSet`    | A group of `associativity` blocks (ways); handles hit/miss + eviction    |
| `Cache`       | The full cache: splits addresses, owns all sets, tracks statistics       |
| `Simulator`   | Reads the trace file, feeds addresses to the `Cache`, prints the report  |

This mirrors real cache hardware hierarchy: `Cache` → contains many
`CacheSet`s → each contains `associativity` many `CacheBlock`s.

---

## Build Instructions

Requires `g++` with C++17 support (g++ 7+).

```bash
# Build
make

# Run with the bundled Makefile target (uses input/trace1.txt)
make run

# Or run manually:
./cachesim <cache_size_bytes> <block_size_bytes> <associativity> <LRU|FIFO> <trace_file>

# Clean build artifacts
make clean
```

You can also compile directly without the Makefile:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o cachesim
```

---

## Sample Input

`input/trace1.txt` (excerpt):
```
0x0000
0x0004
0x0008
0x0020
0x0040
0x0000
0x0060
0x0080
0x00A0
0x0000
...
```
Each line is one hexadecimal memory address. Blank lines and lines starting
with `#` are ignored.

---

## Sample Output

```
$ ./cachesim 1024 32 4 LRU input/trace1.txt

===== Cache Simulation Report =====
Cache Size     : 1024 bytes
Block Size     : 32 bytes
Associativity  : 4-way Set Associative
Number of Sets : 8
Replacement    : LRU
------------------------------------
Total Accesses : 30
Cache Hits     : 12
Cache Misses   : 18
Hit Rate       : 40.00 %
Miss Rate      : 60.00 %
====================================
```

---

## Error Handling

The simulator validates and reports clear errors for:
- Non-power-of-two cache size or block size
- Cache size not evenly divisible by `blockSize * associativity`
- Unrecognized replacement policy strings
- Missing/unreadable trace file
- Malformed lines in the trace file (skipped with a warning, simulation
  continues)

---

## Possible Extensions (not implemented, intentionally kept simple)

- Write-back / write-through and dirty-bit tracking
- Multi-level cache hierarchy (L1/L2/L3)
- Random / LFU replacement policies
- Per-set / per-access trace logging for visualization

These are left out on purpose to keep the codebase small, readable, and
focused on the core mapping + replacement concepts.
