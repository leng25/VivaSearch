#include "alternatives/alternatives.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>

float dot_product(const float* a, const float* b, size_t dim){
    float sum=0;
    for(size_t i =0; i< dim; ++i){
        sum += a[i] * b[i];
    }
    return sum;
}

namespace brute_force_ifstream {
    constexpr size_t DIM = 1024;

    void search(const std::string& vec_path, int topk) {
        // open the file in binary mode
        std::ifstream file(vec_path, std::ios::binary);
        if (!file) {
            std::cerr << "error: cannot open " << vec_path << "\n";
            return;
        }

        std::vector<std::vector<float>> documents;
        std::vector<float> doc(DIM);   // memory for one document: DIM floats

        while (file.read(reinterpret_cast<char*>(doc.data()), DIM * sizeof(float))) {
            documents.push_back(doc);  
        }

        std::cout << "loaded " << documents.size() << " documents\n";

        // the first document is the query
        const float* query = documents[0].data();

        // start with document 1 as the best, then look for a higher score
        const float* closest = documents[1].data();
        size_t closest_id = 1;
        float best_score = dot_product(query, closest, DIM);

        for (size_t i = 2; i < documents.size(); ++i) {
            float score = dot_product(query, documents[i].data(), DIM);
            if (score > best_score) {
                best_score = score;
                closest = documents[i].data();
                closest_id = i;
            }
        }

        std::cout << "closest document: " << closest_id << ", score = " << best_score << "\n";
        std::cout << "first 10 floats:\n";
        for (size_t j = 0; j < 10; ++j) {
            std::cout << closest[j] << " ";
        }
        std::cout << "\n";
    }
}

namespace brute_force_mmap {
    constexpr size_t DIM = 1024;

    void search(const std::string& vec_path, int topk) {
        // open the file: fd is just a number identifying it
        int fd = open(vec_path.c_str(), O_RDONLY);
        if (fd == -1) {
            std::perror("error: open");
            return;
        }

        // ask the OS for the file size
        struct stat st;
        if (fstat(fd, &st) == -1) {
            std::perror("error: fstat");
            close(fd);
            return;
        }
        size_t bytes = st.st_size;
        size_t n_docs = bytes / (DIM * sizeof(float));

        // make the file appear in memory; nothing is read yet
        void* ptr = mmap(nullptr, bytes, PROT_READ, MAP_PRIVATE, fd, 0);
        if (ptr == MAP_FAILED) {
            std::perror("error: mmap");
            close(fd);
            return;
        }
        close(fd);   // the mapping stays valid without it

        // treat those bytes as floats
        const float* data = static_cast<const float*>(ptr);

        std::cout << "mapped " << n_docs << " documents\n";

        // the first document is the query
        const float* query = data;

        // start with document 1 as the best, then look for a higher score
        const float* closest = data + DIM;
        size_t closest_id = 1;
        float best_score = dot_product(query, closest, DIM);

        for (size_t i = 2; i < n_docs; ++i) {
            const float* d = data + i * DIM;
            float score = dot_product(query, d, DIM);
            if (score > best_score) {
                best_score = score;
                closest = d;
                closest_id = i;
            }
        }

        std::cout << "closest document: " << closest_id << ", score = " << best_score << "\n";
        std::cout << "first 10 floats:\n";
        for (size_t j = 0; j < 10; ++j) {
            std::cout << closest[j] << " ";
        }
        std::cout << "\n";

        // release the mapping; data must not be used after this
        munmap(ptr, bytes);
    }
}
