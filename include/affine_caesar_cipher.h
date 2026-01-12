#ifndef AFFINE_CAESAR_CIPHER_H
#define AFFINE_CAESAR_CIPHER_H

#include <string>
#include <vector>

class AffineCaesarCipher
{
private:
    int a;
    int b;

    static int modularInverse(int a, int m);

    static int gcd(int a, int b);

public:
    AffineCaesarCipher(int multiplier, int shift);

    char encryptChar(char plainchar);

    char decryptChar(char cipherchar);

    std::string encrypt(const std::string &plaintext);

    std::string decrypt(const std::string &ciphertext);

    static std::vector<int> getValidAValues();

    static bool isValidA(int a);

    static void demonstrate();

    static void analyzeAffine();
};

#endif
