#include "bignum.h"
#include <algorithm>
#include <cstring>
#include <random>
#include <sstream>
#include <iomanip>

// Constructor implementations
BigNum::BigNum() : negative(false) {
    digits.push_back(0);
}

BigNum::BigNum(int64_t value) : negative(value < 0) {
    uint64_t absValue = value < 0 ? -value : value;
    
    if (absValue == 0) {
        digits.push_back(0);
        return;
    }
    
    while (absValue > 0) {
        digits.push_back(absValue & 0xFFFFFFFF);
        absValue >>= 32;
    }
    
    normalize();
}

BigNum::BigNum(const std::string& str) : negative(false) {
    if (str.empty()) {
        digits.push_back(0);
        return;
    }
    
    size_t start = 0;
    if (str[0] == '-') {
        negative = true;
        start = 1;
    }
    
    // Simple decimal string parsing
    BigNum result(0);
    BigNum ten(10);
    
    for (size_t i = start; i < str.length(); i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            result = result * ten + BigNum(str[i] - '0');
        }
    }
    
    *this = result;
    normalize();
}

BigNum::BigNum(const BigNum& other) : digits(other.digits), negative(other.negative) {}

// Assignment operator
BigNum& BigNum::operator=(const BigNum& other) {
    if (this != &other) {
        digits = other.digits;
        negative = other.negative;
    }
    return *this;
}

// Comparison operators
bool BigNum::operator==(const BigNum& other) const {
    if (negative != other.negative) return false;
    if (digits.size() != other.digits.size()) return false;
    
    for (size_t i = 0; i < digits.size(); i++) {
        if (digits[i] != other.digits[i]) return false;
    }
    return true;
}

bool BigNum::operator!=(const BigNum& other) const {
    return !(*this == other);
}

bool BigNum::operator<(const BigNum& other) const {
    if (negative != other.negative) return negative;
    if (negative) return compareMagnitude(other) > 0;
    return compareMagnitude(other) < 0;
}

bool BigNum::operator<=(const BigNum& other) const {
    return *this < other || *this == other;
}

bool BigNum::operator>(const BigNum& other) const {
    return !(*this <= other);
}

bool BigNum::operator>=(const BigNum& other) const {
    return !(*this < other);
}

// Arithmetic operators
BigNum BigNum::operator+(const BigNum& other) const {
    if (negative == other.negative) {
        BigNum result = addMagnitude(other);
        result.negative = negative;
        return result;
    } else {
        if (compareMagnitude(other) >= 0) {
            BigNum result = subtractMagnitude(other);
            result.negative = negative;
            return result;
        } else {
            BigNum result = other.subtractMagnitude(*this);
            result.negative = other.negative;
            return result;
        }
    }
}

BigNum BigNum::operator-(const BigNum& other) const {
    if (negative == other.negative) {
        if (compareMagnitude(other) >= 0) {
            BigNum result = subtractMagnitude(other);
            result.negative = negative;
            return result;
        } else {
            BigNum result = other.subtractMagnitude(*this);
            result.negative = !negative;
            return result;
        }
    } else {
        BigNum result = addMagnitude(other);
        result.negative = negative;
        return result;
    }
}

BigNum BigNum::operator*(const BigNum& other) const {
    BigNum result = multiplyMagnitude(other);
    result.negative = negative != other.negative;
    return result;
}

BigNum BigNum::operator/(const BigNum& other) const {
    if (other.isZero()) {
        throw std::runtime_error("Division by zero");
    }
    
    auto [quotient, remainder] = divideMagnitude(other);
    quotient.negative = negative != other.negative;
    return quotient;
}

BigNum BigNum::operator%(const BigNum& other) const {
    if (other.isZero()) {
        throw std::runtime_error("Modulo by zero");
    }
    
    auto [quotient, remainder] = divideMagnitude(other);
    remainder.negative = negative;
    return remainder;
}

// Unary operators
BigNum BigNum::operator-() const {
    BigNum result = *this;
    result.negative = !negative;
    return result;
}

BigNum BigNum::operator+() const {
    return *this;
}

// Modulo arithmetic methods
BigNum BigNum::modAdd(const BigNum& other, const BigNum& modulus) const {
    BigNum sum = *this + other;
    return sum % modulus;
}

BigNum BigNum::modSub(const BigNum& other, const BigNum& modulus) const {
    BigNum diff = *this - other;
    if (diff.isNegative()) {
        diff = diff + modulus;
    }
    return diff % modulus;
}

BigNum BigNum::modMul(const BigNum& other, const BigNum& modulus) const {
    BigNum product = *this * other;
    return product % modulus;
}

BigNum BigNum::modInverse(const BigNum& modulus) const {
    if (modulus.isZero()) {
        throw std::runtime_error("Modulus cannot be zero");
    }
    
    // Extended Euclidean Algorithm
    BigNum a = *this;
    BigNum b = modulus;
    BigNum x(0), y(1), x1(1), y1(0);
    
    while (!b.isZero()) {
        auto [quotient, remainder] = a.divideMagnitude(b);
        a = b;
        b = remainder;
        
        BigNum temp = x;
        x = x1 - quotient * x;
        x1 = temp;
        
        temp = y;
        y = y1 - quotient * y;
        y1 = temp;
    }
    
    if (a != BigNum(1)) {
        throw std::runtime_error("Modular inverse does not exist");
    }
    
    if (x1.isNegative()) {
        x1 = x1 + modulus;
    }
    
    return x1;
}

// Utility methods
bool BigNum::isZero() const {
    return digits.size() == 1 && digits[0] == 0;
}

bool BigNum::isOne() const {
    return !negative && digits.size() == 1 && digits[0] == 1;
}

bool BigNum::isNegative() const {
    return negative;
}

int BigNum::bitLength() const {
    if (isZero()) return 0;
    
    int bits = (digits.size() - 1) * 32;
    uint32_t lastDigit = digits.back();
    
    while (lastDigit > 0) {
        bits++;
        lastDigit >>= 1;
    }
    
    return bits;
}

std::string BigNum::toString() const {
    if (isZero()) return "0";
    
    std::string result;
    BigNum temp = *this;
    temp.negative = false;
    
    while (!temp.isZero()) {
        auto [quotient, remainder] = temp.divideMagnitude(BigNum(10));
        result = char('0' + remainder.digits[0]) + result;
        temp = quotient;
    }
    
    if (negative) result = "-" + result;
    return result;
}

std::string BigNum::toHexString() const {
    if (isZero()) return "0";
    
    std::stringstream ss;
    if (negative) ss << "-";
    
    bool first = true;
    for (int i = digits.size() - 1; i >= 0; i--) {
        if (first && digits[i] == 0) continue;
        if (!first) ss << std::setfill('0') << std::setw(8);
        ss << std::hex << digits[i];
        first = false;
    }
    
    return ss.str();
}

// Static methods
BigNum BigNum::random(int bitLength) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint32_t> dis(0, 0xFFFFFFFF);
    
    BigNum result;
    result.digits.clear();
    result.negative = false;
    
    int fullWords = bitLength / 32;
    int remainingBits = bitLength % 32;
    
    for (int i = 0; i < fullWords; i++) {
        result.digits.push_back(dis(gen));
    }
    
    if (remainingBits > 0) {
        uint32_t mask = (1U << remainingBits) - 1;
        result.digits.push_back(dis(gen) & mask);
    }
    
    result.normalize();
    return result;
}

BigNum BigNum::fromHex(const std::string& hex) {
    BigNum result;
    result.digits.clear();
    result.negative = false;
    
    std::string cleanHex = hex;
    if (cleanHex[0] == '-') {
        result.negative = true;
        cleanHex = cleanHex.substr(1);
    }
    
    // Remove leading zeros
    while (cleanHex.length() > 1 && cleanHex[0] == '0') {
        cleanHex = cleanHex.substr(1);
    }
    
    // Convert hex to BigNum
    for (size_t i = 0; i < cleanHex.length(); i += 8) {
        std::string chunk = cleanHex.substr(i, 8);
        if (chunk.length() < 8) {
            chunk = std::string(8 - chunk.length(), '0') + chunk;
        }
        
        uint32_t value = std::stoul(chunk, nullptr, 16);
        result.digits.insert(result.digits.begin(), value);
    }
    
    result.normalize();
    return result;
}

// Helper methods
void BigNum::normalize() {
    removeLeadingZeros();
    if (isZero()) {
        negative = false;
    }
}

void BigNum::removeLeadingZeros() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
}

int BigNum::compareMagnitude(const BigNum& other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() < other.digits.size() ? -1 : 1;
    }
    
    for (int i = digits.size() - 1; i >= 0; i--) {
        if (digits[i] != other.digits[i]) {
            return digits[i] < other.digits[i] ? -1 : 1;
        }
    }
    
    return 0;
}

BigNum BigNum::addMagnitude(const BigNum& other) const {
    BigNum result;
    result.digits.clear();
    result.negative = false;
    
    size_t maxSize = std::max(digits.size(), other.digits.size());
    uint64_t carry = 0;
    
    for (size_t i = 0; i < maxSize || carry > 0; i++) {
        uint64_t sum = carry;
        
        if (i < digits.size()) sum += digits[i];
        if (i < other.digits.size()) sum += other.digits[i];
        
        result.digits.push_back(sum & 0xFFFFFFFF);
        carry = sum >> 32;
    }
    
    return result;
}

BigNum BigNum::subtractMagnitude(const BigNum& other) const {
    if (compareMagnitude(other) < 0) {
        return other.subtractMagnitude(*this);
    }
    
    BigNum result;
    result.digits.clear();
    result.negative = false;
    
    uint64_t borrow = 0;
    
    for (size_t i = 0; i < digits.size(); i++) {
        uint64_t diff = digits[i] - borrow;
        
        if (i < other.digits.size()) {
            if (diff < other.digits[i]) {
                diff += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            diff -= other.digits[i];
        } else {
            borrow = 0;
        }
        
        result.digits.push_back(diff & 0xFFFFFFFF);
    }
    
    result.normalize();
    return result;
}

BigNum BigNum::multiplyMagnitude(const BigNum& other) const {
    BigNum result;
    result.digits.resize(digits.size() + other.digits.size(), 0);
    result.negative = false;
    
    for (size_t i = 0; i < digits.size(); i++) {
        uint64_t carry = 0;
        
        for (size_t j = 0; j < other.digits.size() || carry > 0; j++) {
            uint64_t product = result.digits[i + j] + carry;
            
            if (j < other.digits.size()) {
                product += (uint64_t)digits[i] * other.digits[j];
            }
            
            result.digits[i + j] = product & 0xFFFFFFFF;
            carry = product >> 32;
        }
    }
    
    result.normalize();
    return result;
}

std::pair<BigNum, BigNum> BigNum::divideMagnitude(const BigNum& other) const {
    if (other.isZero()) {
        throw std::runtime_error("Division by zero");
    }
    
    if (compareMagnitude(other) < 0) {
        return {BigNum(0), *this};
    }
    
    if (other.isOne()) {
        return {*this, BigNum(0)};
    }
    
    // Simple long division algorithm
    BigNum dividend = *this;
    BigNum divisor = other;
    BigNum quotient(0);
    BigNum remainder(0);
    
    int shift = dividend.bitLength() - divisor.bitLength();
    
    while (shift >= 0) {
        BigNum shiftedDivisor = divisor;
        // Shift left by shift bits
        for (int i = 0; i < shift / 32; i++) {
            shiftedDivisor.digits.insert(shiftedDivisor.digits.begin(), 0);
        }
        if (shift % 32 > 0) {
            uint32_t mask = (1U << (shift % 32)) - 1;
            uint32_t carry = 0;
            for (size_t i = 0; i < shiftedDivisor.digits.size(); i++) {
                uint64_t temp = ((uint64_t)shiftedDivisor.digits[i] << (shift % 32)) | carry;
                shiftedDivisor.digits[i] = temp & 0xFFFFFFFF;
                carry = temp >> 32;
            }
            if (carry > 0) {
                shiftedDivisor.digits.push_back(carry);
            }
        }
        
        if (dividend.compareMagnitude(shiftedDivisor) >= 0) {
            dividend = dividend - shiftedDivisor;
            BigNum bit(1);
            for (int i = 0; i < shift / 32; i++) {
                bit.digits.insert(bit.digits.begin(), 0);
            }
            if (shift % 32 > 0) {
                uint32_t mask = (1U << (shift % 32)) - 1;
                uint32_t carry = 0;
                for (size_t i = 0; i < bit.digits.size(); i++) {
                    uint64_t temp = ((uint64_t)bit.digits[i] << (shift % 32)) | carry;
                    bit.digits[i] = temp & 0xFFFFFFFF;
                    carry = temp >> 32;
                }
                if (carry > 0) {
                    bit.digits.push_back(carry);
                }
            }
            quotient = quotient + bit;
        }
        
        shift--;
    }
    
    remainder = dividend;
    
    return {quotient, remainder};
}

// Friend functions for I/O
std::ostream& operator<<(std::ostream& os, const BigNum& num) {
    os << num.toString();
    return os;
}

std::istream& operator>>(std::istream& is, BigNum& num) {
    std::string str;
    is >> str;
    num = BigNum(str);
    return is;
} 