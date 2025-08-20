# Makefile for BigNum Library
# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
TARGET = test_bignum
SOURCES = bignum.cpp test_bignum.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = bignum.h

# Demo program
DEMO_TARGET = demo
DEMO_OBJECTS = bignum.o demo.o

# Benchmark program
BENCHMARK_TARGET = benchmark
BENCHMARK_OBJECTS = bignum.o benchmark.o

# Default target
all: $(TARGET) $(DEMO_TARGET) $(BENCHMARK_TARGET)

# Main executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

# Demo executable
$(DEMO_TARGET): $(DEMO_OBJECTS)
	$(CXX) $(DEMO_OBJECTS) -o $(DEMO_TARGET)

# Benchmark executable
$(BENCHMARK_TARGET): $(BENCHMARK_OBJECTS)
	$(CXX) $(BENCHMARK_OBJECTS) -o $(BENCHMARK_TARGET)

# Object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Library target (static library)
libbignum.a: bignum.o
	ar rcs libbignum.a bignum.o

# Clean target
clean:
	rm -f $(OBJECTS) $(DEMO_OBJECTS) $(BENCHMARK_OBJECTS) $(TARGET) $(DEMO_TARGET) $(BENCHMARK_TARGET) libbignum.a

# Install target (optional)
install: libbignum.a
	sudo cp libbignum.a /usr/local/lib/
	sudo cp bignum.h /usr/local/include/

# Uninstall target
uninstall:
	sudo rm -f /usr/local/lib/libbignum.a
	sudo rm -f /usr/local/include/bignum.h

# Test target
test: $(TARGET)
	./$(TARGET)

# Demo target
run-demo: $(DEMO_TARGET)
	./$(DEMO_TARGET)

# Benchmark target
run-benchmark: $(BENCHMARK_TARGET)
	./$(BENCHMARK_TARGET)

# Debug target
debug: CXXFLAGS += -DDEBUG -g3
debug: $(TARGET)

# Release target
release: CXXFLAGS += -O3 -DNDEBUG
release: clean $(TARGET)

# Help target
help:
	@echo "Available targets:"
	@echo "  all       - Build the test program and demo (default)"
	@echo "  libbignum.a - Build static library"
	@echo "  test      - Build and run tests"
	@echo "  run-demo  - Build and run demonstration"
	@echo "  run-benchmark - Build and run performance benchmark"
	@echo "  debug     - Build with debug symbols"
	@echo "  release   - Build optimized release version"
	@echo "  clean     - Remove object files and executables"
	@echo "  install   - Install library to system"
	@echo "  uninstall - Remove library from system"
	@echo "  help      - Show this help message"

# Phony targets
.PHONY: all clean install uninstall test debug release help 