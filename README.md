# VivaSearch

Building vector search from scratch to see where the time actually goes, from a brute-force scan all the way to HNSW.

Each version is profiled, added to the [results table](#results), and explained in a post: what was slow, what changed, and what it cost.

## What is measured

One query against 1 million Wikipedia paragraphs, each stored as a vector of 1024 floats (Cohere v3 embeddings, about 4 GB). Each version finds the 10 vectors most similar to the query, scored by dot product. The query is the first vector in the file.

Times are **end to end**: the full search, including getting the data off disk.

- **Cold**: the page cache is cleared first, so the data has to come from disk.
- **Warm**: the file is already in the page cache.

## Results

| Version | Cold | Warm |
|---|---|---|
| Brute force, `ifstream` | 3.81 s | 2.88 s |
| Brute force, `mmap` | 3.68 s | 2.04 s |

Each number is the average of 5 runs, measured on a ThinkPad T14 (i5-10210U, 16 GB RAM, [full specs](#hardware)).

So far, `mmap` is about 30% faster than `ifstream` when warm, but almost the same when cold.

## How to run

Download the data (about 5.3 GB, only needed once):

```bash
./download_data.sh
```

Build:

```bash
make bench
```

Run one version:

```bash
./build/bench --algo bruteforce_mmap
```

Available versions: `bruteforce_ifstream`, `bruteforce_mmap`.

## Benchmark: how fast is each version?

```bash
make benchmark
```

Runs every version 5 times cold and 5 times warm, and prints a table with the average times. The numbers in [Results](#results) come from here.

For a quick check with a single run of each: `RUNS=1 make benchmark`.

## Profile: why is it fast or slow?

```bash
make profile
```

Runs every version cold and warm under `perf` and `strace`, and saves the output in `profiles/<version>/cold/` and `profiles/<version>/warm/`:

| File | What it has |
|---|---|
| `stat.txt` | `perf stat`: elapsed and CPU time, page faults, instructions, context switches |
| `perf.data` | `perf record -g`: the raw recording, open it with `perf report -i <file>` |
| `report.txt` | the same recording as text: which functions use the most CPU |
| `strace.txt` | how many times each system call was made |

Each run replaces the previous results. Needs Linux with `perf` and `strace` installed.

## Hardware

Everything in this repo is run on one laptop, so read all numbers with these specs in mind.

| | |
|---|---|
| **Laptop** | Lenovo ThinkPad T14 Gen 1 |
| **CPU** | Intel Core i5-10210U, 4 cores / 8 threads, 1.6 GHz base, 4.2 GHz max |
| **Cache** | L1d 32 KB per core, L2 256 KB per core, L3 6 MB shared |
| **SIMD** | AVX2, FMA (no AVX-512) |
| **RAM** | 16 GB |
| **Disk** | Samsung 512 GB NVMe SSD, ext4 |
| **OS** | Ubuntu 24.04.3 LTS, Linux 7.0 |
| **Compiler** | g++ 13.3.0, `-O2` |
