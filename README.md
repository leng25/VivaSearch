# VivaSearch

A C++ implementation of HNSW search.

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

These numbers cover the **whole run, not just the search computation**. Getting the data off disk is part of the cost, and how a version stores its data affects how fast it can search.

| Version | Build index | Load (cold / warm) | Search (cold / warm) | Total (cold / warm) |
|---|---|---|---|---|
| Brute force, `ifstream` | none | – / – | – / – | – / – |
| Brute force, `mmap` | none | – / – | – / – | – / – |

- **Build index:** one-time work before any search. Brute force has none.
- **Load:** opening the data and getting it ready to search, paid each time the program starts.
- **Search:** answering the query. If you only care about the computation, look at the warm number.
- **Total:** load + search. Build is not included.
- **Cold / warm:** cold means the files (data and any index) must be read from the SSD. Warm means the OS already has them cached in RAM.

## Get Test Data

```bash
./download_data.sh
```
