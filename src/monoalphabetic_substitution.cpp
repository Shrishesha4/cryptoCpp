#include "monoalphabetic_substitution.h"
#include <cctype>
#include <iostream>
#include <algorithm>
#include <random>

MonoalphabeticSubstitution::MonoalphabeticSubstitution(const std::string& cipherAlphabet) {
    std::string plainAlphabet = "abcdefghijklmnopqrstuvwxyz";
    
    // Create encryption map (lowercase)
    for (size_t i = 0; i < 26; i++) {
        encryptionMap[plainAlphabet[i]] = std::tolower(cipherAlphabet[i]);
        encryptionMap[std::toupper(plainAlphabet[i])] = std::toupper(cipherAlphabet[i]);
    }
    
    // Create decryption map
    for (const auto& pair : encryptionMap) {
        decryptionMap[pair.second] = pair.first;
    }
}

MonoalphabeticSubstitution MonoalphabeticSubstitution::generateRandom() {
    std::string cipherAlphabet = "abcdefghijklmnopqrstuvwxyz";
    
    // Shuffle the cipher alphabet
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(cipherAlphabet.begin(), cipherAlphabet.end(), gen);
    
    return MonoalphabeticSubstitution(cipherAlphabet);
}

std::string MonoalphabeticSubstitution::encrypt(const std::string& plaintext) {
    std::string ciphertext;
    
    for (char c : plaintext) {
        if (std::isalpha(c)) {
            char lower = std::tolower(c);
            if (encryptionMap.find(lower) != encryptionMap.end()) {
                char encrypted = encryptionMap[lower];
                if (std::isupper(c)) {
                    ciphertext += std::toupper(encrypted);
                } else {
                    ciphertext += encrypted;
                }
            }
        } else {
            ciphertext += c;  // Non-alphabetic characters remain unchanged
        }
    }
    
    return ciphertext;
}

std::string MonoalphabeticSubstitution::decrypt(const std::string& ciphertext) {
    std::string plaintext;
    
    for (char c : ciphertext) {
        if (std::isalpha(c)) {
            char lower = std::tolower(c);
            if (decryptionMap.find(lower) != decryptionMap.end()) {
                char decrypted = decryptionMap[lower];
                if (std::isupper(c)) {
                    plaintext += std::toupper(decrypted);
                } else {
                    plaintext += decrypted;
                }
            }
        } else {
            plaintext += c;
        }
    }
    
    return plaintext;
}

std::string MonoalphabeticSubstitution::getCipherAlphabet() const {
    std::string result;
    for (char c = 'a'; c <= 'z'; c++) {
        result += encryptionMap.at(c);
    }
    return result;
}

void MonoalphabeticSubstitution::demonstrate() {
    std::cout << "\n=== Monoalphabetic Substitution Cipher ===" << std::endl;
    
    std::string plainAlphabet = "abcdefghijklmnopqrstuvwxyz";
    std::string cipherAlphabet = "phqgmumeaylnofdxkvcwzijtsrb";
    
    MonoalphabeticSubstitution cipher(cipherAlphabet);
    std::string plaintext = "Hello, World!";
    
    std::cout << "Plain alphabet:  " << plainAlphabet << std::endl;
    std::cout << "Cipher alphabet: " << cipherAlphabet << std::endl;
    std::cout << "Original text: " << plaintext << std::endl;
    std::string encrypted = cipher.encrypt(plaintext);
    std::cout << "Encrypted: " << encrypted << std::endl;
    std::string decrypted = cipher.decrypt(encrypted);
    std::cout << "Decrypted: " << decrypted << std::endl;
}
