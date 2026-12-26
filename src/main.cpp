#include <chrono>
#include <cstdio>
#include <cstring>
#include <exception>
#include <vector>

#include "algorithms/brute_force_ifstream.h"
#include "algorithms/brute_force_mmap.h"

using Clock = std::chrono::steady_clock;

static double ms_since(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

// times one algorithm from opening the file to releasing it, then prints the results
template <typename Algo>
static void run(const char* vec_path, int topk) {
    std::vector<Result> results;
    double load_ms = 0;
    double search_ms = 0;

    auto start = Clock::now();
    {
        Algo algo(vec_path);
        load_ms = ms_since(start);

        auto search_start = Clock::now();
        results = algo.search(topk);
        search_ms = ms_since(search_start);
    }   // algo is destroyed here, so the total includes releasing the file
    double total_ms = ms_since(start);

    for (const auto& r : results) {
        std::printf("doc %zu, score = %g\n", r.second, r.first);
    }

    // read by scripts/benchmark.sh: load, search, total in ms
    std::printf("RESULT %.3f %.3f %.3f\n", load_ms, search_ms, total_ms);
}

int main(int argc, char** argv) {
    const char* vec_path = "data/cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec";
    const int topk = 100;

    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--algo") == 0) {
            if (i + 1 >= argc) {
                std::fprintf(stderr, "error: --algo requires a value\n");
                return 1;
            }
            const char* algo = argv[++i];

            try {
                if (std::strcmp(algo, "bruteforce_ifstream") == 0) {
                    run<BruteForceIfstream>(vec_path, topk);
                } else if (std::strcmp(algo, "bruteforce_mmap") == 0) {
                    run<BruteForceMmap>(vec_path, topk);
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
