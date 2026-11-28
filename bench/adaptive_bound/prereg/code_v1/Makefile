CXX=g++
FLAGS=-O2 -std=c++20
all: run_gate time_gate
run_gate: harness/run_gate.cpp harness/gen.hpp bench/metered/GeblomiSort.hpp
	$(CXX) $(FLAGS) -o $@ harness/run_gate.cpp
time_gate: harness/time_gate.cpp harness/gen.hpp
	$(CXX) $(FLAGS) -o $@ harness/time_gate.cpp
