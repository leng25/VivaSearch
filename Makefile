.PHONY: build data benchmark

build:
	mkdir -p build
	g++ -std=c++17 -O2 -g -pthread -fno-omit-frame-pointer src/*.cpp src/algorithms/*.cpp -o build/vivasearch

data:
	./scripts/download_data.sh

benchmark: build
	./scripts/benchmark.sh
