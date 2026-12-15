#include <cstdio>
#include <cstring>
#include <string>


int main(int argc, char** argv) {
    std::string algo_name;

    for(int i=1; i<argc; i++){
        if(std::strcmp(argv[i], "--algo") == 0){
            if(i + 1 >=argc){
                std::fprintf(stderr, "error: --algo requires a value\n");
                return 1;
            }
            algo_name = argv[++i];
        }
    }

    if(!algo_name.empty()){
        std::printf("%s\n", algo_name.c_str());
    }

    return 0;
}
