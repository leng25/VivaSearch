#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "algorithms/brute_force_ifstream.h"
#include "algorithms/brute_force_mmap.h"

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

// runs all the queries, one after another
// times one algorithm from opening the file to releasing it, then prints the results
template <typename Algo>
static void run(const char* vec_path, const std::vector<float>& queries, int nquery) {
    std::vector<std::vector<Result>> results(nquery);   // one top k per query
    double load_ms = 0;
    double search_ms = 0;

    auto start = Clock::now();
    {
        Algo algo(vec_path);
        load_ms = ms_since(start);

        auto search_start = Clock::now();
        for (int q = 0; q < nquery; ++q) {
            results[q] = algo.search(queries.data() + q * DIM);
        }
        search_ms = ms_since(search_start);
    }   // algo is destroyed here, so the total includes releasing the file
    double total_ms = ms_since(start);

    // only the first query, to check that it works
    for (const auto& r : results[0]) {
        std::printf("doc %zu, score = %g\n", r.second, r.first);
    }

    // read by scripts/benchmark.sh: load, search, total in ms (all queries together)
    std::printf("RESULT %.3f %.3f %.3f\n", load_ms, search_ms, total_ms);
}

int main(int argc, char** argv) {
    const char* vec_path = "data/cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec";
    const char* query_path = "data/cohere-v3-wikipedia-en-scattered-1024d.queries.first200K.vec";
    const int nquery = 100;   // uses the first nquery vectors of the query file

    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--algo") == 0) {
            if (i + 1 >= argc) {
                std::fprintf(stderr, "error: --algo requires a value\n");
                return 1;
            }
            const char* algo = argv[++i];

            try {
                // loaded before the timer starts, and the same for every algorithm
                std::vector<float> queries = load_queries(query_path, nquery);

                if (std::strcmp(algo, "bruteforce_ifstream") == 0) {
                    run<BruteForceIfstream>(vec_path, queries, nquery);
                } else if (std::strcmp(algo, "bruteforce_mmap") == 0) {
                    run<BruteForceMmap>(vec_path, queries, nquery);
                } else {
                    std::fprintf(stderr, "error: unknown algorithm '%s'\n", algo);
                    return 1;
                }
            } catch (const std::exception& e) {
                std::fprintf(stderr, "error: %s\n", e.what());
                return 1;
            }
        }
    }

    return 0;
}
