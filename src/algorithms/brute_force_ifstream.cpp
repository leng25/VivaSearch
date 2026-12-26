#include "brute_force_ifstream.h"

#include <stdexcept>

BruteForceIfstream::BruteForceIfstream(const std::string& vec_path)
    : file(vec_path, std::ios::binary) {
    if (!file) throw std::runtime_error("cannot open " + vec_path);
}

std::vector<Result> BruteForceIfstream::search(const float* query) {
    std::vector<float> doc(DIM);   // the current document, reused every time

    file.clear();    // clear end-of-file from the previous query
    file.seekg(0);   // back to document 0

    TopK top(NUM_RESULTS);
    for (size_t i = 0; file.read(reinterpret_cast<char*>(doc.data()), DIM * sizeof(float)); ++i) {
        top.add(dot_product(query, doc.data(), DIM), i);
    }
    return top.take();
}
