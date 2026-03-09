#include <iostream>
#include <string>
using namespace std;

int decimalNum;
string binary = "";

// Recursive function for SDT
void DecimalToBinary(int n) {
    cout << "[Enter DecimalToBinary(" << n << ")]\n";

    if (n > 1) {
        // Recursive call simulates left recursion
        DecimalToBinary(n / 2);
    }

    int bit = n % 2;
    cout << "Matched remainder: " << bit << endl;
    cout << "   [SDD] bit.val = " << bit << endl;

    // SDT Action
    binary += char(bit + '0');
    cout << "   [SDT] binary = " << binary << endl;

    cout << "[Exit DecimalToBinary(" << n << ")]\n";
}

int main() {
    cout << "Enter decimal number: ";
    cin >> decimalNum;

    cout << "\n=== Parsing with SDD & SDT Steps (Decimal → Binary) ===\n";
    if (decimalNum == 0) {
        binary = "0";
    } else {
        DecimalToBinary(decimalNum);
    }

    cout << "\nFinal Binary Value = " << binary << endl;
    return 0;
}

