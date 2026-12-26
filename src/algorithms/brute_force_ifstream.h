#pragma once
#include <cstddef>
#include <fstream>
#include <string>
#include <vector>

#include "common.h"

// reads the documents one by one with std::ifstream
class BruteForceIfstream {
public:
    // opens the file; throws std::runtime_error if it can't
    explicit BruteForceIfstream(const std::string& vec_path);

    // query has DIM floats; returns the NUM_RESULTS best documents, best first
    std::vector<Result> search(const float* query);

    // brute force has no index
    double build_ms() const { return 0; }
    size_t index_bytes() const { return 0; }

private:
    std::ifstream file;   // closes itself
};
