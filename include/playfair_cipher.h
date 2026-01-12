#ifndef PLAYFAIR_CIPHER_H
#define PLAYFAIR_CIPHER_H

#include <string>
#include <vector>

class PlayfairCipher {
private:
    std::vector<std::vector<char>> matrix;
    
    // Helper functions
    void generateMatrix(const std::string& keyword);
    void findPosition(char letter, int& row, int& col);
    std::pair<int, int> getPosition(char letter);

public:
    // Constructor with keyword
    PlayfairCipher(const std::string& keyword);
    
    // Encrypt plaintext (two letters at a time)
    std::string encrypt(const std::string& plaintext);
    
    // Decrypt ciphertext
    std::string decrypt(const std::string& ciphertext);
    
    // Display the matrix
    void displayMatrix();
    
    // Demonstrate Playfair cipher
    static void demonstrate();
};

#endif
