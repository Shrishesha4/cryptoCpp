#include "caesar_cipher.h"
#include <cctype>
#include <iostream>

std::string CaesarCipher::encrypt(const std::string& plaintext, int k) {
    std::string ciphertext;
    k = k % 26;  // Ensure k is in range 0-25
    
    for (char c : plaintext) {
        if (std::isalpha(c)) {
            if (std::isupper(c)) {
                ciphertext += char((c - 'A' + k) % 26 + 'A');
            } else {
                ciphertext += char((c - 'a' + k) % 26 + 'a');
            }
        } else {
            ciphertext += c;  // Non-alphabetic characters remain unchanged
        }
    }
    
    return ciphertext;
}

std::string CaesarCipher::decrypt(const std::string& ciphertext, int k) {
    std::string plaintext;
    k = k % 26;  // Ensure k is in range 0-25
    
    for (char c : ciphertext) {
        if (std::isalpha(c)) {
            if (std::isupper(c)) {
                plaintext += char((c - 'A' - k + 26) % 26 + 'A');
            } else {
                plaintext += char((c - 'a' - k + 26) % 26 + 'a');
            }
        } else {
            plaintext += c;  // Non-alphabetic characters remain unchanged
        }
    }
    
    return plaintext;
}

void CaesarCipher::demonstrate() {
    std::cout << "\n=== Caesar Cipher ===" << std::endl;
    std::string plaintext = "Hello, World!";
    int k = 3;
    
    std::cout << "Original text: " << plaintext << std::endl;
    std::string encrypted = encrypt(plaintext, k);
    std::cout << "Encrypted (k=" << k << "): " << encrypted << std::endl;
    std::string decrypted = decrypt(encrypted, k);
    std::cout << "Decrypted: " << decrypted << std::endl;
}
