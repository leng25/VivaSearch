#include <cstdio>
#include <cstring>
#include "alternatives/alternatives.h"


int main(int argc, char** argv) {

    for(int i=1; i<argc; i++){
        if(std::strcmp(argv[i], "--algo") == 0){
            if(i + 1 >=argc){
                std::fprintf(stderr, "error: --algo requires a value\n");
                return 1;
            }
            if(std::strcmp(argv[++i], "bruteforce") == 0){
                brute_force::search("TEST");
            }
        }
    }

    return 0;
}
