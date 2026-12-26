#pragma once
#include <cstddef>
#include <string>
#include <vector>

#include "common.h"

// maps the file into memory and reads the documents directly from there
class BruteForceMmap {
public:
    // maps the file; throws std::runtime_error if it can't
    explicit BruteForceMmap(const std::string& vec_path);

    // releases the mapping
    ~BruteForceMmap();

    // no copies: two objects would release the same mapping
    BruteForceMmap(const BruteForceMmap&) = delete;
    BruteForceMmap& operator=(const BruteForceMmap&) = delete;

    // query has DIM floats; returns the NUM_RESULTS best documents, best first
    std::vector<Result> search(const float* query);

    // brute force has no index
    double build_ms() const { return 0; }
    size_t index_bytes() const { return 0; }

private:
    const float* data = nullptr;   // all the documents, one after another
    size_t bytes = 0;
    size_t n_docs = 0;
};
