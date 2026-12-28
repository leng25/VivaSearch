#include "brute_force_multithread.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <thread>

BruteForceMultiThread::BruteForceMultiThread(const std::string& vec_path) {
    // 1. LOAD: same as BruteForceMmap
    int fd = open(vec_path.c_str(), O_RDONLY);

    struct stat st;
    if (fstat(fd, &st) == -1) {
        std::string reason = std::strerror(errno);
        close(fd);
        throw std::runtime_error("fstat: " + reason);
    }
    bytes = st.st_size;
    n_docs = bytes / (DIM * sizeof(float));

    void* ptr = mmap(nullptr, bytes, PROT_READ, MAP_PRIVATE, fd, 0);
    if (ptr == MAP_FAILED) {
        std::string reason = std::strerror(errno);
        close(fd);
        throw std::runtime_error("mmap: " + reason);
    }
    close(fd);   // the mapping stays valid without it
    data = static_cast<const float*>(ptr);

    // 2. SPLIT: one block of documents per thread
    size_t docs_per_thread = n_docs / NUM_THREADS;
    for (size_t t = 0; t < NUM_THREADS; ++t) {
        starts.push_back(t * docs_per_thread);
    }
    starts.push_back(n_docs);   // where the last block ends
}

BruteForceMultiThread::~BruteForceMultiThread() {
    munmap(const_cast<float*>(data), bytes);
}

std::vector<Result> BruteForceMultiThread::search(const float* query) {
    // 3. HEAPS: one per thread, so they never share one
    std::vector<TopK> tops(NUM_THREADS, TopK(NUM_RESULTS));

    // 4. THREADS: each one scans its own block
    std::vector<std::thread> threads;
    for (size_t t = 0; t < NUM_THREADS; ++t) {
        threads.emplace_back([&, t] {
            for (size_t i = starts[t]; i < starts[t + 1]; ++i) {
                tops[t].add(dot_product(query, data + i * DIM, DIM), i);
            }
        });
    }

    // 5. JOIN: wait until all of them are done
    for (auto& thread : threads) thread.join();

    // 6. MERGE: add the other heaps into the first one
    for (size_t t = 1; t < NUM_THREADS; ++t) {
        for (const auto& [score, id] : tops[t].take()) {
            tops[0].add(score, id);
        }
    }

    // 7. RETURN: best first
    return tops[0].take();
}
