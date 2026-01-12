#ifndef CAESAR_CIPHER_H
#define CAESAR_CIPHER_H

#include <string>

class CaesarCipher {
public:
    // Encrypt plaintext with given shift k (1-25)
    static std::string encrypt(const std::string& plaintext, int k);
    
    // Decrypt ciphertext with given shift k (1-25)
    static std::string decrypt(const std::string& ciphertext, int k);
    
    // Demonstrate Caesar cipher
    static void demonstrate();
};

#endif
