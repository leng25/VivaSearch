.PHONY: bench benchmark profile

bench:
	mkdir -p build
	g++ -std=c++17 -O2 -g -fno-omit-frame-pointer -I. bench/bench.cpp alternatives/alternatives.cpp -o build/bench

benchmark: bench
	./benchmark.sh

profile:
	./profile.sh
