CXX=g++
FLAGS=-O2 -std=c++20
all: run_gate_v2 run_gate_v1 time_v2 time_v1
run_gate_v2: harness/run_gate.cpp harness/gen.hpp bench/metered/GeblomiSort.hpp
	$(CXX) $(FLAGS) -o $@ harness/run_gate.cpp
run_gate_v1: harness/run_gate.cpp harness/gen.hpp ../bench/metered/GeblomiSort.hpp
	$(CXX) $(FLAGS) -DLB_V1 -o $@ harness/run_gate.cpp
time_v2: harness/time_gate.cpp harness/gen.hpp public/geblomi-sort/GeblomiSort.hpp
	$(CXX) $(FLAGS) -o $@ harness/time_gate.cpp
time_v1: harness/time_gate.cpp harness/gen.hpp ../public/geblomi-sort/GeblomiSort.hpp
	$(CXX) $(FLAGS) -DLB_V1 -o $@ harness/time_gate.cpp
