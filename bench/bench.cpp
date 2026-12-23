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
            if(std::strcmp(algo, "bruteforce_ifstream") == 0){
                brute_force_ifstream::search(vec_path, topk);
            } else if(std::strcmp(algo, "bruteforce_mmap") == 0){
                brute_force_mmap::search(vec_path, topk);
            }
        }
    }

    return 0;
}
