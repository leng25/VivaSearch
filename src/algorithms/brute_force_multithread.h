#pragma once
#include <cstddef>
#include <string>
#include <vector>

#include "common.h"

constexpr size_t NUM_THREADS = 8;   // 4 cores x 2 threads each

// maps the file like BruteForceMmap, and splits the scan between threads
class BruteForceMultiThread {
public:
    // maps the file; throws std::runtime_error if it can't
    explicit BruteForceMultiThread(const std::string& vec_path);

    // releases the mapping
    ~BruteForceMultiThread();

    // no copies: two objects would release the same mapping
    BruteForceMultiThread(const BruteForceMultiThread&) = delete;
    BruteForceMultiThread& operator=(const BruteForceMultiThread&) = delete;

    // query has DIM floats; returns the NUM_RESULTS best documents, best first
    std::vector<Result> search(const float* query);

    // brute force has no index
    double build_ms() const { return 0; }
    size_t index_bytes() const { return 0; }

private:
    const float* data = nullptr;   // all the documents, one after another
    size_t bytes = 0;
    size_t n_docs = 0;

    // first document of each thread's block, plus n_docs at the end
    std::vector<size_t> starts;
};
