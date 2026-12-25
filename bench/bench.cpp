#include <chrono>
#include <cstdio>
#include <cstring>
#include "alternatives/alternatives.h"


int main(int argc, char** argv) {
    const char* vec_path = "data/cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec";
    const int topk = 10;

    for(int i=1; i<argc; i++){
        if(std::strcmp(argv[i], "--algo") == 0){
            if(i + 1 >=argc){
                std::fprintf(stderr, "error: --algo requires a value\n");
                return 1;
            }
            const char* algo = argv[++i];
            Timings timings;
            bool ok = false;

            // total covers the whole call, including freeing memory
            auto start = std::chrono::steady_clock::now();
            if(std::strcmp(algo, "bruteforce_ifstream") == 0){
                ok = brute_force_ifstream::search(vec_path, topk, timings);
            } else if(std::strcmp(algo, "bruteforce_mmap") == 0){
                ok = brute_force_mmap::search(vec_path, topk, timings);
            } else {
                std::fprintf(stderr, "error: unknown algorithm '%s'\n", algo);
                return 1;
            }
            std::chrono::duration<double, std::milli> total = std::chrono::steady_clock::now() - start;

            if(!ok) return 1;

            // read by benchmark.sh: load, search, total in ms
            std::printf("RESULT %.3f %.3f %.3f\n", timings.load_ms, timings.search_ms, total.count());
        }
    }

    return 0;
}
