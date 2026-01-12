#include "affine_breaker.h"
#include <iostream>
#include <cctype>
#include <algorithm>
#include <vector>

int AffineBreakerCipher::gcd(int a, int b) {
    while (b) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int AffineBreakerCipher::modularInverse(int a, int m) {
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

std::map<char, int> AffineBreakerCipher::frequencyAnalysis(const std::string& text) {
    std::map<char, int> freq;
    
    for (char c : text) {
        if (std::isalpha(c)) {
            freq[std::toupper(c)]++;
        }
    }
    
    return freq;
}

std::string AffineBreakerCipher::tryDecrypt(const std::string& ciphertext, int a, int b) {
    if (gcd(a, 26) != 1) return "";  // Invalid a
    
    std::string plaintext;
    int a_inv = modularInverse(a, 26);
    
    for (char c : ciphertext) {
        if (std::isupper(c)) {
            int y = c - 'A';
            int x = (a_inv * (y - b + 26)) % 26;
            plaintext += char(x + 'A');
        } else if (std::islower(c)) {
            int y = c - 'a';
            int x = (a_inv * (y - b + 26)) % 26;
            plaintext += char(x + 'a');
        } else {
            plaintext += c;
        }
    }
    
    return plaintext;
}

void AffineBreakerCipher::breakCipher(const std::string& ciphertext) {
    std::cout << "\n=== Breaking Affine Cipher ===" << std::endl;
    std::cout << "Ciphertext: " << ciphertext << std::endl;
    
    // Frequency analysis
    std::map<char, int> freq = frequencyAnalysis(ciphertext);
    
    std::cout << "\nFrequency analysis:" << std::endl;
    std::vector<std::pair<char, int>> freqVec(freq.begin(), freq.end());
    std::sort(freqVec.begin(), freqVec.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    
    for (int i = 0; i < std::min(5, (int)freqVec.size()); i++) {
        std::cout << "  " << freqVec[i].first << ": " << freqVec[i].second << std::endl;
    }
    
    // Assume most frequent letter maps to 'E' and second most to 'T'
    char mostFrequent = freqVec[0].first;
    char secondFrequent = freqVec[1].first;
    
    std::cout << "\nAssuming '" << mostFrequent << "' maps to 'E' (4) and '" 
              << secondFrequent << "' maps to 'T' (19)..." << std::endl;
    
    // Try all valid values of a
    std::cout << "\nTrying all valid combinations of a and b:" << std::endl;
    
    for (int a = 1; a < 26; a++) {
        if (gcd(a, 26) != 1) continue;
        
        for (int b = 0; b < 26; b++) {
            // Most frequent ciphertext letter should map to plaintext letter
            int y1 = mostFrequent - 'A';
            int a_inv = modularInverse(a, 26);
            int x1 = (a_inv * (y1 - b + 26)) % 26;
            
            int y2 = secondFrequent - 'A';
            int x2 = (a_inv * (y2 - b + 26)) % 26;
            
            // Check if this is a reasonable mapping
            // Most frequent should map to common letters (E, T, A, etc.)
            if ((x1 == 4 || x1 == 19 || x1 == 0 || x1 == 8 || x1 == 14) &&
                (x2 == 4 || x2 == 19 || x2 == 0 || x2 == 8 || x2 == 14)) {
                
                std::string decrypted = tryDecrypt(ciphertext, a, b);
                std::cout << "\na=" << a << ", b=" << b << ": " << decrypted << std::endl;
            }
        }
    }
}

void AffineBreakerCipher::demonstrate() {
    std::cout << "\n=== Affine Cipher Breaker Demo ===" << std::endl;
    
    // Create a simple test case
    std::string plaintext = "THEQUICKBROWNFOX";
    std::cout << "Original plaintext: " << plaintext << std::endl;
    
    // Encrypt with known key
    int a = 5, b = 8;
    std::cout << "Encrypted with a=" << a << ", b=" << b << std::endl;
    
    std::string ciphertext;
    for (char c : plaintext) {
        ciphertext += char((a * (c - 'A') + b) % 26 + 'A');
    }
    
    breakCipher(ciphertext);
}
