CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

search_engine: main.cpp
	$(CXX) $(CXXFLAGS) -o search_engine main.cpp

test: search_engine
	bash test_search.sh

clean:
	rm -f search_engine

.PHONY: test clean
