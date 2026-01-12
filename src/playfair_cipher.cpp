#include "playfair_cipher.h"
#include <cctype>
#include <iostream>
#include <algorithm>
#include <set>

PlayfairCipher::PlayfairCipher(const std::string& keyword) : matrix(5, std::vector<char>(5)) {
    generateMatrix(keyword);
}

void PlayfairCipher::generateMatrix(const std::string& keyword) {
    std::set<char> used;
    std::string key;
    
    // Create key from keyword (remove duplicates, convert to uppercase)
    for (char c : keyword) {
        c = std::toupper(c);
        if (std::isalpha(c) && used.find(c) == used.end() && c != 'J') {
            key += c;
            used.insert(c);
        }
    }
    
    // Fill matrix with key then remaining letters (without J)
    int pos = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (pos < key.length()) {
                matrix[i][j] = key[pos++];
            } else {
                // Fill remaining with alphabet (skip J)
                for (char c = 'A'; c <= 'Z'; c++) {
                    if (c != 'J' && used.find(c) == used.end()) {
                        matrix[i][j] = c;
                        used.insert(c);
                        break;
                    }
                }
            }
        }
    }
}

std::pair<int, int> PlayfairCipher::getPosition(char letter) {
    letter = std::toupper(letter);
    if (letter == 'J') letter = 'I';
    
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == letter) {
                return {i, j};
            }
        }
    }
    return {-1, -1};
}

std::string PlayfairCipher::encrypt(const std::string& plaintext) {
    std::string processed;
    
    // Process plaintext: remove spaces, replace J with I, uppercase
    for (char c : plaintext) {
        if (std::isalpha(c)) {
            c = std::toupper(c);
            if (c == 'J') c = 'I';
            processed += c;
        }
    }
    
    // Add 'X' padding if length is odd
    if (processed.length() % 2 != 0) {
        processed += 'X';
    }
    
    std::string ciphertext;
    
    // Process pairs of letters
    for (size_t i = 0; i < processed.length(); i += 2) {
        auto [r1, c1] = getPosition(processed[i]);
        auto [r2, c2] = getPosition(processed[i + 1]);
        
        if (r1 == c1 && r2 == c2) {  // Same column - move down
            ciphertext += matrix[(r1 + 1) % 5][c1];
            ciphertext += matrix[(r2 + 1) % 5][c2];
        } else if (r1 == r2) {  // Same row - move right
            ciphertext += matrix[r1][(c1 + 1) % 5];
            ciphertext += matrix[r2][(c2 + 1) % 5];
        } else {  // Rectangle - swap columns
            ciphertext += matrix[r1][c2];
            ciphertext += matrix[r2][c1];
        }
    }
    
    return ciphertext;
}

std::string PlayfairCipher::decrypt(const std::string& ciphertext) {
    std::string plaintext;
    
    // Process pairs of letters
    for (size_t i = 0; i < ciphertext.length(); i += 2) {
        auto [r1, c1] = getPosition(ciphertext[i]);
        auto [r2, c2] = getPosition(ciphertext[i + 1]);
        
        if (c1 == c2) {  // Same column - move up
            plaintext += matrix[(r1 - 1 + 5) % 5][c1];
            plaintext += matrix[(r2 - 1 + 5) % 5][c2];
        } else if (r1 == r2) {  // Same row - move left
            plaintext += matrix[r1][(c1 - 1 + 5) % 5];
            plaintext += matrix[r2][(c2 - 1 + 5) % 5];
        } else {  // Rectangle - swap columns
            plaintext += matrix[r1][c2];
            plaintext += matrix[r2][c1];
        }
    }
    
    return plaintext;
}

void PlayfairCipher::displayMatrix() {
    std::cout << "\nPlayfair Matrix:" << std::endl;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

void PlayfairCipher::demonstrate() {
    std::cout << "\n=== Playfair Cipher ===" << std::endl;
    PlayfairCipher cipher("PLAYFAIR EXAMPLE");
    
    cipher.displayMatrix();
    
    std::string plaintext = "HidethegoldinthetreestumpX";
    std::cout << "\nOriginal text: " << plaintext << std::endl;
    std::string encrypted = cipher.encrypt(plaintext);
    std::cout << "Encrypted: " << encrypted << std::endl;
    std::string decrypted = cipher.decrypt(encrypted);
    std::cout << "Decrypted: " << decrypted << std::endl;
}
