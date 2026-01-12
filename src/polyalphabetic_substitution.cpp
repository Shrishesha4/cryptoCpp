#include "polyalphabetic_substitution.h"
#include <cctype>
#include <iostream>

PolyalphabeticSubstitution::PolyalphabeticSubstitution(const std::string& encryptionKey) {
    // Normalize key to uppercase letters only
    for (char c : encryptionKey) {
        if (std::isalpha(c)) {
            key += std::toupper(c);
        }
    }
}

std::string PolyalphabeticSubstitution::encrypt(const std::string& plaintext) {
    std::string ciphertext;
    int keyIndex = 0;
    
    for (char c : plaintext) {
        if (std::isalpha(c)) {
            int shift = key[keyIndex % key.length()] - 'A';
            
            if (std::isupper(c)) {
                ciphertext += char((c - 'A' + shift) % 26 + 'A');
            } else {
                ciphertext += char((c - 'a' + shift) % 26 + 'a');
            }
            
            keyIndex++;
        } else {
            ciphertext += c;  // Non-alphabetic characters remain unchanged
        }
    }
    
    return ciphertext;
}

std::string PolyalphabeticSubstitution::decrypt(const std::string& ciphertext) {
    std::string plaintext;
    int keyIndex = 0;
    
    for (char c : ciphertext) {
        if (std::isalpha(c)) {
            int shift = key[keyIndex % key.length()] - 'A';
            
            if (std::isupper(c)) {
                plaintext += char((c - 'A' - shift + 26) % 26 + 'A');
            } else {
                plaintext += char((c - 'a' - shift + 26) % 26 + 'a');
            }
            
            keyIndex++;
        } else {
            plaintext += c;
        }
    }
    
    return plaintext;
}

std::string PolyalphabeticSubstitution::getKey() const {
    return key;
}

void PolyalphabeticSubstitution::demonstrate() {
    std::cout << "\n=== Polyalphabetic Substitution (Vigenere Cipher) ===" << std::endl;
    
    PolyalphabeticSubstitution cipher("SECRET");
    std::string plaintext = "The quick brown fox";
    
    std::cout << "Key: " << cipher.getKey() << std::endl;
    std::cout << "Original text: " << plaintext << std::endl;
    std::string encrypted = cipher.encrypt(plaintext);
    std::cout << "Encrypted: " << encrypted << std::endl;
    std::string decrypted = cipher.decrypt(encrypted);
    std::cout << "Decrypted: " << decrypted << std::endl;
}
