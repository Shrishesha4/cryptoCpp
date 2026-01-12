#include "simple_substitution_breaker.h"
#include <iostream>
#include <cctype>
#include <algorithm>
#include <cmath>

const std::string SimpleSubstitutionBreaker::englishFrequency = "ETAOINSHRDLCUMWFGYPBVKJXQZ";

std::map<char, int> SimpleSubstitutionBreaker::frequencyAnalysis(const std::string& text) {
    std::map<char, int> freq;
    
    for (char c : text) {
        if (std::isalpha(c)) {
            freq[std::toupper(c)]++;
        }
    }
    
    return freq;
}

double SimpleSubstitutionBreaker::scoreDecryption(const std::string& plaintext) {
    // Simple chi-squared scoring based on English letter frequency
    std::map<int, double> englishFreq = {
        {'E' - 'A', 12.70}, {'T' - 'A', 9.06}, {'A' - 'A', 8.17}, {'O' - 'A', 7.51},
        {'I' - 'A', 7.00}, {'N' - 'A', 6.71}, {'S' - 'A', 6.27}, {'H' - 'A', 6.09},
        {'R' - 'A', 5.99}, {'D' - 'A', 4.25}, {'L' - 'A', 4.03}, {'C' - 'A', 2.78},
        {'U' - 'A', 2.76}, {'M' - 'A', 2.41}, {'W' - 'A', 2.36}, {'F' - 'A', 2.23},
        {'G' - 'A', 2.02}, {'Y' - 'A', 1.97}, {'P' - 'A', 1.93}, {'B' - 'A', 1.29},
        {'V' - 'A', 0.98}, {'K' - 'A', 0.77}, {'J' - 'A', 0.15}, {'X' - 'A', 0.15},
        {'Q' - 'A', 0.10}, {'Z' - 'A', 0.07}
    };
    
    std::map<char, int> freq = frequencyAnalysis(plaintext);
    int total = 0;
    for (const auto& p : freq) total += p.second;
    
    double score = 0.0;
    for (int i = 0; i < 26; i++) {
        char letter = 'A' + i;
        double observed = (freq[letter] * 100.0) / total;
        double expected = englishFreq[i];
        double diff = observed - expected;
        score += (diff * diff) / expected;
    }
    
    return -score;  // Return negative so higher scores are better
}

std::string SimpleSubstitutionBreaker::decryptWithMap(const std::string& ciphertext,
                                                       const std::map<char, char>& substitutionMap) {
    std::string plaintext;
    
    for (char c : ciphertext) {
        if (std::isalpha(c)) {
            char upper = std::toupper(c);
            if (substitutionMap.find(upper) != substitutionMap.end()) {
                char decrypted = substitutionMap.at(upper);
                if (std::islower(c)) {
                    plaintext += std::tolower(decrypted);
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

void SimpleSubstitutionBreaker::breakCipher(const std::string& ciphertext) {
    std::cout << "\n=== Breaking Simple Substitution Cipher ===" << std::endl;
    std::cout << "Ciphertext length: " << ciphertext.length() << " characters" << std::endl;
    
    // Frequency analysis
    std::map<char, int> freq = frequencyAnalysis(ciphertext);
    
    std::cout << "\nCiphertext frequency analysis:" << std::endl;
    std::vector<std::pair<char, int>> freqVec(freq.begin(), freq.end());
    std::sort(freqVec.begin(), freqVec.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    
    std::cout << "Most frequent letters: ";
    for (int i = 0; i < std::min(10, (int)freqVec.size()); i++) {
        std::cout << freqVec[i].first << "(" << freqVec[i].second << ") ";
    }
    std::cout << std::endl;
    
    std::cout << "\nExpected English frequency: " << englishFrequency << std::endl;
    
    // Create initial mapping based on frequency
    std::cout << "\nCreating initial mapping based on frequency analysis..." << std::endl;
    std::map<char, char> substitutionMap;
    
    for (size_t i = 0; i < freqVec.size() && i < englishFrequency.length(); i++) {
        substitutionMap[freqVec[i].first] = englishFrequency[i];
        std::cout << "Mapping '" << freqVec[i].first << "' -> '" << englishFrequency[i] << "'" << std::endl;
    }
    
    std::string decrypted = decryptWithMap(ciphertext, substitutionMap);
    std::cout << "\nDecryption attempt:" << std::endl;
    std::cout << decrypted << std::endl;
    
    double score = scoreDecryption(decrypted);
    std::cout << "\nScore: " << score << std::endl;
    
    std::cout << "\nNote: This is a basic frequency analysis. For better results:" << std::endl;
    std::cout << "  1. Use dictionary matching for word verification" << std::endl;
    std::cout << "  2. Try multiple character swaps" << std::endl;
    std::cout << "  3. Use genetic algorithms or simulated annealing" << std::endl;
    std::cout << "  4. Analyze n-grams and bigrams" << std::endl;
}

void SimpleSubstitutionBreaker::demonstrate() {
    std::cout << "\n=== Simple Substitution Breaker Demo ===" << std::endl;
    
    std::string plaintext = "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG";
    std::cout << "Original plaintext: " << plaintext << std::endl;
    
    // Create random substitution
    std::string cipher = "phqgmumeaylnofdxkvcwzijtsrb";
    std::cout << "Using cipher alphabet: " << cipher << std::endl;
    
    std::map<char, char> encMap;
    std::string plain = "abcdefghijklmnopqrstuvwxyz";
    
    std::string ciphertext;
    for (char c : plaintext) {
        if (std::isalpha(c)) {
            char lower = std::tolower(c);
            int idx = lower - 'a';
            ciphertext += std::toupper(cipher[idx]);
        } else {
            ciphertext += c;
        }
    }
    
    std::cout << "Ciphertext: " << ciphertext << std::endl;
    
    breakCipher(ciphertext);
}
