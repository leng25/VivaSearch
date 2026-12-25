.PHONY: build data benchmark profile

build:
	mkdir -p build
	g++ -std=c++17 -O2 -g -fno-omit-frame-pointer src/main.cpp src/algorithms.cpp -o build/vivasearch

data:
	./scripts/download_data.sh

benchmark: build
	./scripts/benchmark.sh

profile:
	./scripts/profile.sh
