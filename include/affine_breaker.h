#ifndef AFFINE_BREAKER_H
#define AFFINE_BREAKER_H

#include <string>
#include <map>

class AffineBreakerCipher
{
private:
    static std::map<char, int> frequencyAnalysis(const std::string &text);

    static std::string tryDecrypt(const std::string &ciphertext, int a, int b);

    static int gcd(int a, int b);

    static int modularInverse(int a, int m);

public:
    static void breakCipher(const std::string &ciphertext);

    static void demonstrate();
};

#endif
