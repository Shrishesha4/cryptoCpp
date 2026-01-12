#include "affine_caesar_cipher.h"
#include <cctype>
#include <iostream>
#include <algorithm>

int AffineCaesarCipher::gcd(int a, int b) {
    while (b) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int AffineCaesarCipher::modularInverse(int a, int m) {
    // Extended Euclidean Algorithm
    int m0 = m;
    int x0 = 0, x1 = 1;
    
    if (m == 1) return 0;
    
    while (a > 1) {
        int q = a / m;
        int t = m;
        
        m = a % m;
        a = t;
        t = x0;
        
        x0 = x1 - q * x0;
        x1 = t;
    }
    
    return (x1 % m0 + m0) % m0;
}

AffineCaesarCipher::AffineCaesarCipher(int multiplier, int shift) : a(multiplier), b(shift) {
    a = a % 26;
    b = b % 26;
}

std::vector<int> AffineCaesarCipher::getValidAValues() {
    std::vector<int> valid;
    for (int i = 1; i < 26; i++) {
        if (gcd(i, 26) == 1) {
            valid.push_back(i);
        }
    }
    return valid;
}

bool AffineCaesarCipher::isValidA(int a) {
    return gcd(a % 26, 26) == 1;
}

char AffineCaesarCipher::encryptChar(char plainchar) {
    if (std::isupper(plainchar)) {
        return char((a * (plainchar - 'A') + b) % 26 + 'A');
    } else if (std::islower(plainchar)) {
        return char((a * (plainchar - 'a') + b) % 26 + 'a');
    }
    return plainchar;
}

char AffineCaesarCipher::decryptChar(char cipherchar) {
    int a_inv = modularInverse(a, 26);
    
    if (std::isupper(cipherchar)) {
        return char((a_inv * ((cipherchar - 'A' - b + 26) % 26)) % 26 + 'A');
    } else if (std::islower(cipherchar)) {
        return char((a_inv * ((cipherchar - 'a' - b + 26) % 26)) % 26 + 'a');
    }
    return cipherchar;
}

std::string AffineCaesarCipher::encrypt(const std::string& plaintext) {
    std::string ciphertext;
    
    for (char c : plaintext) {
        if (std::isalpha(c)) {
            ciphertext += encryptChar(c);
        } else {
            ciphertext += c;
        }
    }
    
    return ciphertext;
}

std::string AffineCaesarCipher::decrypt(const std::string& ciphertext) {
    std::string plaintext;
    
    for (char c : ciphertext) {
        if (std::isalpha(c)) {
            plaintext += decryptChar(c);
        } else {
            plaintext += c;
        }
    }
    
    return plaintext;
}

void AffineCaesarCipher::analyzeAffine() {
    std::cout << "\n=== Affine Caesar Cipher Analysis ===" << std::endl;
    
    std::cout << "\na. Limitations on value of b:" << std::endl;
    std::cout << "   There are NO limitations on the value of b." << std::endl;
    std::cout << "   b can be any integer from 0 to 25." << std::endl;
    std::cout << "   Each value of b produces a valid encryption (when a is valid)." << std::endl;
    
    std::cout << "\nb. Values of 'a' that are NOT allowed:" << std::endl;
    std::cout << "   'a' must be coprime with 26 (i.e., gcd(a, 26) = 1)" << std::endl;
    std::cout << "   Valid values of a: ";
    
    std::vector<int> validA = getValidAValues();
    for (int val : validA) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
    
    std::cout << "\n   NOT allowed values: ";
    for (int i = 1; i < 26; i++) {
        if (!isValidA(i)) {
            std::cout << i << " ";
        }
    }
    std::cout << std::endl;
    
    std::cout << "\n   Reason: If gcd(a, 26) ≠ 1, the encryption is not one-to-one." << std::endl;
    std::cout << "   For example, with a=2, b=3:" << std::endl;
    AffineCaesarCipher badCipher(2, 3);
    std::cout << "   E(0) = (2*0 + 3) mod 26 = " << ((2*0 + 3) % 26) << std::endl;
    std::cout << "   E(13) = (2*13 + 3) mod 26 = " << ((2*13 + 3) % 26) << std::endl;
    std::cout << "   Both map to the same ciphertext!" << std::endl;
}

void AffineCaesarCipher::demonstrate() {
    std::cout << "\n=== Affine Caesar Cipher ===" << std::endl;
    
    AffineCaesarCipher cipher(5, 8);
    std::string plaintext = "Hello, World!";
    
    std::cout << "Parameters: a=5, b=8" << std::endl;
    std::cout << "Original text: " << plaintext << std::endl;
    std::string encrypted = cipher.encrypt(plaintext);
    std::cout << "Encrypted: " << encrypted << std::endl;
    std::string decrypted = cipher.decrypt(encrypted);
    std::cout << "Decrypted: " << decrypted << std::endl;
    
    analyzeAffine();
}
