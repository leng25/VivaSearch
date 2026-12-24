# VivaSearch

Building vector search from scratch to see where the time actually goes, from a brute-force scan all the way to HNSW.

Each version is profiled, added to the [results table](#results), and explained in a post: what was slow, what changed, and what it cost.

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

## Results

Times are **end to end**: the whole program, from start to finish, including getting the data off disk.

- **Cold**: the page cache is cleared first, so the data has to come from disk.
- **Warm**: the file is already in the page cache.

Each number is the average of 5 runs.

| Version | Cold | Warm |
|---|---|---|
| Brute force, `ifstream` | 4.88 s | 3.32 s |
| Brute force, `mmap` | 3.11 s | 1.37 s |
