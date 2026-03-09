#include <iostream>
#include <string>
using namespace std;

string input;
int pos = 0;
int decimalValue = 0;

char peek() {
    if (pos < input.size()) return input[pos];
    return '\0';
}
char get() {
    return input[pos++];
}

// Grammar: 
// N → N D        { N.val = N.val * 8 + D.val }
// N → D          { N.val = D.val }
// D → digit      { D.val = atoi(digit) }

void Digit() {
    char c = get();
    int val = c - '0';

    cout << "Matched digit: " << c << endl;
    cout << "   [SDD] D.val = " << val << endl;

    // SDT action
    decimalValue = decimalValue * 8 + val;
    cout << "   [SDT] decimalValue = decimalValue * 8 + D.val = " << decimalValue << endl;
}

void Number() {
    cout << "[Enter Number]\n";
    while (isdigit(peek())) {
        Digit();
    }
    cout << "[Exit Number]\n";
}

int main() {
    cout << "Enter octal number: ";
    cin >> input;

    cout << "\n=== Parsing with SDD & SDT Steps (Octal → Decimal) ===\n";
    Number();
    cout << "\nFinal Decimal Value = " << decimalValue << endl;
    return 0;
}
