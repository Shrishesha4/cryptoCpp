#include "rsa_text.h"
#include <iostream>

std::string RSAText::textToBinary(const std::string& text) {
    std::string binary;
    for (char c : text) {
        for (int i = 7; i >= 0; --i) {
            binary += ((c >> i) & 1) ? '1' : '0';
        }
    }
    return binary;
}


std::string RSAText::binaryToText(const std::string& binary) {
    std::string text;
    for (size_t i = 0; i < binary.length(); i += 8) {
        char c = 0;
        for (size_t j = 0; j < 8 && (i + j) < binary.length(); ++j) {
            c = (c << 1) | (binary[i + j] - '0');
        }
        text += c;
    }
    return text;
}

void RSAText::generatePrimeNumbers(int limit) {
    std::cout << "Generating prime numbers up to " << limit << ":\n";
    for (int num = 2; num <= limit; ++num) {
        bool isPrime = true;
        for (int div = 2; div * div <= num; ++div) {
            if (num % div == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) {
            std::cout << num << " ";
        }
    }
    std::cout << std::endl;
}

std::string RSAText::encryptText(const std::string& plaintext, const std::string& key) {
    
    return "Encrypted(" + plaintext + ")withKey(" + key + ")";
}