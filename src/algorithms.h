#pragma once
#include <string>

// how long each phase of one run took
struct Timings {
    double load_ms = 0;
    double search_ms = 0;
};

namespace brute_force_ifstream {
    // returns false on error
    bool search(const std::string& vec_path, int topk, Timings& timings);
}

namespace brute_force_mmap {
    // returns false on error
    bool search(const std::string& vec_path, int topk, Timings& timings);
}
