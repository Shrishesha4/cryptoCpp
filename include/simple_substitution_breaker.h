#ifndef SIMPLE_SUBSTITUTION_BREAKER_H
#define SIMPLE_SUBSTITUTION_BREAKER_H

#include <string>
#include <map>
#include <vector>

class SimpleSubstitutionBreaker {
private:
    // Analyze frequency of characters
    static std::map<char, int> frequencyAnalysis(const std::string& text);
    
    // Score a decryption based on English word patterns
    static double scoreDecryption(const std::string& plaintext);
    
    // Common English letters by frequency
    static const std::string englishFrequency;

public:
    // Break simple substitution cipher using frequency analysis
    static void breakCipher(const std::string& ciphertext);
    
    // Attempt decryption with a specific substitution map
    static std::string decryptWithMap(const std::string& ciphertext, 
                                     const std::map<char, char>& substitutionMap);
    
    // Demonstrate breaking simple substitution
    static void demonstrate();
};

#endif
