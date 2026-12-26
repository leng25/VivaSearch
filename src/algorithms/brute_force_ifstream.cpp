#include "brute_force_ifstream.h"

#include <stdexcept>

BruteForceIfstream::BruteForceIfstream(const std::string& vec_path)
    : file(vec_path, std::ios::binary) {
    if (!file) throw std::runtime_error("cannot open " + vec_path);
}

std::vector<Result> BruteForceIfstream::search(int topk) {
    std::vector<float> query(DIM);
    std::vector<float> doc(DIM);   // the current document, reused every time

    // the first document is the query
    file.read(reinterpret_cast<char*>(query.data()), DIM * sizeof(float));

    // document 0 is the query, so start at 1
    TopK top(topk);
    for (size_t i = 1; file.read(reinterpret_cast<char*>(doc.data()), DIM * sizeof(float)); ++i) {
        top.add(dot_product(query.data(), doc.data(), DIM), i);
    }
    return top.take();
}
