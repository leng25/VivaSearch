#include "alternatives/alternatives.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using Clock = std::chrono::steady_clock;

static double ms_since(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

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

    // empties the heap and prints the results, best first
    void print() {
        // they come out worst first, so flip them
        std::vector<Result> results;
        while (!heap.empty()) {
            results.push_back(heap.top());
            heap.pop();
        }
        std::reverse(results.begin(), results.end());

        for (const auto& r : results) {
            std::cout << "doc " << r.second << ", score = " << r.first << "\n";
        }
    }
};

float dot_product(const float* a, const float* b, size_t dim){
    float sum=0;
    for(size_t i =0; i< dim; ++i){
        sum += a[i] * b[i];
    }
    return sum;
}

namespace brute_force_ifstream {
    constexpr size_t DIM = 1024;

    bool search(const std::string& vec_path, int topk, Timings& timings) {
        auto load_start = Clock::now();

        // open the file in binary mode
        std::ifstream file(vec_path, std::ios::binary);
        if (!file) {
            std::cerr << "error: cannot open " << vec_path << "\n";
            return false;
        }

        std::vector<std::vector<float>> documents;
        std::vector<float> doc(DIM);   // memory for one document: DIM floats

        while (file.read(reinterpret_cast<char*>(doc.data()), DIM * sizeof(float))) {
            documents.push_back(doc);  
        }

        timings.load_ms = ms_since(load_start);
        std::cout << "loaded " << documents.size() << " documents\n";

        auto search_start = Clock::now();

        // the first document is the query
        const float* query = documents[0].data();

        // document 0 is the query, so start at 1
        TopK top(topk);
        for (size_t i = 1; i < documents.size(); ++i) {
            top.add(dot_product(query, documents[i].data(), DIM), i);
        }
        timings.search_ms = ms_since(search_start);
        top.print();
        return true;
    }
}

namespace brute_force_mmap {
    constexpr size_t DIM = 1024;

    bool search(const std::string& vec_path, int topk, Timings& timings) {
        auto load_start = Clock::now();

        // open the file: fd is just a number identifying it
        int fd = open(vec_path.c_str(), O_RDONLY);
        if (fd == -1) {
            std::perror("error: open");
            return false;
        }

        // ask the OS for the file size
        struct stat st;
        if (fstat(fd, &st) == -1) {
            std::perror("error: fstat");
            close(fd);
            return false;
        }
        size_t bytes = st.st_size;
        size_t n_docs = bytes / (DIM * sizeof(float));

        // make the file appear in memory; nothing is read yet
        void* ptr = mmap(nullptr, bytes, PROT_READ, MAP_PRIVATE, fd, 0);
        if (ptr == MAP_FAILED) {
            std::perror("error: mmap");
            close(fd);
            return false;
        }
        close(fd);   // the mapping stays valid without it

        // treat those bytes as floats
        const float* data = static_cast<const float*>(ptr);

        timings.load_ms = ms_since(load_start);
        std::cout << "mapped " << n_docs << " documents\n";

        auto search_start = Clock::now();

        // the first document is the query
        const float* query = data;

        // document 0 is the query, so start at 1
        TopK top(topk);
        for (size_t i = 1; i < n_docs; ++i) {
            top.add(dot_product(query, data + i * DIM, DIM), i);
        }
        timings.search_ms = ms_since(search_start);
        top.print();

        // release the mapping; data must not be used after this
        munmap(ptr, bytes);
        return true;
    }
}
