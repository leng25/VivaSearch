#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

constexpr size_t DIM = 1024;          // floats per vector
constexpr size_t NUM_RESULTS = 100;   // the top k: results per query

using Result = std::pair<float, size_t>;   // (score, document id)

// keeps the best k results seen so far
struct TopK {
    size_t k;
    // the lowest score of the best k is on top
    std::priority_queue<Result, std::vector<Result>, std::greater<Result>> heap;

    explicit TopK(size_t k) : k(k) {}

    void add(float score, size_t id) {
        if (heap.size() < k) {
            heap.push({score, id});                       // not full: add it
        } else if (k > 0 && score > heap.top().first) {   // better than the worst?
            heap.pop();                                   // remove the worst
            heap.push({score, id});                       // add the new one
        }
    }

    // empties the heap and returns the results, best first
    std::vector<Result> take() {
        // they come out worst first, so flip them
        std::vector<Result> results;
        while (!heap.empty()) {
            results.push_back(heap.top());
            heap.pop();
        }
        std::reverse(results.begin(), results.end());
        return results;
    }
};

inline float dot_product(const float* a, const float* b, size_t dim) {
    float sum = 0;
    for (size_t i = 0; i < dim; ++i) {
        sum += a[i] * b[i];
    }
    return sum;
}
