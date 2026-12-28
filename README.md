# VivaSearch

Building vector search from scratch to see where the time actually goes, from a brute-force scan all the way to HNSW.

Each version is profiled, added to the [results table](#results), and explained in a post: what was slow, what changed, and what it cost.

## What is measured

Every version answers the same 100 queries, one after another, against 1 million Wikipedia paragraphs, each stored as a vector of 1024 floats (Cohere v3 embeddings, about 4 GB). For each query it finds the 100 most similar vectors, scored by dot product. The queries are the first 100 vectors of the dataset's query file.

The documents are read into memory (the page cache) before each run, so the results show the speed of searching, not of the disk.

- **Recall**: how many of the true 100 best results were found, from 0 to 1. Brute force checks every document, so it is always 1.
- **Latency**: average time for one query.
- **Build time**: time to build the index. Brute force has none.
- **Index size**: size of the index, not counting the vectors themselves.

## Results

| Version | Recall | Latency | Build time | Index size |
|---|---|---|---|---|
| Brute force, `ifstream` | 1.000 | 1,871 ms | 0 s | 0 MB |
| Brute force, `mmap` | 1.000 | 1,303 ms | 0 s | 0 MB |
| Brute force, `mmap` + 8 threads | 1.000 | 224 ms | 0 s | 0 MB |

## How to run

```bash
make data        # download the dataset (about 5.3 GB, only needed once)
make build       # compile
make benchmark   # time every version
```

To run a single version:

```bash
./build/vivasearch --algo bruteforce_mmap
```

Available versions: `bruteforce_ifstream`, `bruteforce_mmap`, `bruteforce_multithread`.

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
