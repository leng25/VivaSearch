#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "algorithms/brute_force_ifstream.h"
#include "algorithms/brute_force_mmap.h"
#include "algorithms/brute_force_multithread.h"

using Clock = std::chrono::steady_clock;

static double ms_since(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

// reads the first nquery vectors of the file into memory
static std::vector<float> load_queries(const std::string& path, int nquery) {
    std::vector<float> queries(nquery * DIM);
    std::ifstream file(path, std::ios::binary);
    if (!file.read(reinterpret_cast<char*>(queries.data()), queries.size() * sizeof(float))) {
        throw std::runtime_error("cannot read " + std::to_string(nquery) + " queries from " + path);
    }
    return queries;
}

// runs all the queries one after another, printing how long each one takes
template <typename Algo>
static void run(const char* vec_path, const std::vector<float>& queries, int nquery) {
    Algo algo(vec_path);
    std::vector<std::vector<Result>> results(nquery);   // one top k per query
    double search_ms = 0;                               // all queries together

    for (int q = 0; q < nquery; ++q) {
        auto start = Clock::now();
        results[q] = algo.search(queries.data() + q * DIM);
        double query_ms = ms_since(start);
        search_ms += query_ms;

        std::fprintf(stderr, "  query %d/%d  %.2f ms\n", q + 1, nquery, query_ms);
    }
    double latency_ms = search_ms / nquery;
    std::fprintf(stderr, "  done: %.2f s total, %.2f ms per query\n\n", search_ms / 1000, latency_ms);

    // TODO: calculate it before adding an algorithm that can miss some
    double recall = 1;

    std::printf("RESULT %.4f %.4f %.3f %.3f\n",
                recall, latency_ms, algo.build_ms(), algo.index_bytes() / 1e6);
}

int main(int argc, char** argv) {
    const char* vec_path = "data/cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec";
    const char* query_path = "data/cohere-v3-wikipedia-en-scattered-1024d.queries.first200K.vec";
    const char* algo = "";
    int nquery = 100;   // used when --queries is not passed

    // flags come in pairs: name, value
    for (int i = 1; i + 1 < argc; i += 2) {
        if (std::strcmp(argv[i], "--algo") == 0) algo = argv[i + 1];
        if (std::strcmp(argv[i], "--queries") == 0) nquery = std::atoi(argv[i + 1]);
    }

    if (nquery < 1) {
        std::fprintf(stderr, "error: --queries must be at least 1\n");
        return 1;
    }

    try {
        // loaded before the timer starts, and the same for every algorithm
        std::vector<float> queries = load_queries(query_path, nquery);

        if (std::strcmp(algo, "bruteforce_ifstream") == 0) {
            run<BruteForceIfstream>(vec_path, queries, nquery);
        } else if (std::strcmp(algo, "bruteforce_mmap") == 0) {
            run<BruteForceMmap>(vec_path, queries, nquery);
        } else if (std::strcmp(algo, "bruteforce_multithread") == 0) {
            run<BruteForceMultiThread>(vec_path, queries, nquery);
        } else {
            std::fprintf(stderr, "error: unknown algorithm '%s'\n", algo);
            return 1;
        }
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }

    return 0;
}
