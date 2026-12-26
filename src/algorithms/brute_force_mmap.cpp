#include "brute_force_mmap.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

BruteForceMmap::BruteForceMmap(const std::string& vec_path) {
    // open the file: fd is just a number identifying it
    int fd = open(vec_path.c_str(), O_RDONLY);
    if (fd == -1) {
        throw std::runtime_error("cannot open " + vec_path + ": " + std::strerror(errno));
    }

    // ask the OS for the file size
    struct stat st;
    if (fstat(fd, &st) == -1) {
        std::string reason = std::strerror(errno);
        close(fd);
        throw std::runtime_error("fstat: " + reason);
    }
    bytes = st.st_size;
    n_docs = bytes / (DIM * sizeof(float));

    // make the file appear in memory; nothing is read yet
    void* ptr = mmap(nullptr, bytes, PROT_READ, MAP_PRIVATE, fd, 0);
    if (ptr == MAP_FAILED) {
        std::string reason = std::strerror(errno);
        close(fd);
        throw std::runtime_error("mmap: " + reason);
    }
    close(fd);   // the mapping stays valid without it

    // treat those bytes as floats
    data = static_cast<const float*>(ptr);
}

BruteForceMmap::~BruteForceMmap() {
    munmap(const_cast<float*>(data), bytes);
}

std::vector<Result> BruteForceMmap::search(int topk) {
    // the first document is the query
    const float* query = data;

    // document 0 is the query, so start at 1
    TopK top(topk);
    for (size_t i = 1; i < n_docs; ++i) {
        top.add(dot_product(query, data + i * DIM, DIM), i);
    }
    return top.take();
}
