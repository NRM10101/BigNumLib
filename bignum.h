#ifndef BIGNUM_H
#define BIGNUM_H

#include <vector>
#include <string>
#include <iostream>
#include <cstdint>

class BigNum {
private:
    std::vector<uint32_t> digits;  // Store digits in base 2^32
    bool negative;                 // Sign flag
    static const uint64_t BASE = 0x100000000ULL;  // 2^32
    
    // Helper methods
    void normalize();
    void removeLeadingZeros();
    int compareMagnitude(const BigNum& other) const;
    BigNum addMagnitude(const BigNum& other) const;
    BigNum subtractMagnitude(const BigNum& other) const;
    BigNum multiplyMagnitude(const BigNum& other) const;
    std::pair<BigNum, BigNum> divideMagnitude(const BigNum& other) const;
    
public:
    // Constructors
    BigNum();
    BigNum(int64_t value);
    BigNum(const std::string& str);
    BigNum(const BigNum& other);
    
    // Assignment operator
    BigNum& operator=(const BigNum& other);
    
    // Comparison operators
    bool operator==(const BigNum& other) const;
    bool operator!=(const BigNum& other) const;
    bool operator<(const BigNum& other) const;
    bool operator<=(const BigNum& other) const;
    bool operator>(const BigNum& other) const;
    bool operator>=(const BigNum& other) const;
    
    // Arithmetic operators
    BigNum operator+(const BigNum& other) const;
    BigNum operator-(const BigNum& other) const;
    BigNum operator*(const BigNum& other) const;
    BigNum operator/(const BigNum& other) const;
    BigNum operator%(const BigNum& other) const;
    
    // Unary operators
    BigNum operator-() const;
    BigNum operator+() const;
    
    // Modulo arithmetic methods
    BigNum modAdd(const BigNum& other, const BigNum& modulus) const;
    BigNum modSub(const BigNum& other, const BigNum& modulus) const;
    BigNum modMul(const BigNum& other, const BigNum& modulus) const;
    BigNum modInverse(const BigNum& modulus) const;
    
    // Utility methods
    bool isZero() const;
    bool isOne() const;
    bool isNegative() const;
    int bitLength() const;
    std::string toString() const;
    std::string toHexString() const;
    
    // Static methods
    static BigNum random(int bitLength);
    static BigNum fromHex(const std::string& hex);
    
    // Friend functions for I/O
    friend std::ostream& operator<<(std::ostream& os, const BigNum& num);
    friend std::istream& operator>>(std::istream& is, BigNum& num);
};

#endif // BIGNUM_H 