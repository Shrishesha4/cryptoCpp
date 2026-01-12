#ifndef POLYALPHABETIC_SUBSTITUTION_H
#define POLYALPHABETIC_SUBSTITUTION_H

#include <string>

class PolyalphabeticSubstitution {
private:
    std::string key;

public:
    // Constructor with key
    PolyalphabeticSubstitution(const std::string& encryptionKey);
    
    // Encrypt plaintext using Vigenere cipher
    std::string encrypt(const std::string& plaintext);
    
    // Decrypt ciphertext
    std::string decrypt(const std::string& ciphertext);
    
    // Get the key
    std::string getKey() const;
    
    // Demonstrate polyalphabetic substitution
    static void demonstrate();
};

#endif
