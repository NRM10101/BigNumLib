#include "bignum.h"
#include <iostream>
#include <chrono>
#include <iomanip>

void printSeparator(const std::string& title) {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << " " << title << std::endl;
    std::cout << std::string(60, '=') << std::endl;
}

void testBasicOperations() {
    printSeparator("BASIC ARITHMETIC OPERATIONS");
    
    // Test constructors
    std::cout << "Testing constructors:" << std::endl;
    BigNum a(12345);
    BigNum b("-67890");
    BigNum c("999999999999999999999999999999");
    
    std::cout << "a = " << a << " (bit length: " << a.bitLength() << ")" << std::endl;
    std::cout << "b = " << b << " (bit length: " << b.bitLength() << ")" << std::endl;
    std::cout << "c = " << c << " (bit length: " << c.bitLength() << ")" << std::endl;
    
    // Test arithmetic operations
    std::cout << "\nArithmetic operations:" << std::endl;
    std::cout << "a + b = " << a + b << std::endl;
    std::cout << "a - b = " << a - b << std::endl;
    std::cout << "a * b = " << a * b << std::endl;
    std::cout << "c / a = " << c / a << std::endl;
    std::cout << "c % a = " << c % a << std::endl;
    
    // Test comparison operators
    std::cout << "\nComparison operations:" << std::endl;
    std::cout << "a < b: " << (a < b ? "true" : "false") << std::endl;
    std::cout << "a > b: " << (a > b ? "true" : "false") << std::endl;
    std::cout << "a == a: " << (a == a ? "true" : "false") << std::endl;
    std::cout << "a != b: " << (a != b ? "true" : "false") << std::endl;
}

void testModuloOperations() {
    printSeparator("MODULO ARITHMETIC OPERATIONS");
    
    // Test with smaller numbers first
    BigNum a(17);
    BigNum b(5);
    BigNum modulus(13);
    
    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;
    std::cout << "modulus = " << modulus << std::endl;
    
    std::cout << "\nModulo operations:" << std::endl;
    std::cout << "a modAdd b = " << a.modAdd(b, modulus) << std::endl;
    std::cout << "a modSub b = " << a.modSub(b, modulus) << std::endl;
    std::cout << "a modMul b = " << a.modMul(b, modulus) << std::endl;
    
    // Test modular inverse
    try {
        BigNum inv = a.modInverse(modulus);
        std::cout << "a^(-1) mod modulus = " << inv << std::endl;
        std::cout << "Verification: (a * inv) mod modulus = " << a.modMul(inv, modulus) << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Modular inverse error: " << e.what() << std::endl;
    }
}

void testLargeNumbers(int bitLength) {
    printSeparator("LARGE NUMBER OPERATIONS (" + std::to_string(bitLength) + " bits)");
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // Generate random large numbers
    BigNum a = BigNum::random(bitLength);
    BigNum b = BigNum::random(bitLength);
    BigNum modulus = BigNum::random(bitLength);
    
    // Ensure modulus is odd and > 1 for modular inverse
    if (modulus % BigNum(2) == BigNum(0)) {
        modulus = modulus + BigNum(1);
    }
    
    auto genTime = std::chrono::high_resolution_clock::now();
    
    std::cout << "Generated random numbers:" << std::endl;
    std::cout << "a (bit length: " << a.bitLength() << "): " << a.toHexString() << std::endl;
    std::cout << "b (bit length: " << b.bitLength() << "): " << b.toHexString() << std::endl;
    std::cout << "modulus (bit length: " << modulus.bitLength() << "): " << modulus.toHexString() << std::endl;
    
    std::cout << "\nPerforming modulo operations..." << std::endl;
    
    // Test modulo operations
    BigNum modSum = a.modAdd(b, modulus);
    BigNum modDiff = a.modSub(b, modulus);
    BigNum modProd = a.modMul(b, modulus);
    
    auto modTime = std::chrono::high_resolution_clock::now();
    
    std::cout << "a modAdd b = " << modSum.toHexString() << std::endl;
    std::cout << "a modSub b = " << modDiff.toHexString() << std::endl;
    std::cout << "a modMul b = " << modProd.toHexString() << std::endl;
    
    // Test modular inverse (this can be slow for large numbers)
    std::cout << "\nComputing modular inverse..." << std::endl;
    BigNum modInv;
    try {
        modInv = a.modInverse(modulus);
        std::cout << "a^(-1) mod modulus = " << modInv.toHexString() << std::endl;
        
        // Verify the result
        BigNum verification = a.modMul(modInv, modulus);
        std::cout << "Verification: (a * inv) mod modulus = " << verification.toHexString() << std::endl;
        std::cout << "Verification successful: " << (verification == BigNum(1) ? "YES" : "NO") << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Modular inverse computation failed: " << e.what() << std::endl;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    
    // Calculate timing
    auto genDuration = std::chrono::duration_cast<std::chrono::milliseconds>(genTime - start);
    auto modDuration = std::chrono::duration_cast<std::chrono::milliseconds>(modTime - genTime);
    auto totalDuration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "\nTiming:" << std::endl;
    std::cout << "Number generation: " << genDuration.count() << " ms" << std::endl;
    std::cout << "Modulo operations: " << modDuration.count() << " ms" << std::endl;
    std::cout << "Total time: " << totalDuration.count() << " ms" << std::endl;
}

void testHexOperations() {
    printSeparator("HEXADECIMAL OPERATIONS");
    
    // Test hex string operations
    std::string hexA = "1A2B3C4D5E6F";
    std::string hexB = "FEDCBA987654";
    
    BigNum a = BigNum::fromHex(hexA);
    BigNum b = BigNum::fromHex(hexB);
    
    std::cout << "Hex A: " << hexA << " -> Decimal: " << a << std::endl;
    std::cout << "Hex B: " << hexB << " -> Decimal: " << b << std::endl;
    
    std::cout << "\nConverting back to hex:" << std::endl;
    std::cout << "a.toHexString(): " << a.toHexString() << std::endl;
    std::cout << "b.toHexString(): " << b.toHexString() << std::endl;
    
    // Test arithmetic with hex numbers
    BigNum sum = a + b;
    BigNum product = a * b;
    
    std::cout << "\nArithmetic with hex numbers:" << std::endl;
    std::cout << "a + b = " << sum.toHexString() << " (decimal: " << sum << ")" << std::endl;
    std::cout << "a * b = " << product.toHexString() << " (decimal: " << product << ")" << std::endl;
}

void testEdgeCases() {
    printSeparator("EDGE CASES AND ERROR HANDLING");
    
    // Test zero operations
    BigNum zero(0);
    BigNum one(1);
    BigNum large(123456789);
    
    std::cout << "Zero operations:" << std::endl;
    std::cout << "zero + large = " << zero + large << std::endl;
    std::cout << "zero * large = " << zero * large << std::endl;
    std::cout << "large % zero: ";
    try {
        std::cout << large % zero << std::endl;
    } catch (const std::exception& e) {
        std::cout << "ERROR: " << e.what() << std::endl;
    }
    
    // Test negative numbers
    BigNum neg(-42);
    BigNum pos(42);
    
    std::cout << "\nNegative number operations:" << std::endl;
    std::cout << "neg = " << neg << std::endl;
    std::cout << "pos = " << pos << std::endl;
    std::cout << "neg + pos = " << neg + pos << std::endl;
    std::cout << "neg * pos = " << neg * pos << std::endl;
    
    // Test very large numbers
    std::cout << "\nVery large number test:" << std::endl;
    BigNum huge("9999999999999999999999999999999999999999999999999999999999999999");
    std::cout << "Huge number bit length: " << huge.bitLength() << std::endl;
    std::cout << "Huge number hex: " << huge.toHexString() << std::endl;
}

int main() {
    std::cout << "BigNum Library Test Suite" << std::endl;
    std::cout << "=========================" << std::endl;
    
    try {
        // Test basic operations
        testBasicOperations();
        
        // Test modulo operations with small numbers
        testModuloOperations();
        
        // Test hex operations
        testHexOperations();
        
        // Test edge cases
        testEdgeCases();
        
        // Test with different bit lengths
        testLargeNumbers(256);   // 256-bit numbers
        testLargeNumbers(512);   // 512-bit numbers
        testLargeNumbers(1024);  // 1024-bit numbers
        
        std::cout << "\n" << std::string(60, '=') << std::endl;
        std::cout << " ALL TESTS COMPLETED SUCCESSFULLY " << std::endl;
        std::cout << std::string(60, '=') << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
} 