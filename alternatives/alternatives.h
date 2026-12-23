#pragma once
#include <string>

namespace brute_force_ifstream {
    void search(const std::string& vec_path, int topk);
}

namespace brute_force_mmap {
    void search(const std::string& vec_path, int topk);
}
