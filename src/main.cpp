#include <iostream>
#include "caesar_cipher.h"
#include "monoalphabetic_substitution.h"
#include "playfair_cipher.h"
#include "polyalphabetic_substitution.h"
#include "affine_caesar_cipher.h"
#include "affine_breaker.h"
#include "simple_substitution_breaker.h"
using namespace std;


void displayMenu() {
    cout << "\n" << string(50, '=') << endl;
    cout << "    Cryptography Algorithms Demonstration" << endl;
    cout << string(50, '=') << endl;
    cout << "1. Caesar Cipher" << endl;
    cout << "2. Monoalphabetic Substitution Cipher" << endl;
    cout << "3. Playfair Cipher" << endl;
    cout << "4. Polyalphabetic Substitution (Vigenere)" << endl;
    cout << "5. Affine Caesar Cipher" << endl;
    cout << "6. Break Affine Cipher" << endl;
    cout << "7. Break Simple Substitution Cipher" << endl;
    cout << "8. Run All Demonstrations" << endl;
    cout << "0. Exit" << endl;
    cout << string(50, '=') << endl;
}

int main(int argc, char *argv[])
{
    int choice;
    bool exit_program = false;

    while (!exit_program) {
        displayMenu();
        cout << "Enter your choice (0-8): ";
        cin >> choice;

        switch (choice) {
            case 1:
                CaesarCipher::demonstrate();
                break;
            case 2:
                MonoalphabeticSubstitution::demonstrate();
                break;
            case 3:
                PlayfairCipher::demonstrate();
                break;
            case 4:
                PolyalphabeticSubstitution::demonstrate();
                break;
            case 5:
                AffineCaesarCipher::demonstrate();
                break;
            case 6:
                AffineBreakerCipher::demonstrate();
                break;
            case 7:
                SimpleSubstitutionBreaker::demonstrate();
                break;
            case 8:
                CaesarCipher::demonstrate();
                MonoalphabeticSubstitution::demonstrate();
                PlayfairCipher::demonstrate();
                PolyalphabeticSubstitution::demonstrate();
                AffineCaesarCipher::demonstrate();
                AffineBreakerCipher::demonstrate();
                SimpleSubstitutionBreaker::demonstrate();
                break;
            case 0:
                cout << "\nThank you for using Cryptography Algorithms!" << endl;
                exit_program = true;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}
