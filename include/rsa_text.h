#ifndef RSA_TEXT_H
#define RSA_TEXT_H

#include <string>

class RSAText {
    private:
        static std::string textToBinary(const std::string& text);
        static std::string binaryToText(const std::string& binary);
        
    public:
        static std::string encryptText(const std::string& plaintext, const std::string& key);
        static std::string decryptText(const std::string& ciphertext, const std::string& key);
        static void demonstrate();
        static void generatePrimeNumbers(int limit);
        static int primeProduct(int p, int q);
        static int computeTotient(int p, int q);
        static int gcd(int a, int b);
        static int modularInverse(int a, int m);
        static std::pair<int, int> generateKeys(int p, int q);
        
    };


#endif