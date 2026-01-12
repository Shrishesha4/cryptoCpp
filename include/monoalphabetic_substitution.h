#ifndef MONOALPHABETIC_SUBSTITUTION_H
#define MONOALPHABETIC_SUBSTITUTION_H

#include <string>
#include <map>

class MonoalphabeticSubstitution {
private:
    std::map<char, char> encryptionMap;
    std::map<char, char> decryptionMap;

public:
    // Constructor with custom cipher alphabet
    MonoalphabeticSubstitution(const std::string& cipherAlphabet);
    
    // Generate random substitution cipher
    static MonoalphabeticSubstitution generateRandom();
    
    // Encrypt plaintext
    std::string encrypt(const std::string& plaintext);
    
    // Decrypt ciphertext
    std::string decrypt(const std::string& ciphertext);
    
    // Get the cipher mapping
    std::string getCipherAlphabet() const;
    
    // Demonstrate monoalphabetic substitution
    static void demonstrate();
};

#endif
