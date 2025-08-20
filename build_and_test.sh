#!/bin/bash

# BigNum Library Build and Test Script
# This script automates the build and testing process

echo "=========================================="
echo "BigNum Library - Build and Test Script"
echo "=========================================="

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check if make is available
if ! command -v make &> /dev/null; then
    print_error "Make is not installed. Please install build-essential package."
    exit 1
fi

# Check if g++ is available
if ! command -v g++ &> /dev/null; then
    print_error "G++ compiler is not available. Please install build-essential package."
    exit 1
fi

# Check C++17 support
print_status "Checking C++17 compiler support..."
if ! g++ -std=c++17 -x c++ -E - < /dev/null &> /dev/null; then
    print_error "C++17 is not supported by this compiler. Please use GCC 7+ or Clang 5+."
    exit 1
fi
print_success "C++17 support confirmed"

# Clean previous builds
print_status "Cleaning previous build files..."
make clean
if [ $? -eq 0 ]; then
    print_success "Clean completed"
else
    print_warning "Clean had warnings (this is normal)"
fi

# Build the library and programs
print_status "Building BigNum library and programs..."
make
if [ $? -eq 0 ]; then
    print_success "Build completed successfully"
else
    print_error "Build failed"
    exit 1
fi

# Check if executables were created
if [ ! -f "./test_bignum" ]; then
    print_error "Test program was not created"
    exit 1
fi

if [ ! -f "./demo" ]; then
    print_error "Demo program was not created"
    exit 1
fi

print_success "All executables created successfully"

# Run basic functionality test
print_status "Running basic functionality test..."
echo "Testing basic operations..."
./demo | head -20
if [ $? -eq 0 ]; then
    print_success "Basic functionality test passed"
else
    print_error "Basic functionality test failed"
    exit 1
fi

# Ask user if they want to run full tests
echo ""
read -p "Do you want to run the full test suite? (y/n): " -n 1 -r
echo ""
if [[ $REPLY =~ ^[Yy]$ ]]; then
    print_status "Running comprehensive test suite..."
    ./test_bignum
    if [ $? -eq 0 ]; then
        print_success "All tests completed successfully"
    else
        print_error "Some tests failed"
        exit 1
    fi
fi

# Show available make targets
echo ""
print_status "Available make targets:"
echo "  make test      - Run comprehensive tests"
echo "  make run-demo  - Run demonstration program"
echo "  make clean     - Clean build files"
echo "  make help      - Show all available targets"

# Show file sizes
echo ""
print_status "Generated files:"
ls -lh test_bignum demo 2>/dev/null | awk '{print $5 "\t" $9}'

echo ""
print_success "Build and test script completed successfully!"
echo "You can now use the BigNum library for your cryptographic applications." 