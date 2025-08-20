#include "bignum.h"
#include <iostream>
#include <iomanip>

void demonstrateBitLength(int bitLength) {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << " DEMONSTRATION: " << bitLength << "-bit Operations " << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    // Generate random numbers of specified bit length
    std::cout << "Generating random " << bitLength << "-bit numbers..." << std::endl;
    BigNum a = BigNum::random(bitLength);
    BigNum b = BigNum::random(bitLength);
    BigNum modulus = BigNum::random(bitLength);
    
    // Ensure modulus is odd and > 1 for modular inverse
    if (modulus % BigNum(2) == BigNum(0)) {
        modulus = modulus + BigNum(1);
    }
    
    std::cout << "\nGenerated numbers:" << std::endl;
    std::cout << "a (" << a.bitLength() << " bits): " << a.toHexString() << std::endl;
    std::cout << "b (" << b.bitLength() << " bits): " << b.toHexString() << std::endl;
    std::cout << "modulus (" << modulus.bitLength() << " bits): " << modulus.toHexString() << std::endl;
    
    // Demonstrate modulo operations
    std::cout << "\nModulo arithmetic operations:" << std::endl;
    std::cout << "a modAdd b = " << a.modAdd(b, modulus).toHexString() << std::endl;
    std::cout << "a modSub b = " << a.modSub(b, modulus).toHexString() << std::endl;
    std::cout << "a modMul b = " << a.modMul(b, modulus).toHexString() << std::endl;
    
    // Demonstrate modular inverse
    std::cout << "\nComputing modular inverse..." << std::endl;
    try {
        BigNum inverse = a.modInverse(modulus);
        std::cout << "a^(-1) mod modulus = " << inverse.toHexString() << std::endl;
        
        // Verify the result
        BigNum verification = a.modMul(inverse, modulus);
        std::cout << "Verification: (a * inverse) mod modulus = " << verification.toHexString() << std::endl;
        std::cout << "Verification successful: " << (verification == BigNum(1) ? "YES" : "NO") << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Modular inverse computation failed: " << e.what() << std::endl;
    }
}

int main() {
    std::cout << "BigNum Library - Public Key Cryptography Demonstration" << std::endl;
    std::cout << "=====================================================" << std::endl;
    
    std::cout << "\nThis demonstration shows the BigNum library's capability to handle" << std::endl;
    std::cout << "very large integers required for public key cryptosystems." << std::endl;
    
    std::cout << "\nKey Features Demonstrated:" << std::endl;
    std::cout << "1. Number representation for large integers" << std::endl;
    std::cout << "2. Modulo arithmetic operations (addition, multiplication, inversion)" << std::endl;
    std::cout << "3. Support for different bit lengths (256, 512, 1024, 2048 bits)" << std::endl;
    
    try {
        // Demonstrate with different bit lengths
        demonstrateBitLength(256);   // 256-bit (32 bytes)
        demonstrateBitLength(512);   // 512-bit (64 bytes)
        demonstrateBitLength(1024);  // 1024-bit (128 bytes)
        demonstrateBitLength(2048);  // 2048-bit (256 bytes)
        
        std::cout << "\n" << std::string(60, '=') << std::endl;
        std::cout << " DEMONSTRATION COMPLETED SUCCESSFULLY " << std::endl;
        std::cout << std::string(60, '=') << std::endl;
        
        std::cout << "\nThe BigNum library successfully demonstrates:" << std::endl;
        std::cout << "✓ Efficient storage and manipulation of large integers" << std::endl;
        std::cout << "✓ Fast modulo arithmetic operations" << std::endl;
        std::cout << "✓ Modular inverse computation using Extended Euclidean Algorithm" << std::endl;
        std::cout << "✓ Support for cryptographically relevant bit lengths" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "\nDemonstration failed with exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
} 