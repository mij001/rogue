CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -O1

build:
	$(CXX) $(CXXFLAGS) src/*.cpp -o bin/rogue

test:
	sh ./test/run-tests.sh

clean:
	rm -rf bin/* build

.PHONY: build test clean
