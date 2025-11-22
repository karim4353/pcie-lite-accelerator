# Makefile for building the Verilator fallback simulation.
# If Verilator is installed, the Makefile attempts to build the top.sv model.
# If not available, it will compile cpp_tb.cpp as a pure C++ simulation server.
CXX ?= g++
CXXFLAGS ?= -O2 -std=c++17 -Wall

VERILATOR := $(shell command -v verilator 2>/dev/null || echo)

all: run_sim

run_sim:
	@if [ -n "$(VERILATOR)" ]; then \
	  echo "Building Verilator model (this is optional)"; \
	  echo "TODO: Verilator build steps go here - for now fall back to cpp_tb server"; \
	fi
	$(CXX) $(CXXFLAGS) cpp_tb.cpp -o sim_server -lpthread
	@echo "Built sim_server (pure C++ fallback). Run ./sim_server to start the TCP simulation server."

clean:
	rm -f sim_server
