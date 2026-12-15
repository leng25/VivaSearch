.PHONY: bench

bench:
	mkdir -p build
	g++ -std=c++17 -O2 -I. bench/bench.cpp -o build/bench
